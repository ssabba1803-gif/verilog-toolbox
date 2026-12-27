#include "ShellArgs.h"
#include <cstdio>
#ifdef _WIN32
#include <windows.h>
#endif
#include "ToolboxMeta.h"

namespace toolbox_shell {

void enableUtf8Console() {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);
#endif
}

int handleArgs(const QString& arg) {
  if (arg == "--version" || arg == "-v") {
    printf("%s %s\n", toolbox::kAppName, toolbox::kVersion);
    return 0;
  }
  if (arg == "--help" || arg == "-h") {
    printf("verilog_toolbox [-v|--version] [-h|--help]\n");
    return 0;
  }
  return -1;
}

}  // namespace toolbox_shell
