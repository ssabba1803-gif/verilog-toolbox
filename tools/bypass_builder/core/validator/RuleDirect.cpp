#include "validator/RuleResolverInternal.h"
#include "parser/WidthQuery.h"

namespace bypass {
namespace ruledetail {
namespace {

bool widthsEqual(const Design& d, const BypassPort& a, const BypassPort& b,
                 QString& aText, QString& bText) {
  qlonglong wa = 0;
  qlonglong wb = 0;
  const bool na = numericWidth(d, a, wa);
  const bool nb = numericWidth(d, b, wb);
  aText = na ? QString::number(wa) : a.widthExpr.trimmed();
  bText = nb ? QString::number(wb) : b.widthExpr.trimmed();
  if (na && nb) { return wa == wb; }
  return aText == bText;
}

}  // namespace

SourceError ruleErr(const Design& d, int row, const QString& cause,
                    const QString& action) {
  SourceError e;
  e.file = d.sourceFile.section('/', -1).section('\\', -1);
  e.row = row;
  e.column = "F";
  e.cause = cause;
  e.action = action;
  e.target = toolbox::ErrorTarget::ExcelFile;
  return e;
}

bool preadyName(const QString& name) {
  return name.compare(QLatin1String("pready"), Qt::CaseInsensitive) == 0;
}

bool emitDirect(const Design& d, const BypassPort& out,
                const BypassPort& in, Rule& rule,
                QVector<SourceError>& errors) {
  QString wo, wi;
  if (!widthsEqual(d, out, in, wo, wi)) {
    errors.append(ruleErr(d, out.excelRow,
        QString("직결 폭 불일치: 출력 '%1'은(는) %2비트인데 입력 '%3'은(는) "
                "%4비트입니다.").arg(out.signal, wo, in.signal, wi),
        "같은 Bit Depth의 input 포트를 지정하거나 상수·빈칸으로 두세요."));
    return false;
  }
  rule.kind = Rule::Direct;
  rule.source = in.signal;
  rule.rhs = in.signal;
  rule.assignText = QString("assign %1 = %2;").arg(out.signal, in.signal);
  return true;
}

}  // namespace ruledetail
}  // namespace bypass
