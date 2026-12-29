#pragma once
#include <QString>
#include <QStringList>
#include <QTemporaryDir>
#include <QVector>
#include "builder/TopBuilder.h"
#include "test_util.h"
#include "xlsx_make_util.h"

namespace fpgatest {

inline QStringList header(const QStringList& extra = {}) {
  QStringList h = {"Direction", "Bit Depth", "Signal Name",
                   "Top Net Name", "Top Type", "USE_FPGA"};
  h += extra;
  return h;
}

// 4상태 표본: clk|clk(분기 없음), rstn|rstn1(ifdef/else + FF 복제),
// PRESETn|PRESETn2, MS_ctrl|NO_PORT(포트·연결 생략), dbg_out|NC(연결만 빔).
inline QVector<QStringList> baseRows() {
  return {
      {"input", "1", "clk", "clk", "input", "clk"},
      {"input", "1", "rstn", "rstn", "input", "rstn1"},
      {"input", "1", "PRESETn", "PRESETn", "input", "PRESETn2"},
      {"input", "8", "MS_ctrl", "MS_ctrl", "input", "NO_PORT"},
      {"output", "8", "y", "y_out", "output", "y_out"},
      {"output", "1", "dbg_out", "NC", "", "NC"},
  };
}

inline top::BuildResult build(QTemporaryDir& tmp, const QStringList& hdr,
                              const QVector<QStringList>& rows) {
  topx::makeBook(tmp.filePath("su1_cam.xlsx"), hdr, rows, nullptr, {});
  return top::buildFromFolder(tmp.path(), "fpga_top");
}

inline QString camStub() {
  return QStringLiteral(
      "module cam (\n"
      "  input clk,\n"
      "  input rstn,\n"
      "  input PRESETn,\n"
      "`ifndef USE_FPGA\n"
      "  input [7:0] MS_ctrl,\n"
      "`endif\n"
      "  output [7:0] y,\n"
      "  output dbg_out\n"
      ");\n"
      "  assign y = 8'd0;\n"
      "  assign dbg_out = 1'b0;\n"
      "endmodule\n");
}

}  // namespace fpgatest
