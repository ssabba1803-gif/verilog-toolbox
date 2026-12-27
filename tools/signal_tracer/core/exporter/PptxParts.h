#pragma once
#include <string>
#include "LayoutPlan.h"

namespace sig {

// 네이티브 편집 가능한 4:3 PPTX 패키지의 각 XML 파트 생성기.
struct PptxOptions {
  std::string title = "Signal Trace";
};

namespace pptx {

std::string partContentTypes(int slideCount);
std::string partRelsRoot();
std::string partPresentation(int slideCount);
std::string partPresentationRels(int slideCount);
std::string partSlideMaster();
std::string partSlideMasterRels();
std::string partSlideLayout();
std::string partSlideLayoutRels();
std::string partTheme();
std::string partPresProps();
std::string partCore(const std::string& title);
std::string partApp(int slideCount);
std::string partSlideRels();
std::string partSlideXml(const LayoutPlan& plan);

}  // namespace pptx
}  // namespace sig
