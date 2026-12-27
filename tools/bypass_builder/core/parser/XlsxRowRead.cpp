#include "parser/XlsxInternal.h"
#include "parser/TextRules.h"
#include "parser/XlsxCells.h"

namespace bypass {
namespace xdetail {
namespace {

bool allEmpty(const QStringList& cells) {
  for (const QString& c : cells) {
    if (!c.trimmed().isEmpty()) { return false; }
  }
  return true;
}

bool checkSignal(const BypassPort& port, const QString& file, int r,
                 QStringList& seen, QVector<SourceError>& errors) {
  if (port.signal.isEmpty()) {
    errors.append(excelErr(file, r, "C", "Signal Name이 비어 있습니다.",
        "포트 이름을 Signal Name 열에 적으세요."));
    return false;
  }
  if (!isIdentifier(port.signal)) {
    errors.append(excelErr(file, r, "C",
        QString("Signal Name '%1'이(가) 올바른 Verilog 식별자가 아닙니다.")
            .arg(port.signal),
        "영문/숫자/_/$만 쓰고 숫자로 시작하지 않게, 키워드는 피하세요."));
    return false;
  }
  if (seen.contains(port.signal)) {
    errors.append(excelErr(file, r, "C",
        QString("Signal Name '%1'이(가) 중복됩니다.").arg(port.signal),
        "포트 이름을 한 번씩만 적으세요."));
    return false;
  }
  seen << port.signal;
  return true;
}

}  // namespace

void readPortRow(const QStringList& cells, const QString& file, int r,
                 Design& out, QStringList& seen,
                 QVector<SourceError>& errors) {
  if (allEmpty(cells)) { return; }
  BypassPort port;
  port.excelRow = r;
  port.bitDepth = cellAt(cells, 2).trimmed();
  port.signal = cellAt(cells, 3).trimmed();
  port.bypassSpec = cellAt(cells, 6).trimmed();
  const bool dirOk = checkDirection(cellAt(cells, 1).trimmed(), port, file,
                                    r, errors);
  const bool depthOk = readBitDepth(port, file, r, errors);
  const bool sigOk = checkSignal(port, file, r, seen, errors);
  if (dirOk && depthOk && sigOk) { out.ports.append(port); }
}

}  // namespace xdetail
}  // namespace bypass
