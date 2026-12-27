#pragma once
#include <string>

namespace sig {

// "bus[3:0]" / "bus[0]" 같은 비트 범위 표기 하나를 나타낸다.
struct SliceRange {
  bool present = false;  // 슬라이스 표기가 있었는지
  int msb = 0;
  int lsb = 0;
  int width() const { return msb - lsb + 1; }
  bool overlaps(const SliceRange& o) const;  // 비트가 하나라도 겹치는가
  bool covers(const SliceRange& o) const;    // o를 통째로 포함하는가
  std::string text() const;                  // "[3:0]" / "[0]" / ""
};

SliceRange parseSlice(const std::string& text);  // 실패하면 present=false
std::string formatSlice(int msb, int lsb);
std::string trimText(const std::string& s);

}  // namespace sig
