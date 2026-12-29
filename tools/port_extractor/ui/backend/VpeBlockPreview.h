#pragma once
#include <QString>
#include <QVariantMap>
#include "../../core/types/ModuleInfo.h"

// Port Extractor 블록도 미리보기(SVG 4:3) 생성·임시 파일·PPT 복사 상태.
class VpeBlockPreview {
 public:
  void update(const vpe::ModuleInfo& module, const QString& instanceName);
  void clear();
  void setActivePort(int index);
  QVariantMap ui() const;
  bool copySvg(QString& note) const;
  const QString& svg() const { return svg_; }

 private:
  void rebuild();
  bool writeSvg(const QString& svg);
  vpe::ModuleInfo module_;
  QString inst_, moduleName_, stats_, svg_, url_, lastPath_;
  int active_ = -1;
  int serial_ = 0;
  bool hasModule_ = false;
};
