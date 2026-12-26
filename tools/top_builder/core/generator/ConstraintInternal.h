#pragma once
#include <QStringList>
#include <QVector>
#include "types/NetInfo.h"

namespace top {
namespace cdetail {

struct PortLists {
  QStringList clocks;
  QStringList resets;
  QStringList inputs;
  QStringList outputs;
};

PortLists splitPorts(const QVector<NetInfo>& nets);
void addClocks(const PortLists& p, QStringList& out);
void addResetAndIo(const PortLists& p, QStringList& out);

}  // namespace cdetail
}  // namespace top
