#pragma once
#include <QString>
#include "types/RowEdit.h"

namespace top {
namespace editdetail {

// 경로·길이(260자)·읽기 전용 권한·폴더 존재를 검사한다.
bool checkTarget(const QString& sourcePath, const QString& targetPath,
                 QString& error);
// 원본을 ASCII 작업 파일로 복사하고 그 경로를 돌려준다.
bool makeWorkCopy(const QString& sourcePath, const QString& targetPath,
                  QString& workPath, QString& error);
// 작업 사본을 둘 폴더를 고른다(Windows 판단, 테스트용 순수 함수).
//  dirAscii   : 저장 폴더가 그대로 ASCII인가
//  shortDir   : 저장 폴더의 8.3 ASCII 짧은 경로(없으면 빈 문자열)
//  tempDir    : 시스템 임시 폴더
//  tempUsable : tempDir을 작업 파일 경로로 쓸 수 있는가(ASCII/CP949)
//  tempSameVol: tempDir이 저장 폴더와 같은 볼륨인가
// 고를 수 없으면 빈 문자열을 돌려준다.
QString chooseWorkDir(bool dirAscii, const QString& dir,
                      const QString& shortDir, const QString& tempDir,
                      bool tempUsable, bool tempSameVol);
// 작업 파일의 Ports 시트 D/E열에 편집 값을 쓴다.
bool writeCells(const QString& workPath, const QMap<int, RowEdit>& edits,
                QString& error);
// 기존 targetPath를 targetPath + ".bak"으로 백업한다.
bool makeBackup(const QString& targetPath, QString& backupPath,
                QString& error);

}  // namespace editdetail
}  // namespace top
