#pragma once
#include <string>

namespace vpe {
// 파일 내용을 디스크까지 내린다(fsync/FlushFileBuffers).
bool flushFileToDisk(const std::string& path, std::string& error);
bool moveReplace(const std::string& src, const std::string& dst,
                 std::string& error);
bool moveExclusive(const std::string& src, const std::string& dst,
                   std::string& error);
bool fileExists(const std::string& path);
bool removeFile(const std::string& path);
}  // namespace vpe
