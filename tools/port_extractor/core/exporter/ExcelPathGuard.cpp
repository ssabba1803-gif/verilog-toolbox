#include "ExcelPathGuard.h"

namespace vpe {
namespace {
const std::size_t kMaxPathChars = 260;

std::size_t utf8CodePoints(const std::string& s) {
  std::size_t n = 0;
  for (const char c : s) {
    if ((static_cast<unsigned char>(c) & 0xC0) != 0x80) { ++n; }
  }
  return n;
}
}  // namespace

bool excelPathLengthOk(const std::string& utf8Path, std::string& error) {
  const std::size_t len = utf8CodePoints(utf8Path);
  if (len <= kMaxPathChars) { return true; }
  error = "Excel 저장 경로가 " + std::to_string(len) +
          "자로 260자를 넘습니다. Windows 경로 길이 제한 때문에 "
          "저장할 수 없습니다.";
  return false;
}

bool excelWritePathOk(const std::string& finalPath,
                      const std::string& writePath, std::string& error) {
  return excelPathLengthOk(finalPath, error) &&
         excelPathLengthOk(writePath, error);
}

}  // namespace vpe
