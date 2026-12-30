#include "ShellArgs.h"
#include <QHash>
#include <cstdio>
#ifdef _WIN32
#include <windows.h>
#endif
#include "ToolboxMeta.h"

namespace toolbox_shell {
namespace {
const char* kUsage =
    "verilog_toolbox [--version|-v] [--help|-h]\n"
    "verilog_toolbox --popup <tool> <path>\n"
    "  <tool>: port_extractor | top_builder | tb_generator |\n"
    "          stub_gen | hierarchy_extractor | signal_tracer\n";
}  // namespace

const char* usageText() { return kUsage; }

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
    printf("%s", kUsage);
    return 0;
  }
  return -1;
}

QString normalizeToolId(const QString& raw) {
  static const QHash<QString, QString> kAlias = {
      {QStringLiteral("port_extractor"), QStringLiteral("port_extractor")},
      {QStringLiteral("port_ext"), QStringLiteral("port_extractor")},
      {QStringLiteral("top_builder"), QStringLiteral("top_builder")},
      {QStringLiteral("top_gen"), QStringLiteral("top_builder")},
      {QStringLiteral("tb_generator"), QStringLiteral("tb_generator")},
      {QStringLiteral("tb_gen"), QStringLiteral("tb_generator")},
      {QStringLiteral("stub_gen"), QStringLiteral("stub_gen")},
      {QStringLiteral("stubgen"), QStringLiteral("stub_gen")},
      {QStringLiteral("stub"), QStringLiteral("stub_gen")},
      {QStringLiteral("bypass_gen"), QStringLiteral("stub_gen")},
      {QStringLiteral("hierarchy_extractor"),
       QStringLiteral("hierarchy_extractor")},
      {QStringLiteral("hier_tree"), QStringLiteral("hierarchy_extractor")},
      {QStringLiteral("signal_tracer"), QStringLiteral("signal_tracer")},
      {QStringLiteral("signal_trace"), QStringLiteral("signal_tracer")},
  };
  QString key = raw.trimmed().toLower();
  key.replace(QLatin1Char('-'), QLatin1Char('_'));
  key.replace(QLatin1Char(' '), QLatin1Char('_'));
  return kAlias.value(key);
}

bool parsePopupArgs(const QStringList& args, PopupRequest& out,
                    QString& error) {
  out = PopupRequest();
  error.clear();
  int at = -1;
  for (int i = 1; i < args.size(); ++i) {
    if (args.at(i) == QLatin1String("--popup")) { at = i; break; }
  }
  if (at < 0) { return false; }
  if (at + 2 >= args.size()) {
    error = QStringLiteral(
        "--popup 인자가 부족합니다. 사용법: --popup <tool> <path>");
    return false;
  }
  const QString tool = normalizeToolId(args.at(at + 1));
  if (tool.isEmpty()) {
    error = QStringLiteral("알 수 없는 도구 '%1'입니다. 예: port_extractor, "
                           "top_builder, tb_generator, stub_gen, "
                           "hierarchy_extractor, signal_tracer")
                .arg(args.at(at + 1));
    return false;
  }
  const QString path = args.at(at + 2).trimmed();
  if (path.isEmpty()) {
    error = QStringLiteral("--popup 열 대상 경로가 비어 있습니다.");
    return false;
  }
  out.popup = true;
  out.toolId = tool;
  out.path = path;
  return true;
}

}  // namespace toolbox_shell
