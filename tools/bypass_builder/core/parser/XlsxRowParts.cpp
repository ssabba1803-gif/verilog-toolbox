#include "parser/XlsxInternal.h"
#include "parser/TextRules.h"
#include "parser/WidthEval.h"

namespace bypass {
namespace xdetail {

SourceError excelErr(const QString& file, int row, const QString& col,
                     const QString& cause, const QString& action) {
  SourceError e;
  e.file = file;
  e.row = row;
  e.column = col;
  e.cause = cause;
  e.action = action;
  e.target = toolbox::ErrorTarget::ExcelFile;
  return e;
}

bool checkDirection(const QString& rawDir, BypassPort& port,
                    const QString& file, int r,
                    QVector<SourceError>& errors) {
  const QString dir = rawDir.toLower();
  port.direction = dir;
  if (dir == "input" || dir == "output") { return true; }
  const QString cause = dir == "inout"
      ? QString("inout 방향은 지원하지 않습니다.")
      : QString("Direction '%1'을(를) 알 수 없습니다.").arg(rawDir);
  errors.append(excelErr(file, r, "A", cause,
      "Direction 열에 input 또는 output만 적으세요."));
  return false;
}

bool readBitDepth(BypassPort& port, const QString& file, int r,
                  QVector<SourceError>& errors) {
  if (port.bitDepth.isEmpty()) {
    errors.append(excelErr(file, r, "B", "Bit Depth가 비어 있습니다.",
        "비트 수(예: 8) 또는 파라미터 폭 식(예: WIDTH)을 적으세요."));
    return false;
  }
  if (!bitDepthExprOk(port.bitDepth)) {
    errors.append(excelErr(file, r, "B",
        QString("Bit Depth '%1'을(를) 해석할 수 없습니다.")
            .arg(port.bitDepth),
        "1 이상의 정수 또는 영문·숫자·+-*/()·$clog2 폭 식을 적으세요."));
    return false;
  }
  const WidthValue v = evalWidthExpr(port.bitDepth, {});
  if (v.syntaxOk && v.constant) {
    port.widthKnown = true;
    port.width = static_cast<int>(v.value);
    port.widthExpr.clear();
    return true;
  }
  port.widthKnown = false;
  port.widthExpr = port.bitDepth;
  return true;
}

}  // namespace xdetail
}  // namespace bypass
