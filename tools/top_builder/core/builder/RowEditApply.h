#pragma once
#include <QVector>
#include "types/RowEdit.h"
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {

// defs의 각 행에 편집 값을 입힌 뒤, 그 행의 예전 행 오류를 지우고 다시 검증한다.
// 편집이 없는 행은 건드리지 않는다.
void applyRowEdits(QVector<ModuleSource>& defs, const RowEditMap& edits,
                   QVector<SourceError>& errors);

// 편집된 값이 원래 값과 같아지면 edits에서 그 행을 지운다(진짜 변경만 남김).
void pruneNoopEdit(RowEditMap& edits, const QString& file, int row);

}  // namespace top
