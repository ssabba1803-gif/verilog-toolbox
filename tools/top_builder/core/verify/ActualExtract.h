#pragma once
#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/TopModel.h"
#include "verify/ActualTypes.h"

namespace top::verify {

// slang Verilog 파서가 이 빌드에 연결되어 있는가.
bool slangAvailable();

// top.v와 L1 블랙박스 스텁을 slang으로 다시 읽어 실제 연결을 뽑는다.
// stubOverrides(모듈명 → 스텁 원문)는 변조 테스트·외부 대조용이며, 없으면
// Excel 행으로 스텁을 만든다.
RawTop extractActual(const QString& topName, const QString& topCode,
                     const QVector<ModuleSource>& modules,
                     const QStringList& params,
                     const QHash<QString, QString>& stubOverrides);

// 내부: 임시 파일들을 slang으로 해석한다(ExtractInternal.cpp).
RawTop runSlangFiles(const QStringList& files, const QString& topName);

}  // namespace top::verify
