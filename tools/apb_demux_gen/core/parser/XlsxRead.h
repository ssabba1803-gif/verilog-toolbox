#pragma once
#include <QString>
#include <QVector>
#include "types/DemuxTypes.h"

namespace apb_demux {

// Excel에서 읽은 원본 행 목록 + 실패 시 파일 수준 오류 1건.
struct RawSheet {
  QString sheetName;
  QVector<RawRow> rows;
  bool hasFileIssue = false;
  Issue fileIssue;
};

// APB 주소 맵 Excel(.xlsx)을 읽어 SubTop/Algorithm/BASE/END/Description 행을
// 모은다. 필요한 헤더가 있는 시트를 찾고, 없으면 파일 수준 오류를 만든다.
bool readExcelRows(const QString& path, RawSheet& out);

}  // namespace apb_demux
