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
// 작업 파일의 Ports 시트 D/E열에 편집 값을 쓴다.
bool writeCells(const QString& workPath, const QMap<int, RowEdit>& edits,
                QString& error);
// 기존 targetPath를 targetPath + ".bak"으로 백업한다.
bool makeBackup(const QString& targetPath, QString& backupPath,
                QString& error);

}  // namespace editdetail
}  // namespace top
