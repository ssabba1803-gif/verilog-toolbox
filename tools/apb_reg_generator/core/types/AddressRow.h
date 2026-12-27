#pragma once
#include <QString>
#include <QVector>
#include "types/Access.h"
#include "types/FieldDef.h"

namespace apb {

// One row of the Address Map sheet (rows 2..513 for I2C addresses 0..511).
struct AddressRow {
  int excelRow = 0;          // 1-based sheet row (2..513)
  int address = -1;          // I2C address (0..511); row-2 fallback if invalid
  QString addressText;       // column A raw text
  QString bitSignal;         // column B raw text
  QString initialText;       // column C raw text
  QString readOnlyText;      // column E raw text (trimmed)
  QString accessText;        // column F raw text (optional, blank = legacy)
  QString resetText;         // column G raw text (optional, blank = DEC)
  int initial = 0;           // effective reset value 0..255 (Reset or DEC)
  int initialDec = 0;        // Initial Value (DEC) value
  bool used = false;         // column B is not empty
  bool addressValid = false;
  bool initialValid = false;
  bool readOnlyValid = false;
  bool accessValid = true;
  bool resetValid = true;
  bool hasAccess = false;    // column F had a valid explicit value
  Access access = Access::RW;  // resolved access (legacy -> O? RO : RW)
  QVector<FieldDef> fields;  // parsed from column B
};

}  // namespace apb
