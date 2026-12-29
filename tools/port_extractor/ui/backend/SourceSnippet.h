#pragma once
#include <QVariantMap>
#include "../../core/types/PortInfo.h"

// 점검 문구의 소스 파일에서 대상 줄 주변(±4줄)을 읽기 전용으로 잘라 돌려준다.
QVariantMap buildCheckSnippet(const vpe::PortInfo& p);
