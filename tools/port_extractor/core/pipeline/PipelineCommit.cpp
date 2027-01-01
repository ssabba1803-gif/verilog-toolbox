#include "PipelineCommit.h"
#include <string>
#include "../file_guard/FileGuard.h"

namespace vpe {
namespace pipeline {
CommitOutcome commitOutput(const OutputPlan& plan) {
  CommitOutcome out;
  std::string err;
  // 교체 전에 임시 파일을 디스크까지 내려 전원 차단 때 0바이트·옛 내용이
  // 되지 않게 한다. 백업을 옮기기 전에 확인해 실패하면 원본을 그대로 둔다.
  if (!plan.tempPath.empty() && !flushFileToDisk(plan.tempPath, err)) {
    out.error = "임시 파일 디스크 반영 실패: " + plan.tempPath + " (" +
                err + ")";
    out.state = "기존 파일 유지, 임시 파일 정리";
    removeFile(plan.tempPath);
    return out;
  }
  const bool hadBackup = !plan.backupPath.empty();
  if (hadBackup && !moveExclusive(plan.finalPath, plan.backupPath, err)) {
    out.error = "기존 파일 백업 실패: " + plan.finalPath + " (" + err + ")";
    out.state = "기존 파일 유지, 임시 파일 정리";
    removeFile(plan.tempPath);
    return out;
  }
  if (moveExclusive(plan.tempPath, plan.finalPath, err)) {
    out.ok = true;
    out.state = "저장됨";
    return out;
  }
  out.error = "최종 파일 교체 실패: " + plan.finalPath + " (" + err + ")";
  bool restored = false;
  if (hadBackup) {
    restored = moveExclusive(plan.backupPath, plan.finalPath, err);
  } else {
    // 백업이 없다는 것은 '교체 전에 최종 파일이 없었다'는 계획이다. 그 사이
    // 다른 프로세스가 최종 경로를 먼저 만들었다면(moveExclusive 실패) 그 파일은
    // 남의 결과이므로 지우지 않고 그대로 보존한다.
    restored = !fileExists(plan.finalPath);
  }
  removeFile(plan.tempPath);
  if (restored) {
    out.state = hadBackup ? "이전 파일 복원됨" : "새 파일 없음(기존 상태 유지)";
  } else if (hadBackup) {
    out.state = "백업 복원 실패(백업: " + plan.backupPath + ")";
  } else {
    out.state = "다른 프로세스가 먼저 만든 최종 파일 보존(삭제 안 함)";
  }
  return out;
}

bool rollbackOutput(const OutputPlan& plan, std::string& state) {
  std::string err;
  const bool hadBackup = !plan.backupPath.empty();
  bool ok = false;
  if (hadBackup) {
    const bool removed = !fileExists(plan.finalPath) ||
                         removeFile(plan.finalPath);
    ok = removed && moveExclusive(plan.backupPath, plan.finalPath, err);
  } else {
    ok = !fileExists(plan.finalPath) || removeFile(plan.finalPath);
  }
  if (ok) {
    state = hadBackup ? "이전 파일 복원됨: " + plan.finalPath
                      : "새 파일 삭제됨: " + plan.finalPath;
    return true;
  }
  state = hadBackup
      ? "백업 복원 실패: " + plan.finalPath + " (백업 " +
        plan.backupPath + ", " + err + ")"
      : "새 파일 삭제 실패: " + plan.finalPath + " (파일 남아 있음)";
  return false;
}
}  // namespace pipeline
}  // namespace vpe
