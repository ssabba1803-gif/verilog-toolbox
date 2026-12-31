#pragma once
#include <QString>
#include <QtGlobal>

namespace toolbox {

// 강제 종료 뒤 %TEMP%에 남은 미리보기 폴더·임시 파일 정리 설정.
struct TempCleanupOptions {
  QString tempDir;         // 스캔할 폴더(빈 값이면 QDir::tempPath())
  qint64 currentPid = 0;   // 이 PID의 미리보기 폴더는 지우지 않는다
  qint64 maxAgeSec = 24 * 60 * 60;
  qint64 nowSec = 0;       // 0이면 현재 시각
};

// PID가 살아 있는 프로세스인지 확인한다(권한이 없어 조회·신호가 막혀도
// 살아 있는 것으로 본다).
bool isProcessAlive(qint64 pid);
// 오래되고 이 프로세스 것이 아닌 항목만 지우고 개수를 돌려준다.
int cleanupStaleTempFiles(const TempCleanupOptions& opt);
// 앱 시작 직후 한 번 호출: 현재 PID·현재 시각 기준으로 정리한다.
int cleanupStaleTempOnStartup();

}  // namespace toolbox
