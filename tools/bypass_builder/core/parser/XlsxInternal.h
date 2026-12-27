#pragma once
#include <QString>
#include <QStringList>
#include "types/BypassTypes.h"

namespace bypass {
namespace xdetail {

SourceError excelErr(const QString& file, int row, const QString& col,
                     const QString& cause, const QString& action);

// 파일명 stem에서 모듈명을 만든다(_ports·_bypass·_template 접미사 제거).
QString moduleFromStem(const QString& path);

// A열 Direction을 검사하고 소문자로 정규화한다.
bool checkDirection(const QString& rawDir, BypassPort& port,
                    const QString& file, int r,
                    QVector<SourceError>& errors);

// B열 Bit Depth를 검사하고 숫자 폭/폭 식을 채운다.
bool readBitDepth(BypassPort& port, const QString& file, int r,
                  QVector<SourceError>& errors);

// 한 행(A~F열 값)을 검사해 포트를 추가한다(빈 행은 건너뜀).
void readPortRow(const QStringList& cells, const QString& file, int r,
                 Design& out, QStringList& seen,
                 QVector<SourceError>& errors);

// 폭 식에서 파라미터를 뽑고 portText를 완성한다.
bool finalizeDesign(Design& out, const QString& file,
                    QVector<SourceError>& errors);

}  // namespace xdetail
}  // namespace bypass
