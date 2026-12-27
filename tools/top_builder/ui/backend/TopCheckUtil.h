#pragma once
#include <QVariantList>
#include "types/BuildResult.h"
#include "types/RowEdit.h"

namespace checkui {

// 필터(all/unconnected/error)에 맞는 연결 점검 항목만 QML 맵으로 만든다.
QVariantList issuesToVariant(const top::BuildResult& last,
                             const QString& filter);
// 저장 전 수정값(원래 값 → 새 값) 목록을 QML 맵으로 만든다.
QVariantList editedRowsToVariant(const top::RowEditMap& edits,
                                 const top::BuildResult& last);

}  // namespace checkui
