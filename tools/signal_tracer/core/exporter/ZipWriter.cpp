#include "ZipWriter.h"

namespace sig {
namespace {

void put16(std::string& b, uint32_t v) {
  b.push_back(static_cast<char>(v & 0xFF));
  b.push_back(static_cast<char>((v >> 8) & 0xFF));
}

void put32(std::string& b, uint32_t v) {
  for (int i = 0; i < 4; ++i) {
    b.push_back(static_cast<char>((v >> (8 * i)) & 0xFF));
  }
}

constexpr uint32_t kDosDate = (46u << 9) | (12u << 5) | 27u;  // 2026-12-27
constexpr uint32_t kDosTime = 0;

}  // namespace

// 로컬 헤더 + 파일 데이터(무압축)를 버퍼에 추가한다.
void ZipWriter::addFile(const std::string& name, const std::string& data) {
  Entry e;
  e.name = name;
  e.crc = crc32Of(data);
  e.size = static_cast<uint32_t>(data.size());
  e.offset = static_cast<uint32_t>(buf_.size());
  put32(buf_, 0x04034b50u);
  put16(buf_, 20);
  put16(buf_, 0x0800);  // UTF-8 파일명 플래그
  put16(buf_, 0);       // stored (무압축)
  put16(buf_, kDosTime);
  put16(buf_, kDosDate);
  put32(buf_, e.crc);
  put32(buf_, e.size);
  put32(buf_, e.size);
  put16(buf_, static_cast<uint32_t>(name.size()));
  put16(buf_, 0);
  buf_ += name;
  buf_ += data;
  entries_.push_back(e);
}

// 중앙 디렉터리와 EOCD를 붙여 완성된 ZIP 바이트열을 돌려준다.
std::string ZipWriter::finish() {
  uint32_t cdOffset = static_cast<uint32_t>(buf_.size());
  for (const Entry& e : entries_) {
    put32(buf_, 0x02014b50u);
    put16(buf_, 20);
    put16(buf_, 20);
    put16(buf_, 0x0800);
    put16(buf_, 0);
    put16(buf_, kDosTime);
    put16(buf_, kDosDate);
    put32(buf_, e.crc);
    put32(buf_, e.size);
    put32(buf_, e.size);
    put16(buf_, static_cast<uint32_t>(e.name.size()));
    put16(buf_, 0);
    put16(buf_, 0);
    put16(buf_, 0);
    put16(buf_, 0);
    put32(buf_, 0);
    put32(buf_, e.offset);
    buf_ += e.name;
  }
  uint32_t count = static_cast<uint32_t>(entries_.size());
  uint32_t cdSize = static_cast<uint32_t>(buf_.size()) - cdOffset;
  put32(buf_, 0x06054b50u);
  put16(buf_, 0);
  put16(buf_, 0);
  put16(buf_, count);
  put16(buf_, count);
  put32(buf_, cdSize);
  put32(buf_, cdOffset);
  put16(buf_, 0);
  return buf_;
}

}  // namespace sig
