#pragma once
#include <QString>
#include <QtGlobal>

namespace toolbox {
namespace tempcleanup {

// 강제 종료 뒤 %TEMP%에 남는 생성물의 이름 규칙(부작용 없는 순수 함수).
// 미리보기 폴더 "<접두사><PID>"(PID가 숫자뿐)면 PID를 채우고 true.
bool previewDirPid(const QString& name, qint64* pid);
// slang 준비 폴더 "vt_hier_<에포크ms>_<PID>"면 PID를 채우고 true.
bool hierStageDirPid(const QString& name, qint64* pid);
// 이름에 PID가 든 정리 대상 폴더(미리보기·slang 준비)면 PID를 채우고 true.
bool tempDirPid(const QString& name, qint64* pid);
// 공용 작업 폴더 묶음 이름(verilog-port-extractor).
bool isSharedWorkDir(const QString& name);
// 공용 작업 폴더 안의 작업 폴더 "vpe_<날짜>_<시각>_<ms>_<PID>_<hex>".
bool workDirPid(const QString& name, qint64* pid);
// %TEMP% 바로 아래의 정리 대상 임시 파일 이름인가.
bool isTempFileName(const QString& name);

}  // namespace tempcleanup
}  // namespace toolbox
