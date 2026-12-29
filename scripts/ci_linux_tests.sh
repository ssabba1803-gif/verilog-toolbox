#!/usr/bin/env bash
# Linux CI(verilog-lint): 테스트 빌드·전체 실행·Verilog 덤프·린트·APB 비트 TB.
set -euo pipefail

sudo apt-get update
sudo apt-get install -y iverilog verilator ccache zlib1g-dev

mkdir -p third_party
if [ ! -d third_party/googletest ]; then
  git clone -q --depth 1 -b v1.15.2 \
    https://github.com/google/googletest.git third_party/googletest
fi
if [ ! -d third_party/slang ]; then
  git clone -q --depth 1 -b v9.0 \
    https://github.com/MikePopoloski/slang.git third_party/slang
fi
if [ ! -d third_party/libxlsxwriter ]; then
  git clone -q --depth 1 -b v1.2.2 \
    https://github.com/jmcnamara/libxlsxwriter.git third_party/libxlsxwriter
fi
if [ ! -d third_party/OpenXLSX ]; then
  git clone -q --depth 1 -b v0.3.2 \
    https://github.com/troldal/OpenXLSX.git third_party/OpenXLSX
fi

L=""
if command -v ccache >/dev/null; then L=ccache; fi
cmake -S . -B b -DTOOLBOX_BUILD_GUI=ON -DTOOLBOX_BUILD_CLI=ON \
  -DVT_WARNINGS_AS_ERRORS=ON -DVT_UNITY_BUILD=ON \
  -DCMAKE_C_COMPILER_LAUNCHER=$L -DCMAKE_CXX_COMPILER_LAUNCHER=$L \
  -DCMAKE_PREFIX_PATH=$QT_ROOT_DIR

sudo swapoff /swapfile_vt 2>/dev/null || true
sudo rm -f /swapfile_vt
sudo fallocate -l 8G /swapfile_vt
sudo chmod 600 /swapfile_vt
sudo mkswap /swapfile_vt
sudo swapon /swapfile_vt

cmake --build b --target apb_tests apb_demux_tests top_tests tb_tests \
  mem_tests hier_tests st_tests vpe_tests qt_backend_tests vpe_cli top_cli \
  --parallel 2

rm -rf lint-dump
export QT_QPA_PLATFORM=offscreen
export LD_LIBRARY_PATH="$QT_ROOT_DIR/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
TEST_LOG="$PWD/ctest-output.log"
: > "$TEST_LOG"
run_logged() {
  "$@" 2>&1 | tee -a "$TEST_LOG"
}
VERILOG_LINT_DUMP_DIR=$PWD/lint-dump/apb \
  run_logged ./b/tools/apb_reg_generator/tests/apb_tests
VERILOG_LINT_DUMP_DIR=$PWD/lint-dump/top \
  run_logged ./b/tools/top_builder/tests/top_tests
VERILOG_LINT_DUMP_DIR=$PWD/lint-dump/tb \
  run_logged ./b/tools/tb_generator/tests/tb_tests
VERILOG_LINT_DUMP_DIR=$PWD/lint-dump \
  run_logged ./b/tools/mem_wrapper/tests/mem_tests
run_logged ./b/tools/hierarchy_extractor/tests/hier_tests
run_logged ./b/tools/signal_tracer/tests/st_tests
VERILOG_LINT_DUMP_DIR=$PWD/lint-dump/apb_demux \
  run_logged ./b/tools/apb_demux_gen/tests/apb_demux_tests
run_logged ./b/tools/port_extractor/tests/vpe_tests
run_logged ./b/tools/signal_tracer/tests/qt_backend_tests
SKIP_COUNT=$(grep -cE '\[  SKIPPED \]|GTEST_SKIP' "$TEST_LOG" || true)
echo "CI 요약: GTEST_SKIP ${SKIP_COUNT} 건"

python3 scripts/run_verilog_lint.py lint-dump
python3 scripts/run_apb_bit_tb.py lint-dump/apb
python3 scripts/run_apb_demux_verify.py lint-dump/apb_demux
