#include "parser/PortParse.h"
#include "parser/ConfigParse.h"
#include "parser/TextCheck.h"

namespace mem {
namespace portdetail {

bool parseBasic(const Design& d, const QString& file,
                QVector<MemPort>& out, QVector<SourceError>& errors) {
  out.clear();
  QStringList seen;
  for (const RawPort& rp : d.rawPorts) {
    const int row = rp.row;
    bool ok = true;
    const QString dir = rp.direction.trimmed().toLower();
    if (dir != "input" && dir != "output") {
      const QString kind = dir == "inout"
          ? QStringLiteral("inout 방향은 지원하지 않습니다.")
          : QString("Direction '%1'을(를) 알 수 없습니다.")
                .arg(rp.direction.trimmed());
      errors << excelErr(file, row, "A", kind,
          "Direction 열에 input 또는 output만 적으세요.");
      ok = false;
    }
    const QString wraw = rp.bitDepth.trimmed();
    const int width = wraw.toInt();
    if (!isAllDigits(wraw) || width < 1 || width > kMaxWidth) {
      errors << excelErr(file, row, "B",
          QString("Bit Depth '%1'을(를) 1 ~ 1024 정수로 읽을 수 없습니다.")
              .arg(wraw.isEmpty() ? QStringLiteral("(빈칸)") : wraw),
          "Bit Depth 열에 1 ~ 1024 사이의 비트 수(예: 8)를 적으세요.");
      ok = false;
    }
    const QString sig = rp.signal.trimmed();
    if (sig.isEmpty()) {
      errors << excelErr(file, row, "C", "Signal Name이 비어 있습니다.",
          "포트 이름을 Signal Name 열에 적으세요.");
      ok = false;
    } else if (!isIdentifier(sig)) {
      errors << excelErr(file, row, "C",
          QString("Signal Name '%1'이(가) 올바른 Verilog 식별자가 아닙니다.")
              .arg(sig),
          "영문/숫자/_/$만 쓰고 숫자로 시작하지 않게, 키워드는 피하세요.");
      ok = false;
    } else if (seen.contains(sig)) {
      errors << excelErr(file, row, "C",
          QString("Signal Name '%1'이(가) 중복됩니다.").arg(sig),
          "포트 이름을 한 번씩만 적으세요.");
      ok = false;
    } else {
      seen << sig;
    }
    if (!ok) { continue; }
    MemPort p;
    p.direction = dir;
    p.width = width;
    p.signal = sig;
    p.role = rp.role.trimmed().toLower();
    p.excelRow = row;
    out << p;
  }
  return errors.isEmpty();
}

}  // namespace portdetail
}  // namespace mem
