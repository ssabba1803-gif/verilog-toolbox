#pragma once
#include "verify_fixture.h"

namespace vtest {

// L2 전용 기준 픽스처: 슬라이스·상수·NC·입력 연접(상수 포함)·출력 연접.
// 파라미터 폭이 없어 iverilog로 바로 컴파일·시뮬레이션된다.
inline top::BuildResult l2Fixture() {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> lr = {
      row(2, "input", "8", "d", "din", "input"),
      row(3, "input", "4", "hi", "bus[7:4]", "wire"),
      row(4, "input", "4", "lo", "bus[3:0]", "wire"),
      row(5, "output", "8", "q", "dout", "output"),
      row(6, "input", "1", "en", "en", "input"),
      row(7, "output", "1", "flag", "NC", "nc"),
      row(8, "input", "4", "mode", "4'hF", "const"),
      row(9, "input", "16", "aa", "{bb,cc,4'hA}", "concat")};
  top::ModuleSource leaf = testutil::makeModule(1, "leaf", lr, errors);
  leaf.concatRows = {
      {9, "aa", "[15:8]", "bb", "[7:0]", "선언", "wire"},
      {10, "aa", "[7:4]", "cc", "[3:0]", "선언", "wire"},
      {11, "aa", "[3:0]", "4'hA", "", "상수", "const"}};
  QVector<top::InputRow> sr = {
      row(2, "input", "1", "clk", "clk", "input"),
      row(3, "output", "8", "data", "bus", "wire"),
      row(4, "output", "8", "bb", "bb", "wire"),
      row(5, "output", "4", "cc", "cc", "wire")};
  top::ModuleSource src = testutil::makeModule(2, "src", sr, errors);
  QVector<top::InputRow> zr = {
      row(2, "output", "12", "zz", "{p,q}", "concat")};
  top::ModuleSource clo = testutil::makeModule(3, "clo", zr, errors);
  clo.concatRows = {
      {2, "zz", "[11:4]", "p", "[7:0]", "선언", "wire"},
      {3, "zz", "[3:0]", "q", "[3:0]", "선언", "wire"}};
  QVector<top::InputRow> cr = {
      row(2, "input", "8", "ip", "p", "wire"),
      row(3, "input", "4", "iq", "q", "wire")};
  top::ModuleSource cld = testutil::makeModule(4, "cld", cr, errors);
  return makeBuild("top_v", {leaf, src, clo, cld}, errors);
}

}  // namespace vtest
