#pragma once
#include <QMap>
#include <QString>
#include <QVector>
#include "builder/InstanceOptions.h"
#include "types/TopModel.h"

namespace instctl {

// 인식된 파일 목록에서 파일명으로 항목을 찾는다. 없으면 nullptr.
inline const top::FoundFile* findFound(const QVector<top::FoundFile>& files,
                                       const QString& fileName) {
  for (const top::FoundFile& f : files) {
    if (f.recognized && f.fileName == fileName) { return &f; }
  }
  return nullptr;
}

// 파일명 설정이 없으면 기본 설정(×1)을 만들어 돌려준다.
inline top::InstanceOptions& ensureOption(
    QMap<QString, top::InstanceOptions>& opts, const QString& fileName) {
  auto it = opts.find(fileName);
  if (it == opts.end()) { it = opts.insert(fileName, top::InstanceOptions()); }
  return it.value();
}

inline int clampCount(int count) {
  if (count < 1) { return 1; }
  if (count > top::kMaxInstancesPerModule) {
    return top::kMaxInstancesPerModule;
  }
  return count;
}

}  // namespace instctl
