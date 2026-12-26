#include "PortDiff.h"
#include <string>
#include "FormulaGuard.h"
#include "HtmlEscape.h"

namespace vpe {
namespace {

std::string cleanCell(const std::string& s) {
  std::string out;
  for (char c : s) {
    const unsigned char u = static_cast<unsigned char>(c);
    if (u < 0x20 || u == 0x7F) { out.push_back(' '); continue; }
    out.push_back(c);
  }
  return out;
}

std::string cellHtml(const std::string& text, const std::string& css) {
  return "<td style=\"border:1px solid #999999;padding:4px 8px;" + css +
         "\">" + escapeHtmlText(guardFormula(text)) + "</td>";
}

std::string headHtml(const char* text) {
  return "<td style=\"border:1px solid #999999;padding:4px 8px;"
         "background-color:#E8E8E8;font-weight:bold;text-align:center;"
         "white-space:nowrap;\">" + std::string(text) + "</td>";
}

std::string markColor(char mark) {
  if (mark == '+') { return "#1A7F37"; }
  if (mark == '-') { return "#CF222E"; }
  if (mark == '~') { return "#9A6700"; }
  return "#8250DF";
}

}  // namespace

std::string diffChangeMark(ChangeKind kind) {
  if (kind == ChangeKind::Added) { return "+"; }
  if (kind == ChangeKind::Removed) { return "-"; }
  if (kind == ChangeKind::WidthChanged) { return "~"; }
  return "!";
}

std::string encodeDiffTsv(const PortDiffResult& diff) {
  std::string out = "Mark\tKind\tModule\tPort\tBefore\tAfter\n";
  for (const ChangeEntry& e : diff.changes) {
    out += guardFormula(cleanCell(diffChangeMark(e.kind))) + "\t" +
           guardFormula(cleanCell(changeKindText(e.kind))) + "\t" +
           guardFormula(cleanCell(e.moduleName)) + "\t" +
           guardFormula(cleanCell(e.portName)) + "\t" +
           guardFormula(cleanCell(e.before)) + "\t" +
           guardFormula(cleanCell(e.after)) + "\n";
  }
  return out;
}

std::string encodeDiffHtml(const PortDiffResult& diff) {
  std::string out = "<html><head><meta charset=\"utf-8\"></head><body>";
  out += "<table border=\"1\" cellspacing=\"0\" cellpadding=\"4\" "
         "style=\"border-collapse:collapse;font-family:'Malgun Gothic',"
         "Arial,sans-serif;font-size:11pt;\">";
  out += "<tr>" + headHtml("Change") + headHtml("Kind") + headHtml("Module") +
         headHtml("Port") + headHtml("Before") + headHtml("After") + "</tr>";
  for (const ChangeEntry& e : diff.changes) {
    const std::string mark = diffChangeMark(e.kind);
    const std::string markCss =
        "text-align:center;font-weight:bold;color:" +
        markColor(mark.empty() ? '?' : mark[0]) + ";";
    out += "<tr>" + cellHtml(mark, markCss) +
           cellHtml(changeKindText(e.kind), "text-align:left;") +
           cellHtml(e.moduleName, "text-align:left;") +
           cellHtml(e.portName, "text-align:left;font-weight:bold;") +
           cellHtml(e.before, "text-align:left;") +
           cellHtml(e.after, "text-align:left;") + "</tr>";
  }
  out += "</table></body></html>";
  return out;
}

}  // namespace vpe
