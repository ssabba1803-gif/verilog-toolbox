#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/NetInfo.h"
#include "types/TopModel.h"

namespace top {

// 검증을 통과한 모듈·네트 목록으로 순수 Verilog-2001 Top 모듈 코드를 만든다.
// 순서: 헤더 주석 → module 포트(input→output) → 내부 wire → 인스턴스 →
// endmodule. 실패하면 error에 이유를 담고 false를 돌려준다.
bool generateTop(const QString& topName, const QVector<ModuleSource>& modules,
                 const QVector<NetInfo>& nets, const QStringList& params,
                 QString& code, QString& error);

}  // namespace top
