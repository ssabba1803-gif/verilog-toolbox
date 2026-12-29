#include "BlockDiagramInternal.h"

namespace vpe {
namespace bd {

void appendSides(std::string& o, const ModuleInfo& m,
                 const BlockDiagramOptions& opt) {
  appendSide(o, m, 0, opt);
  appendSide(o, m, 1, opt);
  appendInouts(o, m, opt);
}

}  // namespace bd
}  // namespace vpe
