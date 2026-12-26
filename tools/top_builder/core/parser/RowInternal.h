#pragma once
#include <QString>
#include <QVector>
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {
namespace rowdetail {

void addRowError(QVector<SourceError>& errors, const QString& file, int row,
                 const char* col, const QString& cause,
                 const QString& action);

// A열 Direction 검사. input/output이면 true, inout·그 외는 오류.
bool checkDirection(InputRow& row, const QString& file,
                    QVector<SourceError>& errors);

// B열 Bit Depth 검사(1 이상 정수 또는 허용 문자 폭 식).
bool checkBitDepth(InputRow& row, const QString& file,
                   QVector<SourceError>& errors);

// C열 Signal Name 검사.
bool checkSignal(InputRow& row, const QString& file,
                 QVector<SourceError>& errors);

// D·E열 Top Net Name · Top Type 검사. isNet/isNc/isConst 플래그를 채운다.
bool checkTopSide(InputRow& row, const QString& file,
                  QVector<SourceError>& errors);

}  // namespace rowdetail
}  // namespace top
