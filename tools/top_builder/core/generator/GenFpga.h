#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/NetInfo.h"
#include "types/TopModel.h"

namespace top {
namespace gen {

// USE_FPGA 조건 열의 넷 이름이 기본 넷+1~4인 행이 쓰는 기본 리셋 넷 목록
// (처음 나온 순서, 중복 제거). 예: {"rstn"} 또는 {"rstn", "PRESETn"}.
QStringList resetReplBases(const QVector<ModuleSource>& modules);

// 복제 FF 블록에 쓸 클록 이름. Top 입력 넷 중 클록 후보가 정확히 하나면
// 그 이름, 없거나 여러 개면 기본 "clk"와 ambiguous=true.
QString resetClockName(const QVector<NetInfo>& nets, bool* ambiguous);

// `ifdef USE_FPGA 안의 (* dont_touch *) 1-FF 지연 복제 블록(base1~4).
QString resetReplBlock(const QString& base, const QString& clk);

}  // namespace gen
}  // namespace top
