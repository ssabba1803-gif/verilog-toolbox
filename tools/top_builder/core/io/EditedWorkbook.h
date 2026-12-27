#pragma once
#include <QMap>
#include <QString>
#include "types/RowEdit.h"

namespace top {

// sourcePath의 Ports 시트 D열(Top Net Name)·E열(Top Type)을 edits(행→값)로
// 고쳐 targetPath에 저장한다. 다른 행·시트·헤더는 그대로 보존한다.
// backup이 true이고 targetPath가 이미 있으면 targetPath + ".bak"에 먼저
// 복사한 뒤 원자적으로 교체한다(실패하면 원본은 그대로 유지).
bool saveEditedWorkbook(const QString& sourcePath, const QString& targetPath,
                        const QMap<int, RowEdit>& edits, bool backup,
                        QString& backupPath, QString& error);

}  // namespace top
