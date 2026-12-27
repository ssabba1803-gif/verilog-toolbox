#pragma once
#include <QString>
#include <QStringList>
#include "types/TbTypes.h"

namespace tb {
namespace gen {

struct Detected {
  const TbPort* clock = nullptr;
  const TbPort* reset = nullptr;
  bool resetActiveLow = true;
};

QString inputNames(const TbDesign& design);
Detected detectPorts(const TbDesign& design, const TbGenOptions& opt,
                     QString& error);
QString declLine(const TbPort& port, const QString& kind);
QString moduleLines(const TbDesign& design, const Detected& d);
QString instanceLines(const TbDesign& design);
QString initialLines(const TbDesign& design, const Detected& d);
QString taskLines(const TbDesign& design, const Detected& d);
QString stubPortLine(const TbPort& port);

}  // namespace gen
}  // namespace tb
