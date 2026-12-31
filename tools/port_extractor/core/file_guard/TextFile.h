#pragma once
#include <cstddef>
#include <string>

namespace vpe {

// 소스 파일 하나의 읽기 상한(64 MiB). 크기를 먼저 검사하지 않고 스트림으로
// 한도+1바이트까지만 읽어, 읽는 도중 파일이 커져도 메모리를 지킨다.
inline constexpr std::size_t kMaxSourceBytes = 64u * 1024u * 1024u;

enum class ReadResult { Ok, OpenFailed, TooLarge, ReadFailed };

// path를 최대 limit바이트까지만 읽는다. 한 바이트라도 넘으면 TooLarge.
ReadResult readFileCapped(const std::string& path, std::size_t limit,
                          std::string& out);
// 상한(kMaxSourceBytes) 안의 파일만 읽는다. 초과 시 false.
bool readAllBytes(const std::string& path, std::string& out);
bool writeAllBytes(const std::string& path, const std::string& data);
}  // namespace vpe
