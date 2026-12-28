#pragma once
#include <QString>
#include <QVector>
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {
namespace concatdetail {

void addConcatError(QVector<SourceError>& errors, const QString& file, int row,
                    const char* col, const QString& cause,
                    const QString& action);

// Port/Net Bits 문자열("[15:8]" 등)을 hi/lo로 읽는다.
bool parseBits(const QString& text, const QString& base, int& hi, int& lo);

// concat 행 하나에 대응하는 '연접 분해' 항목들을 검사한다.
// 한 항목이라도 있어야 하며, 없으면 오류를 남긴다.
void checkPortConcat(const ModuleSource& m, const InputRow& row,
                     QVector<SourceError>& errors);

// '연접 분해' 항목 하나를 검사하고 Port Bits 폭을 w에 담는다.
bool checkItem(const ModuleSource& m, const InputRow& row,
               const ConcatRow& c, int& w, QVector<SourceError>& errors);
bool checkConstItem(const QString& file, const InputRow& row,
                    const ConcatRow& c, QVector<SourceError>& errors);
void validateModuleConcat(const ModuleSource& m,
                          QVector<SourceError>& errors);

}  // namespace concatdetail
}  // namespace top
