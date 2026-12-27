#include "validator/RuleResolver.h"
#include "parser/TextRules.h"
#include "parser/WidthQuery.h"
#include "validator/RuleResolverInternal.h"

namespace bypass {
namespace {

Rule defaultRule(const BypassPort& p) {
  Rule rule;
  rule.kind = ruledetail::preadyName(p.signal) ? Rule::PreadyOne
                                               : Rule::Zero;
  rule.rhs = rule.kind == Rule::PreadyOne ? QString("1'b1")
                                          : zeroLiteralFor(p);
  rule.assignText = QString("assign %1 = %2;").arg(p.signal, rule.rhs);
  return rule;
}

bool resolveIdent(const Design& d, const QMap<QString, int>& index,
                  const BypassPort& p, const QString& spec, Rule& rule,
                  QVector<SourceError>& errors) {
  const auto it = index.constFind(spec);
  if (it == index.constEnd()) {
    errors.append(ruledetail::ruleErr(d, p.excelRow,
        QString("포트 '%1'을(를) 찾을 수 없습니다.").arg(spec),
        "Signal Name에 있는 input 포트 이름(대소문자 구분)을 적으세요."));
    return false;
  }
  const BypassPort& target = d.ports.at(it.value());
  if (target.direction != QLatin1String("input")) {
    errors.append(ruledetail::ruleErr(d, p.excelRow,
        QString("output 포트 '%1'은(는) 직결 대상이 될 수 없습니다.")
            .arg(spec),
        "다른 input 포트 이름, 상수, 또는 빈칸(기본 0)으로 두세요."));
    return false;
  }
  return ruledetail::emitDirect(d, p, target, rule, errors);
}

bool resolveOne(const Design& d, const QMap<QString, int>& index,
                const BypassPort& p, Rule& rule,
                QVector<SourceError>& errors) {
  const QString spec = p.bypassSpec.trimmed();
  if (spec.isEmpty()) {
    rule = defaultRule(p);
    return true;
  }
  if (isIdentifier(spec)) {
    return resolveIdent(d, index, p, spec, rule, errors);
  }
  return ruledetail::emitConstant(d, p, spec, rule, errors);
}

}  // namespace

bool resolveRules(const Design& design, QVector<Rule>& rules,
                  QVector<SourceError>& errors) {
  rules.clear();
  QMap<QString, int> index;
  for (int i = 0; i < design.ports.size(); ++i) {
    index.insert(design.ports.at(i).signal, i);
  }
  for (const BypassPort& p : design.ports) {
    if (p.direction != QLatin1String("input")) { continue; }
    if (!design.fromExcel || p.bypassSpec.trimmed().isEmpty()) { continue; }
    errors.append(ruledetail::ruleErr(design, p.excelRow,
        QString("input 포트 '%1'의 Bypass 칸에 '%2'이(가) 적혀 있습니다.")
            .arg(p.signal, p.bypassSpec.trimmed()),
        "Bypass 칸은 output 행에만 적으세요(input 행은 비워 둡니다)."));
  }
  for (const BypassPort& p : design.ports) {
    if (p.direction != QLatin1String("output")) { continue; }
    Rule rule;
    rule.outName = p.signal;
    rule.excelRow = p.excelRow;
    if (resolveOne(design, index, p, rule, errors)) { rules.append(rule); }
  }
  return errors.isEmpty();
}

}  // namespace bypass
