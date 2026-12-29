#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/DemuxTypes.h"
#ifdef ADG_TEST_HAS_OPENXLSX
#include <OpenXLSX.hpp>

namespace apb_demux_test {

using apb_demux::RawRow;

inline RawRow mkRow(int excelRow, const QString& sub, const QString& alg,
                    const QString& base, const QString& end) {
  RawRow r;
  r.excelRow = excelRow;
  r.subTop = sub;
  r.algorithm = alg;
  r.baseText = base;
  r.endText = end;
  return r;
}

inline QStringList header() {
  return {"SubTop", "Algorithm", "BASE", "END", "Description"};
}

inline bool makeXlsx(const QString& path, const QStringList& head,
                     const QVector<QStringList>& rows) {
  try {
    OpenXLSX::XLDocument doc;
    doc.create(path.toUtf8().toStdString());
    auto wb = doc.workbook();
    wb.addWorksheet("APB Demux");
    auto ws = wb.worksheet("APB Demux");
    QVector<QStringList> all;
    all << head;
    for (const QStringList& r : rows) { all << r; }
    for (int r = 0; r < all.size(); ++r) {
      for (int c = 0; c < all.at(r).size(); ++c) {
        auto ref = OpenXLSX::XLCellReference(r + 1, c + 1);
        ws.cell(ref).value() = all.at(r).at(c).toUtf8().toStdString();
      }
    }
    doc.save();
    doc.close();
    return true;
  } catch (...) {
    return false;
  }
}

}  // namespace apb_demux_test
#endif
