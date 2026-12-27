#pragma once
#include <QString>

namespace top {

// 비트 슬라이스로 쓸 수 있는 최대 비트 번호와 최대 포트 폭.
inline constexpr int kMaxNetBitIndex = 65535;
inline constexpr int kMaxPortWidth = 65536;

// Top Net Name 한 칸의 해석 결과. 예: "bus[15:8]" -> base="bus",
// sliced=true, hi=15, lo=8. "data_{i}" -> base="data_{i}",
// hasIndexPlaceholder=true. 잘못되면 ok=false와 원인·해결을 담는다.
struct NetTemplate {
  bool ok = true;
  QString error;
  QString action;
  QString base;
  bool hasIndexPlaceholder = false;
  bool sliced = false;
  int hi = 0;
  int lo = 0;
};

// Top Net Name 원문을 기본 이름 + 선택적 슬라이스로 해석한다.
NetTemplate parseNetTemplate(const QString& text);

// "{i}"를 인스턴스 번호로 바꾼 이름을 돌려준다.
QString expandIndexPlaceholder(const QString& base, int index);

// 슬라이스 표기 "[15:8]" · "[0]" · (슬라이스 아님) "".
QString sliceSuffixText(bool sliced, int hi, int lo);

// 사람이 읽는 비트 범위 표기: [7:4] 또는 [3].
QString bitRangeText(int hi, int lo);

}  // namespace top
