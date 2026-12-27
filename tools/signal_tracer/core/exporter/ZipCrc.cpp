#include "ZipWriter.h"

namespace sig {
namespace {

void buildTable(uint32_t* table) {
  for (uint32_t i = 0; i < 256; ++i) {
    uint32_t c = i;
    for (int k = 0; k < 8; ++k) {
      c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : (c >> 1);
    }
    table[i] = c;
  }
}

}  // namespace

uint32_t crc32Of(const std::string& data) {
  static uint32_t table[256];
  static bool ready = false;
  if (!ready) {
    buildTable(table);
    ready = true;
  }
  uint32_t crc = 0xFFFFFFFFu;
  for (unsigned char c : data) {
    crc = table[(crc ^ c) & 0xFF] ^ (crc >> 8);
  }
  return crc ^ 0xFFFFFFFFu;
}

}  // namespace sig
