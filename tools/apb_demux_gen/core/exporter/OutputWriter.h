#pragma once
#include <QString>
#include <QStringList>
#include "types/DemuxTypes.h"

namespace apb_demux {

// 결과 폴더에 global_define.vh 와 apb_demux_<SubTop>.v 를 저장한다.
// files에 실제로 쓴 파일 이름(순서대로)을, 실패 시 error에 사유를 담는다.
bool writeOutputs(const DemuxResult& res, const QString& dir,
                  QStringList& files, QString& error);

// 텍스트 파일 하나를 QSaveFile로 안전하게 쓴다.
bool writeTextFile(const QString& path, const QString& text, QString& error);

}  // namespace apb_demux
