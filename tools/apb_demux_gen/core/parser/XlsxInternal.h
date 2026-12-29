#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/DemuxTypes.h"
#ifdef ADG_HAS_OPENXLSX
#include <OpenXLSX.hpp>

namespace apb_demux {
namespace xldetail {

struct Columns {
  int subTop = -1, algorithm = -1, base = -1, end = -1, desc = -1;
  bool complete() const;
};

Issue makeFileIssue(const QString& file, const QString& cause,
                    const QString& action, toolbox::ErrorTarget target);
Columns mapColumns(const QStringList& cells);
void appendRows(OpenXLSX::XLWorksheet& ws, const Columns& cols, int headerRow,
                QVector<RawRow>& out);
bool findAndRead(OpenXLSX::XLDocument& doc, const QString& file,
                 RawSheet& out);

}  // namespace xldetail
}  // namespace apb_demux
#endif
