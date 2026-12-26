#pragma once
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/TopModel.h"

namespace top {

// 서브모듈 하나의 시뮬레이션/린트용 빈 껍데기(Verilog-2001) 텍스트.
// 포트 방향·폭은 로드된 Excel 정의와 정확히 같게 만들고, 폭 식에 쓰인
// 파라미터는 기본값 8로 선언한다.
QString submoduleStubText(const ModuleSource& module,
                          const QStringList& params);

// 같은 모듈명은 한 번만 만든다. key=저장 파일명 "<module>_stub.v".
QMap<QString, QString> buildSubmoduleStubs(
    const QVector<ModuleSource>& modules, const QStringList& params);

}  // namespace top
