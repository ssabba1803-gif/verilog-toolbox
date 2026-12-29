#include "VpeBlockPreview.h"
#include "ClipboardCopier.h"
#include "exporter/BlockDiagram.h"

void VpeBlockPreview::clear() {
  module_ = vpe::ModuleInfo();
  hasModule_ = false;
  active_ = -1;
  svg_.clear();
  url_.clear();
  stats_.clear();
  inst_.clear();
  moduleName_.clear();
}

QVariantMap VpeBlockPreview::ui() const {
  QVariantMap m;
  m.insert("blockUrl", url_);
  m.insert("blockStats", stats_);
  m.insert("blockInst", inst_);
  m.insert("blockModule", moduleName_);
  m.insert("blockKey", moduleName_ + "|" + inst_ + "|" +
           QString::number(module_.ports.size()));
  return m;
}

bool VpeBlockPreview::copySvg(QString& note) const {
  if (!hasModule_ || svg_.isEmpty()) { return false; }
  const std::string clean =
      vpe::buildBlockDiagramSvg(module_, inst_.toStdString());
  ClipboardCopier::copySvg(QString::fromStdString(clean));
  note = QStringLiteral(
      "PPT 도형 복사: 벡터 SVG를 클립보드에 복사했습니다. PowerPoint에서 "
      "붙여넣기(Ctrl+V) 후 [도형으로 변환]을 누르면 개별 도형으로 편집됩니다.");
  return true;
}
