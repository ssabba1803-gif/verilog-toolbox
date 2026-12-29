#include "parser/InitFile.h"
#include "parser/InitInternal.h"

namespace mem {

bool parseHexText(const QString& text, InitValues& out,
                  QString& cause, QString& action, int maxWords,
                  bool* tooMany) {
  out = InitValues();
  out.fromCoe = false;
  bool ok = true;
  out.words = initdetail::hexTokens(
      initdetail::stripLineComments(text), ok, maxWords, tooMany);
  if (tooMany != nullptr && *tooMany) { return true; }
  if (!ok) {
    cause = QString(".hex 값 '%1'이(가) 16진수가 아닙니다.")
                .arg(out.words.value(0));
    action = "16진수 값(0~9, A~F)만 한 줄에 하나씩 적으세요.";
    out.words.clear();
    return false;
  }
  if (out.words.isEmpty()) {
    cause = ".hex 파일에 초기값이 비어 있습니다.";
    action = "16진수 값을 한 줄에 하나씩 적으세요.";
    return false;
  }
  return true;
}

}  // namespace mem
