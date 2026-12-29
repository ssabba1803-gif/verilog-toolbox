# Windows CI(windows-build): 의존성 반입·빌드·ctest·windeployqt 패키지.
$ErrorActionPreference = 'Stop'
git config --global core.autocrlf false
$env:SCCACHE_DIR = Join-Path $PWD '.sccache'

function CheckExit {
  if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

New-Item -ItemType Directory -Force third_party | Out-Null
# 의존성 4종을 하나씩 따로 확인해 빠진 것만 받는다.
$deps = @(
  @{ Dir = 'third_party/slang'; Branch = 'v9.0'; Url = 'https://github.com/MikePopoloski/slang.git' },
  @{ Dir = 'third_party/libxlsxwriter'; Branch = 'v1.2.2'; Url = 'https://github.com/jmcnamara/libxlsxwriter.git' },
  @{ Dir = 'third_party/OpenXLSX'; Branch = 'v0.3.2'; Url = 'https://github.com/troldal/OpenXLSX.git' },
  @{ Dir = 'third_party/googletest'; Branch = 'v1.15.2'; Url = 'https://github.com/google/googletest.git' }
)
foreach ($d in $deps) {
  $marker = Join-Path $d.Dir 'CMakeLists.txt'
  if (-not (Test-Path $marker)) {
    if (Test-Path $d.Dir) { Remove-Item $d.Dir -Recurse -Force }
    Write-Host "deps: cloning $($d.Dir) ($($d.Branch))"
    git clone --depth 1 --branch $d.Branch $d.Url $d.Dir
    CheckExit
  } else {
    Write-Host "deps: $($d.Dir) ok"
  }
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
$ctestLog = Join-Path $PWD 'ctest-output.log'
ctest --preset msvc-release --output-on-failure --verbose 2>&1 | Tee-Object -FilePath $ctestLog
CheckExit
$skipHits = Select-String -Path $ctestLog -Pattern '\[  SKIPPED \]|GTEST_SKIP' -AllMatches
$skipCount = ($skipHits | Measure-Object).Count
Write-Host "CI 요약: GTEST_SKIP $skipCount 건"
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
