#pragma once
#include <QString>
#include "bypass_test_util.h"
#include "types/BypassTypes.h"

namespace lintdesign {
using bypasstest::mkPort;

bypass::Design fifo6Design() {
  bypass::Design d;
  d.moduleName = "fifo6";
  d.sourceFile = "fifo6_bypass.xlsx";
  d.fromExcel = true;
  d.ports = {mkPort("input", "1", "clk"), mkPort("input", "1", "rst_n"),
             mkPort("input", "8", "din"), mkPort("input", "4", "mode"),
             mkPort("output", "8", "dout", "din"),
             mkPort("output", "1", "pready"),
             mkPort("output", "4", "mval", "4'b1010"),
             mkPort("output", "8", "hexv", "0xFF"),
             mkPort("output", "8", "decv", "42"),
             mkPort("output", "1", "flag", "1"),
             mkPort("output", "4", "zero4")};
  d.portText = "  input clk,\n  input rst_n,\n  input [7:0] din,\n"
               "  input [3:0] mode,\n  output [7:0] dout,\n"
               "  output pready,\n  output [3:0] mval,\n"
               "  output [7:0] hexv,\n  output [7:0] decv,\n"
               "  output flag,\n  output [3:0] zero4";
  return d;
}
bypass::Design fifoVDesign() {
  bypass::Design d;
  d.moduleName = "fifo_v";
  d.sourceFile = "fifo_v.v";
  d.rawHeader = true;
  d.paramText = "parameter WIDTH = 8,\nparameter AW = $clog2(WIDTH)";
  d.paramValues.insert("WIDTH", 8);
  d.paramValues.insert("AW", 3);
  d.ports = {mkPort("input", "1", "clk"), mkPort("input", "1", "rst_n"),
             mkPort("input", "8", "din"), mkPort("input", "4", "mode"),
             mkPort("output", "8", "dout"),
             mkPort("output", "1", "PREADY"),
             mkPort("output", "3", "addr")};
  d.portText = "  input  wire              clk,\n"
               "  input  wire              rst_n,\n"
               "  input  wire [WIDTH-1:0]  din,\n"
               "  input  wire [3:0]        mode,\n"
               "  output wire [WIDTH-1:0]  dout,\n"
               "  output wire              PREADY,\n"
               "  output wire [AW-1:0]     addr";
  return d;
}
bypass::Design legacyDesign() {
  bypass::Design d;
  d.moduleName = "legacy1995";
  d.sourceFile = "legacy1995.v";
  d.rawHeader = true;
  d.ports = {mkPort("input", "1", "clk"), mkPort("input", "1", "rst_n"),
             mkPort("input", "8", "data_in"),
             mkPort("output", "8", "data_out"),
             mkPort("output", "1", "valid"),
             mkPort("output", "1", "pready")};
  d.portText = "  input clk,\n  input rst_n,\n  input [7:0] data_in,\n"
               "  output [7:0] data_out,\n  output valid,\n"
               "  output pready";
  return d;
}
bypass::Design wparamDesign() {
  bypass::Design d;
  d.moduleName = "wparam";
  d.sourceFile = "wparam_bypass.xlsx";
  d.fromExcel = true;
  d.parameters = {"WIDTH"};
  d.paramValues.insert("WIDTH", 8);
  d.ports = {mkPort("input", "WIDTH", "din"),
             mkPort("output", "WIDTH", "dout", "din"),
             mkPort("output", "WIDTH", "outc", "0xFF"),
             mkPort("output", "WIDTH", "outz")};
  d.portText = "  input [WIDTH-1:0] din,\n  output [WIDTH-1:0] dout,\n"
               "  output [WIDTH-1:0] outc,\n  output [WIDTH-1:0] outz";
  return d;
}

}  // namespace lintdesign
