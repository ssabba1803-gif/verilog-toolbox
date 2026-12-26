#pragma once
#include <QString>
#include <QVector>
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {

// 한 행의 5열 값을 검사하고 정규화한다(방향·타입 소문자화, 종류 플래그).
// 오류는 errors에 (파일명·행·열·원인·조치)로 추가하고 row.valid를 정한다.
void validateRow(InputRow& row, const QString& fileName,
                 QVector<SourceError>& errors);

// 자동 매칭용: Top Net Name/Top Type의 D·E열 검사만 건너뛰고
// Direction·Bit Depth·Signal Name을 검사한다.
bool validateRowWithoutTop(InputRow& row, const QString& fileName,
                           QVector<SourceError>& errors);

}  // namespace top
