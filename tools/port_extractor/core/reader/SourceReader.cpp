#include "SourceReader.h"
#include <string>
#include "../file_guard/PathUtil.h"
#include "../file_guard/TextFile.h"
#include "Cp949Codec.h"
#include "EncodingDetector.h"

namespace vpe {
namespace {
std::string normalizeNewlines(const std::string& in) {
  std::string out;
  out.reserve(in.size());
  for (size_t i = 0; i < in.size(); ++i) {
    char ch = in[i];
    if (ch == '\r' && i + 1 < in.size() && in[i + 1] == '\n') { ++i; }
    if (ch == '\r') { out.push_back('\n'); continue; }
    out.push_back(ch);
  }
  return out;
}

std::string readErrorText(ReadResult rr, const std::string& path) {
  if (rr == ReadResult::OpenFailed) {
    return "파일을 열 수 없음: " + path;
  }
  if (rr == ReadResult::TooLarge) {
    return "파일이 너무 큽니다(최대 64 MiB). 큰 소스는 파일을 나눠 다시 "
           "시도하세요: " + path;
  }
  return "파일을 읽을 수 없음: " + path;
}
}  // namespace

SourceText readSourceText(const std::string& path) {
  SourceText out;
  out.path = path;
  std::string bytes;
  const ReadResult rr = readFileCapped(path, kMaxSourceBytes, bytes);
  if (rr != ReadResult::Ok) {
    out.error = readErrorText(rr, path);
    return out;
  }
  EncodingKind kind = detectEncoding(bytes);
  out.encoding = kind;
  if (kind == EncodingKind::Unknown) {
    out.error = "인코딩 판별 실패(UTF-8/CP949 아님): " + path;
    return out;
  }
  if (kind == EncodingKind::Cp949) {
    out.text = normalizeNewlines(cp949ToUtf8(bytes));
  } else {
    out.text = normalizeNewlines(stripUtf8Bom(bytes));
  }
  out.ok = true;
  return out;
}
}  // namespace vpe
