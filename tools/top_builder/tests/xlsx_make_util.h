#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#ifdef TOP_HAS_OPENXLSX_TEST
#include <OpenXLSX.hpp>

namespace topx {

const QStringList kHeader5 = {"Direction", "Bit Depth", "Signal Name",
                              "Top Net Name", "Top Type"};
const QStringList kHeader7 = {"Direction", "Bit Depth", "Signal Name",
                              "Top Net Name", "Top Type", "Connected To",
                              "점검"};
const QStringList kConcatHeader = {"Port", "Port Bits", "Top Net", "Net Bits",
                                   "비트 출처", "Type"};

inline void writeRows(OpenXLSX::XLWorksheet ws,
                      const QVector<QStringList>& rows) {
  for (int r = 0; r < rows.size(); ++r) {
    for (int c = 0; c < rows.at(r).size(); ++c) {
      const QString text = rows.at(r).at(c);
      if (text.isEmpty()) { continue; }
      auto cell = ws.cell(OpenXLSX::XLCellReference(r + 1, c + 1));
      cell.value() = text.toUtf8().toStdString();
    }
  }
}

inline bool makeBook(const QString& path, const QStringList& portsHeader,
                     const QVector<QStringList>& portsRows,
                     const QStringList* concatHeader,
                     const QVector<QStringList>& concatRows) {
  try {
    OpenXLSX::XLDocument doc;
    doc.create(path.toUtf8().toStdString());
    auto wb = doc.workbook();
    wb.addWorksheet("Ports");
    QVector<QStringList> all;
    all << portsHeader;
    for (const QStringList& r : portsRows) { all << r; }
    writeRows(wb.worksheet("Ports"), all);
    if (concatHeader != nullptr) {
      wb.addWorksheet("연접 분해");
      QVector<QStringList> crows;
      crows << *concatHeader;
      for (const QStringList& r : concatRows) { crows << r; }
      writeRows(wb.worksheet("연접 분해"), crows);
    }
    doc.save();
    doc.close();
    return true;
  } catch (...) {
    return false;
  }
}

}  // namespace topx
#endif
