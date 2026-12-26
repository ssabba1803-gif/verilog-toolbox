#include "parser/TopNameRule.h"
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

QString moduleTypeNameError(const QString& name) {
  return identifierProblem(name.trimmed(),
                           QStringLiteral("파일명의 모듈명"));
}

}  // namespace top
