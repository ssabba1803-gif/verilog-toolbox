#pragma once
#include <QMap>
#include <QVector>
#include "builder/InstanceOptions.h"
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {

// 파일별 모듈 정의(파일 하나당 1개)를 설정대로 여러 인스턴스로 펼친다.
// 행의 Top Net Name에서 {i}를 슬롯 번호로 바꾸고, 자동 번호가 켜져
// 있으면 공통 clk·rst가 아닌 네트에 _<슬롯>을 붙인다.
// 인스턴스 이름 중복·형식 오류·인스턴스 수 범위는 [설정 확인] 오류다.
QVector<ModuleSource> expandModuleInstances(
    const QVector<ModuleSource>& defs,
    const QMap<QString, InstanceOptions>& opts,
    QVector<SourceError>& errors);

}  // namespace top
