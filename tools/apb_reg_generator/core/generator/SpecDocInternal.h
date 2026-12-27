#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/RtlDesign.h"

namespace apb {
namespace specdoc {

struct SpecRow {
  int word = 0;
  int addr = 0;
  int lane = 0;
  QString bits;
  QString signal;
  QString direction;
  QString readOnly;
  QString access;
  QString init;
  bool reserved = false;
};

QVector<SpecRow> collectRows(const RtlDesign& design);
QStringList ruleLines();
QString htmlEscape(const QString& text);
QString mdCell(const QString& text);
QString initHex(int byteInit);
QString wordHex(int word);
QString rangeText(int msb, int lsb);

}  // namespace specdoc
}  // namespace apb
