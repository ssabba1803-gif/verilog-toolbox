#include "parser/TopNameRule.h"
#include <QDir>
#include "parser/TokenRules.h"
#include "parser/VerilogKeywords.h"

namespace top {
namespace {
QString identifierProblem(const QString& name, const QString& label) {
  if (name.isEmpty()) { return label + "이(가) 비어 있습니다."; }
  if (!isSimpleName(name)) {
    return label + "은(는) 영문/숫자/_/$만 쓸 수 있고 숫자로 시작할 수 "
        "없습니다.";
  }
  if (isVerilogKeyword(name)) {
    return label + "은(는) Verilog 키워드라 쓸 수 없습니다.";
  }
  return QString();
}
}  // namespace

QString topModuleNameError(const QString& name) {
  return identifierProblem(name.trimmed(), QStringLiteral("Top 모듈명"));
}

QString defaultTopNameFromFolder(const QString& folderPath) {
  const QString slash = QString(folderPath).replace(QLatin1Char('\\'),
                                                   QLatin1Char('/'));
  const QString raw = QDir(slash).dirName();
  QString out;
  bool hasAlnum = false;
  for (const QChar c : raw) {
    const bool alpha = (c >= QLatin1Char('a') && c <= QLatin1Char('z')) ||
        (c >= QLatin1Char('A') && c <= QLatin1Char('Z'));
    const bool digit = c >= QLatin1Char('0') && c <= QLatin1Char('9');
    const bool sym = c == QLatin1Char('_') || c == QLatin1Char('$');
    hasAlnum = hasAlnum || alpha || digit;
    out += (alpha || digit || sym) ? c : QLatin1Char('_');
  }
  if (!hasAlnum) { return QStringLiteral("top"); }
  const QChar first = out.at(0);
  if (first >= QLatin1Char('0') && first <= QLatin1Char('9')) {
    out.prepend(QLatin1Char('_'));
  }
  if (first == QLatin1Char('$')) { out[0] = QLatin1Char('_'); }
  if (isVerilogKeyword(out)) { out += QStringLiteral("_top"); }
  if (!topModuleNameError(out).isEmpty()) { return QStringLiteral("top"); }
  return out;
}

QString moduleTypeNameError(const QString& name) {
  return identifierProblem(name.trimmed(),
                           QStringLiteral("파일명의 모듈명"));
}

QString topNameClashError(const QString& name,
                          const QVector<ModuleSource>& modules,
                          const QVector<NetInfo>& nets) {
  const QString t = name.trimmed();
  for (const NetInfo& net : nets) {
    if (net.name != t) { continue; }
    return QStringLiteral("Top 모듈명 '%1'이(가) Top Net Name과 같아 "
                          "포트·네트 선언이 충돌합니다.").arg(t);
  }
  for (const ModuleSource& m : modules) {
    if (m.instanceName == t) {
      return QStringLiteral("Top 모듈명 '%1'이(가) 인스턴스 이름과 같습니다.")
          .arg(t);
    }
    if (m.moduleName == t) {
      return QStringLiteral("Top 모듈명 '%1'이(가) 서브모듈 이름과 같아 "
                            "자기 인스턴스가 됩니다.").arg(t);
    }
  }
  return QString();
}

}  // namespace top
