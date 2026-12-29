#include "parser/InitFile.h"
#include "parser/InitInternal.h"

namespace mem {

bool parseCoeText(const QString& text, InitValues& out,
                  QString& cause, QString& action, int maxWords,
                  bool* tooMany) {
  out = InitValues();
  out.fromCoe = true;
  const QString clean = initdetail::stripLineComments(text);
  if (!initdetail::readRadix(clean, cause, action)) { return false; }
  const int at = clean.indexOf(
      QLatin1String("memory_initialization_vector"), 0, Qt::CaseInsensitive);
  if (at < 0) {
    cause = ".coe에 memory_initialization_vector 줄이 없습니다.";
    action = "Xilinx .coe 형식으로 다시 저장하세요.";
    return false;
  }
  const int eq = clean.indexOf(QLatin1Char('='), at);
  const int semi = eq < 0 ? -1 : clean.indexOf(QLatin1Char(';'), eq);
  if (semi < 0) {
    cause = ".coe의 memory_initialization_vector 끝에 ';'가 없습니다.";
    action = "마지막 값 뒤에 ';'를 붙이세요.";
    return false;
  }
  bool ok = true;
  out.words = initdetail::hexTokens(
      clean.mid(eq + 1, semi - eq - 1), ok, maxWords, tooMany);
  if (tooMany != nullptr && *tooMany) { return true; }
  if (!ok) {
    cause = QString(".coe 값 '%1'이(가) 16진수가 아닙니다.")
                .arg(out.words.value(0));
    action = "radix=16이면 16진수 값만 적으세요.";
    out.words.clear();
    return false;
  }
  if (out.words.isEmpty()) {
    cause = ".coe 파일에 초기값이 비어 있습니다.";
    action = "memory_initialization_vector에 값을 채우세요.";
    return false;
  }
  return true;
}

}  // namespace mem
