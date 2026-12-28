// Windows 포터블 런처: 같은 폴더의 app\verilog_toolbox_app.exe를 실행한다.
// 콘솔 창 없는 GUI 하위 시스템(WIN32)으로 빌드된다.
#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#include <string>

namespace {

std::wstring exeDir() {
  wchar_t buf[MAX_PATH] = {0};
  const DWORD n = GetModuleFileNameW(nullptr, buf, MAX_PATH);
  std::wstring path(buf, n);
  const size_t pos = path.find_last_of(L"\\/");
  return pos == std::wstring::npos ? L"." : path.substr(0, pos);
}

void showError(const std::wstring& detail) {
  const std::wstring msg = L"프로그램을 실행하지 못했습니다.\n\n" + detail +
      L"\n\n압축을 모두 푼 뒤 다시 실행해 주세요.";
  MessageBoxW(nullptr, msg.c_str(), L"Verilog Toolbox",
              MB_OK | MB_ICONERROR);
}

std::wstring buildCommand(const std::wstring& exe) {
  std::wstring cmd = L"\"" + exe + L"\"";
  int argc = 0;
  LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
  if (argv == nullptr) { return cmd; }
  for (int i = 1; i < argc; ++i) {
    cmd += L" \"";
    cmd += argv[i];
    cmd += L"\"";
  }
  LocalFree(argv);
  return cmd;
}

}  // namespace

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
  const std::wstring exe = exeDir() + L"\\app\\verilog_toolbox_app.exe";
  if (GetFileAttributesW(exe.c_str()) == INVALID_FILE_ATTRIBUTES) {
    showError(L"app\\verilog_toolbox_app.exe 파일이 없습니다.\n" + exe);
    return 2;
  }
  std::wstring cmd = buildCommand(exe);
  STARTUPINFOW si{};
  si.cb = static_cast<DWORD>(sizeof(si));
  PROCESS_INFORMATION pi{};
  const BOOL ok = CreateProcessW(exe.c_str(), cmd.data(), nullptr, nullptr,
                                 FALSE, 0, nullptr, nullptr, &si, &pi);
  if (!ok) {
    showError(L"app\\verilog_toolbox_app.exe 를 시작하지 못했습니다.");
    return 3;
  }
  CloseHandle(pi.hThread);
  CloseHandle(pi.hProcess);
  return 0;
}
#else
// Windows 전용 런처(다른 OS에서는 빌드 대상에서 제외된다).
int main() { return 0; }
#endif
