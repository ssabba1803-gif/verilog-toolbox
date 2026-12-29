#include <string>
#include "TopLinkLogicInternal.h"

namespace vpe {
namespace toplogic {
namespace {
std::string aliasSuffix(const std::string& alias) {
  return alias.empty() ? std::string() : ", " + alias;
}
}  // namespace

std::string locText(const Finding& f) {
  const std::string l = "L" + std::to_string(f.line);
  if (f.topFile) { return l; }
  return f.fileBase + ":" + std::to_string(f.line);
}

std::string locRangeText(const Finding& f) {
  if (f.endLine <= f.line) { return locText(f); }
  if (f.topFile) {
    return "L" + std::to_string(f.line) + "~L" +
           std::to_string(f.endLine);
  }
  return f.fileBase + ":" + std::to_string(f.line) + "~" +
         std::to_string(f.endLine);
}

std::string logicTag(const Finding& f) {
  if (f.kind == "assign") { return "Top assign"; }
  if (f.kind == "ff") { return "Top FF"; }
  if (f.kind == "comb") { return "Top comb"; }
  return "Top 로직 입력";
}

std::string driverNote(const Finding& f, const std::string& alias) {
  std::string out = "점검해 보세요: ";
  if (f.kind == "assign") {
    out += "assign " + locRangeText(f) + " (" + f.exprText +
           aliasSuffix(alias) + ")";
    return out;
  }
  out += f.headText + " " + locRangeText(f);
  if (alias.empty()) { return out; }
  return out + " (" + alias + ")";
}

std::string readOnlyNote(const Finding& f) {
  std::string kind = "always_comb";
  if (f.srcKind == "assign") { kind = "assign"; }
  if (f.srcKind == "ff") { kind = "always"; }
  return "점검해 보세요: " + kind + " " + locRangeText(f) +
         "에서 읽기만 함";
}

TopCheckInfo checkInfoOf(const Finding& f) {
  TopCheckInfo c;
  c.kind = f.kind;
  c.srcKind = f.srcKind;
  c.file = f.file;
  c.fileBase = f.fileBase;
  c.topFile = f.topFile;
  c.line = f.line;
  c.endLine = f.endLine;
  c.expr = f.exprText;
  return c;
}

}  // namespace toplogic
}  // namespace vpe
