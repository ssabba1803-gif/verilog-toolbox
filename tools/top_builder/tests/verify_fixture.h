#pragma once
#include <QString>
#include <QVector>
#include "verify_test_util.h"

namespace vtest {

inline top::InputRow row(int r, const char* dir, const char* width,
                         const char* signal, const char* net,
                         const char* type) {
  return testutil::makeRow(r, dir, width, signal, net, type);
}

// 일반 연결 기준 픽스처: input/output/wire 슬라이스/NC/상수/점검/SKIP.
inline top::BuildResult baseFixture() {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> lr = {
      row(2, "input", "8", "d", "din", "input"),
      row(3, "input", "4", "hi", "bus[7:4]", "wire"),
      row(4, "input", "4", "lo", "bus[3:0]", "wire"),
      row(5, "output", "8", "q", "dout", "output"),
      row(6, "input", "1", "en", "en", "input"),
      row(7, "output", "1", "flag", "NC", "nc"),
      row(8, "input", "4", "mode", "4'hF", "const"),
      row(9, "input", "1", "note_in", "spare_net", "wire"),
      row(10, "input", "WIDTH", "pw", "cfg", "input")};
  lr[7].checkNote = "점검해 보세요: assign L88";
  QVector<top::InputRow> sr = {
      row(2, "output", "8", "data", "bus", "wire")};
  top::ModuleSource leaf = testutil::makeModule(1, "leaf", lr, errors);
  top::ModuleSource src = testutil::makeModule(2, "src", sr, errors);
  return makeBuild("top_v", {leaf, src}, errors);
}

// 연접 기준 픽스처: 입력 연접(네트 2개+상수)과 출력 연접.
inline top::BuildResult concatFixture() {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> ar = {
      row(2, "input", "16", "aa", "{bb,cc,4'h0}", "concat"),
      row(3, "output", "8", "y", "y_out", "output")};
  top::ModuleSource clf = testutil::makeModule(1, "clf", ar, errors);
  clf.concatRows = {
      {2, "aa", "[15:12]", "bb", "[7:4]", "선언", "wire"},
      {3, "aa", "[11:8]", "bb", "[3:0]", "선언", "wire"},
      {4, "aa", "[7:4]", "cc", "[3:0]", "선언", "wire"},
      {5, "aa", "[3:0]", "4'h0", "", "상수", "const"}};
  QVector<top::InputRow> br = {
      row(2, "output", "8", "ob", "bb", "wire"),
      row(3, "output", "4", "oc", "cc", "wire")};
  top::ModuleSource clsrc = testutil::makeModule(2, "clsrc", br, errors);
  QVector<top::InputRow> cr = {
      row(2, "output", "16", "zz", "{p,q}", "concat")};
  top::ModuleSource clo = testutil::makeModule(3, "clo", cr, errors);
  clo.concatRows = {
      {2, "zz", "[15:8]", "p", "[7:0]", "선언", "wire"},
      {3, "zz", "[7:0]", "q", "[7:0]", "선언", "wire"}};
  QVector<top::InputRow> dr = {
      row(2, "input", "8", "ip", "p", "wire"),
      row(3, "input", "8", "iq", "q", "wire")};
  top::ModuleSource cld = testutil::makeModule(4, "cld", dr, errors);
  return makeBuild("top_v", {clf, clsrc, clo, cld}, errors);
}

}  // namespace vtest
