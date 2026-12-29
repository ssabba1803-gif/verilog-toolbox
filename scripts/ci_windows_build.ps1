# Windows CI(windows-build): 의존성 반입·빌드·ctest·windeployqt 패키지.
$ErrorActionPreference = 'Stop'
git config --global core.autocrlf false
$env:SCCACHE_DIR = Join-Path $PWD '.sccache'

function CheckExit {
  if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

if (-not (Test-Path 'third_party/OpenXLSX/CMakeLists.txt')) {
  New-Item -ItemType Directory -Force third_party | Out-Null
  git clone --depth 1 --branch v9.0 https://github.com/MikePopoloski/slang.git third_party/slang
  CheckExit
  git clone --depth 1 --branch v1.2.2 https://github.com/jmcnamara/libxlsxwriter.git third_party/libxlsxwriter
  CheckExit
  git clone --depth 1 --branch v0.3.2 https://github.com/troldal/OpenXLSX.git third_party/OpenXLSX
  CheckExit
  git clone --depth 1 --branch v1.15.2 https://github.com/google/googletest.git third_party/googletest
  CheckExit
}

if (-not (Test-Path 'deps_build/zlib-prefix/include/zlib.h')) {
  git clone --depth 1 --branch v1.3.1 https://github.com/madler/zlib.git deps_build/zlib-src
  CheckExit
  $zlibPrefix = Join-Path $PWD 'deps_build/zlib-prefix'
  cmake -S deps_build/zlib-src -B deps_build/zlib-build -G "Visual Studio 17 2022" -A x64 -DCMAKE_INSTALL_PREFIX="$zlibPrefix" -DZLIB_BUILD_EXAMPLES=OFF
  CheckExit
  cmake --build deps_build/zlib-build --config Release --target install
  CheckExit
}

$zlibPrefix = Join-Path $PWD 'deps_build/zlib-prefix'
cmake --preset msvc-release -DZLIB_ROOT="$zlibPrefix" -DZLIB_USE_STATIC_LIBS=ON -DVT_WARNINGS_AS_ERRORS=ON -DVT_UNITY_BUILD=ON -DVT_MSVC_SCCACHE=ON
CheckExit
cmake --build --preset msvc-release --parallel
CheckExit
ctest --preset msvc-release --output-on-failure
CheckExit
if (Get-Command sccache -ErrorAction SilentlyContinue) { sccache --show-stats }

$shellDir = "build/msvc-release/shell/Release"
Push-Location $shellDir
& "$env:QT_ROOT_DIR/bin/windeployqt.exe" --release verilog_toolbox.exe `
  --qmldir ../../../../shell/qml `
  --qmldir ../../../../tools/port_extractor/ui/qml `
  --qmldir ../../../../tools/apb_reg_generator/ui/qml `
  --qmldir ../../../../tools/apb_demux_gen/ui/qml `
  --qmldir ../../../../tools/top_builder/ui/qml --qmldir ../../../../tools/tb_generator/ui/qml --qmldir ../../../../tools/mem_wrapper/ui/qml --qmldir ../../../../tools/hierarchy_extractor/ui/qml --qmldir ../../../../tools/signal_tracer/ui/qml
CheckExit
Pop-Location

$stage = "dist/VerilogToolbox-win64"
if (Test-Path $stage) { Remove-Item $stage -Recurse -Force }
New-Item -ItemType Directory -Force "$stage/app" | Out-Null
Copy-Item "$shellDir/*" "$stage/app" -Recurse -Force
Move-Item "$stage/app/verilog_toolbox.exe" "$stage/app/verilog_toolbox_app.exe" -Force
Copy-Item "$shellDir/toolbox_launcher.exe" "$stage/verilog_toolbox.exe" -Force
Copy-Item "build/msvc-release/tools/port_extractor/cli/Release/port_extract.exe" "$stage/app"
Remove-Item "$stage/app/toolbox_launcher.exe" -Force -ErrorAction SilentlyContinue
Remove-Item "$stage/app/verilog_toolbox.exp" -Force -ErrorAction SilentlyContinue
Remove-Item "$stage/app/verilog_toolbox.lib" -Force -ErrorAction SilentlyContinue
Compress-Archive -Path "$stage/*" -DestinationPath "VerilogToolbox-win64.zip" -Force
CheckExit
