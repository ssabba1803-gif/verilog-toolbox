#include "BlockDiagramInternal.h"

namespace vpe {

std::string buildBlockDiagramSvg(const ModuleInfo& module,
                                 const std::string& instanceName,
                                 const BlockDiagramOptions& opt) {
  std::string o;
  o.reserve(8192);
  o += "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"720\" "
       "height=\"540\" viewBox=\"0 0 720 540\">\n";
  bd::appendBackdrop(o);
  bd::appendBox(o, module, instanceName);
  bd::appendSides(o, module, opt);
  o += "</svg>\n";
  return o;
}

}  // namespace vpe
