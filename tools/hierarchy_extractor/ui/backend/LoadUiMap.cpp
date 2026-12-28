#include "backend/LoadUi.h"
#include "backend/LoadUiText.h"

namespace hierui {

QVariantMap LoadUi::toMap() const {
  QVariantMap m;
  m.insert("state", state_);
  m.insert("active", active_);
  m.insert("stage", stage_);
  m.insert("title", loadStageTitle(stage_));
  m.insert("detail", detail_);
  m.insert("elapsed", loadSeconds(elapsedMs_));
  m.insert("fraction", fraction_);
  m.insert("files", files_);
  m.insert("sources", sources_);
  m.insert("modules", modules_);
  m.insert("instances", instances_);
  m.insert("signals", signals_);
  m.insert("doneText", doneText_);
  return m;
}

}  // namespace hierui
