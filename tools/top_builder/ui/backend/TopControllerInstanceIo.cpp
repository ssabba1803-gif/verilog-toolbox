#include "backend/TopAppController.h"
#include "builder/TopBuilder.h"

void TopAppController::pruneOptions() {
  QStringList keep;
  for (const top::FoundFile& f : last_.files) {
    if (f.recognized) { keep << f.fileName; }
  }
  for (auto it = instOpts_.begin(); it != instOpts_.end();) {
    if (!keep.contains(it.key())) { it = instOpts_.erase(it); }
    else { ++it; }
  }
}
