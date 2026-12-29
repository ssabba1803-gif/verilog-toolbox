#pragma once
#include <QMap>
#include <QString>
#include <QVector>
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top::builderfiles {

// 파일 경로 하나를 FoundFile로 해석한다. 규칙 위반·번호 중복이면 오류 추가.
bool makeFoundFile(const QString& raw, FoundFile& f,
                   QMap<int, QString>& seen,
                   QVector<SourceError>& errors);

}  // namespace top::builderfiles
