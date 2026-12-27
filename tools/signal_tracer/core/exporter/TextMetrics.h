#pragma once
#include <string>

namespace sig {

// UTF-8 문자 하나를 읽고 바이트 수를 돌려준다. cp는 코드포인트.
size_t decodeUtf8(const std::string& s, size_t i, unsigned int& cp);

// 폰트 메트릭 없이 글자 폭을 보수적으로 어림한다(겹침 방지용).
double textWidth(const std::string& s, double sizePt, bool bold);

// maxW(pt)를 넘지 않도록 끝을 "…"로 줄인 문자열을 돌려준다.
std::string fitText(const std::string& s, double maxW, double sizePt,
                    bool bold);

}  // namespace sig
