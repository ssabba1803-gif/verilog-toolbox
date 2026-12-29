#include "verify/L2Verify.h"
#include <QFile>
#include "verify/L2Internal.h"
#include "verify/Verify.h"
namespace top::verify::l2detail {

bool writeTextFile(const QString& path, const QString& text) {
  QFile f(path);
  if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) { return false; }
  const QByteArray data = text.toUtf8();
  const bool ok = f.write(data) == data.size();
  f.close();
  return ok;
}

}  // namespace top::verify::l2detail

namespace top::verify {

QString l2TbFileName(const QString& topName) {
  return l2detail::tbModuleName(topName) + ".v";
}

L2Result generateL2Tb(const QString& topName, const BuildResult& excel,
                      const QString& topCode) {
  L2Result res;
  QString name = topName.trimmed();
  if (name.isEmpty()) { name = detectTopModuleName(topCode); }
  if (name.isEmpty()) {
    res.errorText = "top 모듈 이름을 찾을 수 없습니다.";
    return res;
  }
  if (topCode.trimmed().isEmpty()) {
    res.errorText = "top.v 코드가 비어 있습니다.";
    return res;
  }
  const l2detail::Model m = l2detail::collectModel(name, excel);
  const QMap<QString, QString> stubs = buildL2Stubs(excel.modules,
                                                    excel.params);
  res.topModule = name;
  res.tbFileName = l2detail::tbModuleName(name) + ".v";
  res.tbText = l2detail::renderTb(m, stubs);
  res.emitted = true;
  res.widthUnresolved = m.unresolved;
  res.unresolvedNotes = m.unresolvedNotes;
  res.skippedBits = m.skippedBits;
  res.driverGroups = static_cast<int>(m.groupOrder.size());
  res.statusText = m.unresolved
      ? QStringLiteral("SKIP (unresolved width)")
      : QString("EMITTED %1 groups").arg(res.driverGroups);
  return res;
}

}  // namespace top::verify

namespace top::verify::l2detail {

QString renderTb(const Model& m, const QMap<QString, QString>& stubs) {
  QStringList out;
  out << "// Top Builder L2 black-box stub connection check testbench";
  out << QString("// Top: %1 · TB: %2").arg(m.topName, m.tbModule);
  out << "`timescale 1ns/1ps";
  for (auto it = stubs.constBegin(); it != stubs.constEnd(); ++it) {
    out << "" << it.value().trimmed();
  }
  out << "" << QString("module %1;").arg(m.tbModule);
  out << tbDeclText(m);
  out << tbTaskText(m);
  out << "  initial begin";
  out << tbStepText(m);
  out << "  end";
  out << "endmodule";
  return out.join("\n") + "\n";
}

}  // namespace top::verify::l2detail
