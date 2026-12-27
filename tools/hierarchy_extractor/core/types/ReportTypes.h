#pragma once
#include <string>
#include <vector>

namespace hv {

// One Excel sheet worth of strings (sheet name, header row, data rows).
struct SheetModel {
  std::string name;
  std::vector<std::string> headers;
  std::vector<std::vector<std::string>> rows;
};

struct ReportBook {
  std::vector<SheetModel> sheets;
};

}  // namespace hv
