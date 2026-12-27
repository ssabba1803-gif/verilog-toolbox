#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace sig {

uint32_t crc32Of(const std::string& data);

// 외부 라이브러리 없는 최소 ZIP 작성기 (무압축 stored, UTF-8 파일명).
class ZipWriter {
 public:
  void addFile(const std::string& name, const std::string& data);
  std::string finish();
  size_t entryCount() const { return entries_.size(); }

 private:
  struct Entry {
    std::string name;
    uint32_t crc = 0;
    uint32_t size = 0;
    uint32_t offset = 0;
  };
  std::string buf_;
  std::vector<Entry> entries_;
};

}  // namespace sig
