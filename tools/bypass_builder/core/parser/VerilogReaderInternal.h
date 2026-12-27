#pragma once
#include <QMap>
#include <QString>
#include "types/BypassTypes.h"
#include "types/ExtractResult.h"

namespace vpe {
struct ModuleInfo;
}

namespace bypass {
namespace vdetail {

// 파라미터 원문에서 기본값을 읽어 폭 계산용 표를 만든다.
QMap<QString, qlonglong> parseParamDefaults(const QString& paramText);

// vpe ModuleInfo의 포트를 Design으로 옮긴다. inout이 있으면 오류.
bool collectPorts(const vpe::ModuleInfo& mod, const QString& fileName,
                  Design& out, QVector<SourceError>& errors);

// .v 원문 헤더에서 파라미터·포트 선언 블록을 채운다.
bool fillHeader(const QString& path, Design& design,
                QVector<SourceError>& errors);

// vpe 분석 실패 시 사용자에게 보여 줄 3단 오류 문구.
QString resultErrorText(const vpe::ExtractResult& res,
                        const QString& fileName);

}  // namespace vdetail
}  // namespace bypass
