#include "validator/RuleResolverInternal.h"
#include "parser/ConstantRules.h"
#include "parser/WidthQuery.h"

namespace bypass {
namespace ruledetail {

bool emitConstant(const Design& d, const BypassPort& out,
                  const QString& spec, Rule& rule,
                  QVector<SourceError>& errors) {
  const ConstValue c = parseConstant(spec);
  if (!c.ok) {
    errors.append(ruleErr(d, out.excelRow, c.cause, c.action));
    return false;
  }
  qlonglong w = 0;
  const bool hasW = numericWidth(d, out, w);
  const bool sizeOver = hasW && c.hasSize && c.size > w;
  const bool valueOver = hasW && w < 64 && w > 0 &&
      c.value >= (1ULL << static_cast<unsigned>(w));
  if (sizeOver || valueOver) {
    errors.append(ruleErr(d, out.excelRow,
        QString("상수 '%1'이(가) 출력 포트 '%2' 폭 %3비트를 넘습니다.")
            .arg(spec, out.signal).arg(w),
        QString("%1비트 안에 들어오는 상수를 적거나 빈칸(기본 0)으로 두세요.")
            .arg(w)));
    return false;
  }
  rule.kind = Rule::Constant;
  rule.rhs = formatConstant(c, hasW ? static_cast<int>(w) : -1, spec);
  rule.assignText = QString("assign %1 = %2;").arg(out.signal, rule.rhs);
  return true;
}

}  // namespace ruledetail
}  // namespace bypass
