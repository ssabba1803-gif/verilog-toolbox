#pragma once
#include <QVector>
#include "builder/InstanceOptions.h"
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {
namespace instdetail {

// [설정 확인] 배지의 설정 오류 하나를 추가한다.
void settingsError(QVector<SourceError>& errors, const QString& file,
                   const QString& cause, const QString& action);

// 옵션 count를 1..kMaxInstancesPerModule로 맞춘다. 벗어나면 오류를 남긴다.
int checkedCount(const QString& fileName, const InstanceOptions& opt,
                 QVector<SourceError>& errors);

// 슬롯 하나의 인스턴스 복사본을 만든다(이름 + 행의 네트 이름 변환).
void buildSlot(const ModuleSource& def, int slot, int count,
               const InstanceOptions& opt, int id, const QString& name,
               ModuleSource& out, QVector<SourceError>& errors);

}  // namespace instdetail
}  // namespace top
