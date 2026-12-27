#pragma once
#include <QMap>
#include <QString>
#include "builder/InstanceOptions.h"
#include "types/BuildResult.h"

namespace top {

// 폴더의 su<숫자>_<모듈명>.xlsx들을 읽어 검증하고 Top Verilog 코드까지 만든다.
// 오류가 하나라도 있으면 ok=false·code 빈 문자열로 돌려준다.
// autoMatch가 true면 Top Net Name/Top Type이 둘 다 빈 행을 먼저 자동 매칭한다.
// opts는 파일명별 인스턴스 설정이며, 없으면 1개·자동 번호 없음(기존 동작)이다.
BuildResult buildFromFolder(
    const QString& folderPath, const QString& topName,
    bool autoMatch = false,
    const QMap<QString, InstanceOptions>& opts = {});

// 이미 읽어 둔 결과(modules·nets·params)로 Top 모듈명만 바꿔 다시 생성한다.
bool regenerateTop(const BuildResult& parsed, const QString& topName,
                   QString& code, QString& error);

}  // namespace top
