#pragma once
#include <QString>
#include <QVector>
#include "generator/DePselDiagram.h"
#include "test_util.h"

namespace dsv2 {

// cam → isp → disp 파이프라인 + apb demux + PSEL 전용 dbg/uart.
inline QVector<top::ModuleSource> sampleTop(QVector<top::SourceError>& er) {
  QVector<top::InputRow> cam = {
      testutil::makeRow(2, "input", "1", "de_cfg_i", "de_cfg", "input"),
      testutil::makeRow(3, "output", "1", "de_o", "cam_de", "wire")};
  QVector<top::InputRow> isp = {
      testutil::makeRow(2, "input", "1", "de_i", "cam_de", "wire"),
      testutil::makeRow(3, "output", "1", "de_o", "isp_de", "wire")};
  QVector<top::InputRow> disp = {
      testutil::makeRow(2, "input", "1", "de_i", "isp_de", "wire"),
      testutil::makeRow(3, "output", "1", "de_o", "out_de", "output"),
      testutil::makeRow(4, "input", "1", "psel_i", "psel_isp", "wire")};
  QVector<top::InputRow> apb = {
      testutil::makeRow(2, "output", "1", "psel_isp_o", "psel_isp", "wire"),
      testutil::makeRow(3, "output", "1", "psel_uart_o", "psel_uart",
                        "wire")};
  QVector<top::InputRow> dbg = {
      testutil::makeRow(2, "input", "1", "psel_i", "psel_isp", "wire")};
  QVector<top::InputRow> uart = {
      testutil::makeRow(2, "input", "1", "psel_i", "psel_uart", "wire")};
  return {testutil::makeModule(1, "cam", cam, er),
          testutil::makeModule(2, "isp", isp, er),
          testutil::makeModule(3, "disp", disp, er),
          testutil::makeModule(4, "apb", apb, er),
          testutil::makeModule(5, "dbg", dbg, er),
          testutil::makeModule(6, "uart", uart, er)};
}

// 좌→우 파이프라인 N개 + apb demux가 각 블록에 PSEL 하나씩 공급.
inline QVector<top::ModuleSource> chainBlocks(int n) {
  QVector<top::SourceError> er;
  QVector<top::ModuleSource> mods;
  QVector<top::InputRow> apbRows;
  for (int i = 0; i < n; ++i) {
    apbRows.append(testutil::makeRow(2 + i, "output", "1",
                                     QString("psel_o_%1").arg(i),
                                     QString("psel_%1").arg(i), "wire"));
  }
  mods.append(testutil::makeModule(1, "demux", apbRows, er));
  for (int i = 0; i < n; ++i) {
    const QString sigIn = i == 0 ? QString("de_in")
                                 : QString("de_%1").arg(i - 1);
    const QString sigOut = i == n - 1 ? QString("de_out")
                                      : QString("de_%1").arg(i);
    QVector<top::InputRow> rows;
    rows.append(testutil::makeRow(2, "input", "1", "de_i", sigIn,
                                  i == 0 ? "input" : "wire"));
    rows.append(testutil::makeRow(3, "output", "1", "de_o", sigOut,
                                  i == n - 1 ? "output" : "wire"));
    rows.append(testutil::makeRow(4, "input", "1", "psel_i",
                                  QString("psel_%1").arg(i), "wire"));
    mods.append(testutil::makeModule(2 + i, QString("blk%1").arg(i),
                                     rows, er));
  }
  return mods;
}

}  // namespace dsv2
