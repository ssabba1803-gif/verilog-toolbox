#pragma once
#include <QString>
#include "../../core/types/PortInfo.h"

// 표의 짧은 점검 문구(assign 구동 · 88행 등)와 점검 여부 판정.
QString portCheckLabel(const vpe::PortInfo& p);
bool portHasIssue(const vpe::PortInfo& p);
