#include <cstdio>
#include <QCoreApplication>
#ifdef _WIN32
#include <windows.h>
#endif
#include "verify/TopBuildCli.h"

int main(int argc, char** argv) {
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  std::setvbuf(stderr, nullptr, _IONBF, 0);
  QCoreApplication app(argc, argv);
  QCoreApplication::setOrganizationName("SolSol");
  QCoreApplication::setApplicationName("VerilogTopBuilder");
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);
#endif
  const QStringList args = QCoreApplication::arguments().mid(1);
  const top::verify::TopBuildRun r = top::verify::executeTopBuildCli(args);
  const QByteArray text = r.output.toUtf8();
  if (!text.isEmpty()) {
    std::fwrite(text.constData(), 1, text.size(), stdout);
  }
  std::fflush(nullptr);
  std::_Exit(r.exitCode);
}
