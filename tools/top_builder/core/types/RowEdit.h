#pragma once
#include <QMap>
#include <QString>

namespace top {

// 연결 점검 패널에서 한 Excel 행에 적용한 미저장 편집 값.
struct RowEdit {
  QString topNet;
  QString topType;
  QString origNet;   // 처음 편집할 때의 원래 값(되돌리기 판단용)
  QString origType;
};

// 파일명 → Excel 행(1-based) → 편집 값.
using FileRowEdits = QMap<int, RowEdit>;
using RowEditMap = QMap<QString, FileRowEdits>;

}  // namespace top
