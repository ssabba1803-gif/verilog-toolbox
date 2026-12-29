#include "generator/GenDecls.h"
#include <QStringList>
#include "generator/GenAlign.h"
#include "generator/GenFormat.h"

namespace top {
namespace gen {
namespace {

struct WireItem {
  QString range;
  QString name;
  QString comment;
  bool cond = false;
  QString macro;
  int condState = 0;
};

QString emitWires(const QVector<NetInfo>& nets, const ConcatOutput& cat,
                  const QHash<QString, QString>& comments, bool* hasAny) {

  QVector<WireItem> normal;
  QVector<WireItem> cond;
  for (const NetInfo& net : nets) {
    if (!isWireNetType(net.topType)) { continue; }
    WireItem it;
    it.range = gen::widthRange(net.bitDepth);
    it.name = net.name;
    it.comment = comments.value(net.name);
    it.cond = net.condState != 0;
    it.macro = net.condMacro;
    it.condState = net.condState;
    if (it.cond) { cond.append(it); continue; }
    normal.append(it);
  }
  for (const gen::CatWireDecl& w : cat.wireItems) {
    WireItem it;
    it.range = gen::widthRange(w.bitDepth);
    it.name = w.name;
    it.comment = QStringLiteral("concat");
    normal.append(it);
  }
  *hasAny = !normal.isEmpty() || !cond.isEmpty();
  int rangeW = 0;
  int nameW = 0;
  for (const WireItem& w : normal + cond) {
    rangeW = qMax(rangeW, static_cast<int>(w.range.size()));
    nameW = qMax(nameW, static_cast<int>(w.name.size()));
  }
  QVector<gen::OutLine> lines;
  auto declCode = [&](const WireItem& w) {
    QString code = "  wire ";
    if (rangeW > 0) { code += gen::padRight(w.range, rangeW) + " "; }
    return code + gen::padRight(w.name, nameW) + ";";
  };
  for (const WireItem& w : normal) {
    lines.append(gen::OutLine{declCode(w), w.comment, false});
  }
  for (const WireItem& w : cond) {
    const QString dir = w.condState == 1 ? "`ifndef " : "`ifdef ";
    lines.append(gen::OutLine{dir + w.macro, "", true});
    lines.append(gen::OutLine{declCode(w), w.comment, false});
    lines.append(gen::OutLine{"`endif", "", true});
  }
  return gen::formatLines(lines).join("\n");
}
}  // namespace

bool emitWiresText(const QVector<NetInfo>& nets, const ConcatOutput& cat,
                   const QHash<QString, QString>& comments,
                   QString& wireText) {
  bool hasAny = false;
  wireText = emitWires(nets, cat, comments, &hasAny);
  return hasAny;
}

}  // namespace gen
}  // namespace top
