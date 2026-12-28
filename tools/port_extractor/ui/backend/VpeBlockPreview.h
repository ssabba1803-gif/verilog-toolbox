#pragma once
#include <QString>
#include <QVariantMap>
#include "../../core/types/ModuleInfo.h"

// Port Extractor 블록도 미리보기(SVG 4:3) 생성·임시 파일·PPT 복사 상태.
class VpeBlockPreview {
 public:
  void update(const vpe::ModuleInfo& module, const QString& instanceName);
  void clear();
  QVariantMap ui() const;
  bool copySvg(QString& note) const;
  const QString& svg() const { return svg_; }

 private:
  QString svg_;
  QString url_;
  QString lastPath_;
  QString stats_;
  QString inst_;
  QString module_;
  int serial_ = 0;
};
