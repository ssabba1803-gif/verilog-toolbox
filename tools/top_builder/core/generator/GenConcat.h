#pragma once
#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/NetInfo.h"
#include "types/TopModel.h"

namespace top {
namespace gen {

// concat 행들로 만들 자동 wire 선언·assign 줄과 인스턴스별 wire 이름 표.
struct CatWireDecl {
  QString bitDepth;
  QString name;
};

struct ConcatOutput {
  QStringList wireLines;
  QVector<CatWireDecl> wireItems;     // 정렬 출력용 wire 선언 항목
  QStringList assignLines;
  QHash<QString, QString> wireByRow;  // key: instanceName#excelRow
};

// "연접 분해" 행에 맞춰 wire [W-1:0] <inst>_<port>_cat 와 assign을 만든다.
ConcatOutput planConcat(const QVector<ModuleSource>& modules,
                        const QVector<NetInfo>& nets);

}  // namespace gen
}  // namespace top
