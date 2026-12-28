#pragma once
#include <functional>
#include <string>

namespace hv {

// 큰 폴더를 열 때 스캔 → slang 파싱 → 연결 인덱스 순서로 알려 주는 단계.
enum class ProgressStage { Scan = 0, Parse = 1, Index = 2, Done = 3 };

// 진행 콜백으로 넘기는 한 시점의 상태. 모든 값은 그 시점까지 누적된 값이다.
struct LoadProgress {
  ProgressStage stage = ProgressStage::Scan;
  int filesFound = 0;    // 스캔 중 찾은 .v/.sv/.vh/.svh 수
  int sourceCount = 0;   // 스캔이 끝난 뒤 파싱할 소스 파일 수
  int headerCount = 0;
  int currentFile = 0;   // 1부터 시작(파싱 단계)
  int totalFiles = 0;
  int moduleCount = 0;   // 정의된 모듈 수
  int instanceCount = 0; // 계층 인스턴스 수
  int signalCount = 0;   // 수집된 넷(신호) 수
  double elapsedMs = 0.0;
  std::string detail;    // 세부 문구(예: 소스 읽기·문법 분석 중)
};

using ProgressCallback = std::function<void(const LoadProgress&)>;
using CancelCallback = std::function<bool()>;

// 추출 한 번에 붙이는 진행·취소 콜백. 워커 스레드에서 불린다.
struct ExtractCallbacks {
  ProgressCallback onProgress;
  CancelCallback isCancelled;

  bool cancelled() const { return isCancelled && isCancelled(); }
  void report(const LoadProgress& p) const {
    if (onProgress) { onProgress(p); }
  }
};

}  // namespace hv
