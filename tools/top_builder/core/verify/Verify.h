#pragma once
#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/BuildResult.h"
#include "verify/VerifyCompare.h"
#include "verify/VerifyTypes.h"

namespace top::verify {

// 빌드 결과(modules·nets·params·code)를 그대로 L1 정적 왕복 검증한다.
VerifyResult verifyBuild(const QString& topName, const BuildResult& build);

// 구성요소를 직접 줘 검증한다(테스트·변조 확인용).
VerifyResult verifyTopCode(
    const QString& topName, const QVector<ModuleSource>& modules,
    const QVector<NetInfo>& nets, const QStringList& params,
    const QString& topCode,
    const QHash<QString, QString>& stubOverrides = {});

// 엑셀 폴더에서 읽은 기준표(excel)로 기존 외부 top.v를 L1 왕복 검증한다.
VerifyResult verifyExternalTop(const QString& topName,
                               const BuildResult& excel,
                               const QString& topCode);

// top.v 텍스트에서 첫 module 선언의 이름을 찾는다(주석 제외).
QString detectTopModuleName(const QString& topCode);

}  // namespace top::verify
