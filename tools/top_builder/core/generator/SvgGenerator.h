#pragma once
#include <QString>
#include <QVector>
#include "types/NetInfo.h"
#include "types/TopModel.h"

namespace top {

// 검증을 통과한 모듈·네트로 문서 삽입용 밝은 카드형 연결 블록도 SVG를
// 만든다. 외부 라이브러리 없이 순수 문자열로 생성하며 모든 텍스트의
// XML 특수문자는 이스케이프한다.
QString buildBlockSvg(const QString& topName,
                      const QVector<ModuleSource>& modules,
                      const QVector<NetInfo>& nets);

}  // namespace top
