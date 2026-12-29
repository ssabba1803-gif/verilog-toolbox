#pragma once
#include <QDir>
#include <QPair>
#include <QString>
#include <QStringList>
#include <QVector>

namespace apb_demux {

// 같은 폴더의 스테이징 폴더에 전 파일을 먼저 쓰고, 기존 파일은
// 타임스탬프 백업 폴더로 옮긴 뒤 교체한다. 중간 실패 시 기존 폴더는
// 바뀌지 않는다(되돌림 포함). items = (파일 이름, 본문).
bool writeOutputsStaged(const QVector<QPair<QString, QString>>& items,
                        const QDir& d, QStringList& files, QString& error);

}  // namespace apb_demux
