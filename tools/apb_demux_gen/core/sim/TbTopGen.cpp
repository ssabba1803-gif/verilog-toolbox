#include "sim/TbTopGen.h"
#include <QStringList>
#include "sim/TbTopInternal.h"

namespace apb_demux {

QString topTestbenchFileName() {
  return QStringLiteral("tb_apb_demux_top.v");
}

QString buildTopTestbench(const DemuxResult& res) {
  QStringList out;
  out << QStringLiteral("module tb_apb_demux_top;");
  out << QString();
  tbdt::appendDecls(out, res);
  tbdt::appendTasks(out, res);
  tbdt::appendInit(out, res);
  out << QStringLiteral("endmodule");
  out << QString();
  return out.join(QLatin1Char('\n'));
}

}  // namespace apb_demux
