#include "validator/FpgaWarn.h"
#include <QStringList>
#include "generator/GenFpga.h"
#include "validator/ClockResetInternal.h"

namespace top {

QVector<LintWarning> checkFpgaWarnings(
    const QVector<ModuleSource>& modules, const QVector<NetInfo>& nets) {
  QVector<LintWarning> out;
  for (const ModuleSource& m : modules) {
    QStringList warned;
    for (const InputRow& row : m.rows) {
      for (const CondCell& c : row.conds) {
        if (c.macro == QLatin1String("USE_FPGA")) { continue; }
        if (warned.contains(c.macro)) { continue; }
        warned << c.macro;
        addLintWarning(out, m, row.excelRow, row.signal,
            QString("알 수 없는 조건 매크로 열 '%1' — `ifdef %1 분기를 "
                    "자동 생성했습니다").arg(c.macro),
            "USE_FPGA 외 매크로는 점검(!) 표시 대상입니다. 원본 RTL에서 "
            "이 매크로의 켜짐/꺼짐을 직접 확인하세요.");
      }
    }
  }
  if (gen::resetReplBases(modules).isEmpty()) { return out; }
  bool ambiguous = false;
  const QString clk = gen::resetClockName(nets, &ambiguous);
  if (!ambiguous) { return out; }
  LintWarning w;
  w.file = QStringLiteral("Top 설정");
  w.row = 0;
  w.signal = clk;
  w.message = QStringLiteral(
      "USE_FPGA 리셋 복제 클록을 자동 판별하지 못해 기본 clk를 씁니다.");
  w.hint = QStringLiteral(
      "Top에 클록 입력 포트가 정확히 하나면 그 이름을 쓰고, 여러 개면 "
      "생성된 always 블록의 클록을 직접 확인하세요.");
  out.append(w);
  return out;
}

}  // namespace top
