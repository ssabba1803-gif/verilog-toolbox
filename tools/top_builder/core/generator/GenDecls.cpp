#include "generator/GenDecls.h"
#include <QStringList>
#include "generator/GenAlign.h"
#include "generator/GenFormat.h"

namespace top {
namespace gen {
namespace {

struct PortItem {
  QString dir;
  QString range;
  QString name;
  QString comment;
  bool comma = false;
  bool cond = false;
  QString macro;
  int condState = 0;
};


QString dirField(const QString& topType) {
  return topType == QLatin1String("input") ? QStringLiteral("input ")
                                           : QStringLiteral("output");
}

void collectPortItems(const QVector<NetInfo>& nets,
                      const QHash<QString, QString>& comments,
                      QVector<PortItem>& normal, QVector<PortItem>& cond) {
  for (const NetInfo& net : nets) {
    if (net.topType != QLatin1String("input") &&
        net.topType != QLatin1String("output")) {
      continue;
    }
    PortItem it;
    it.dir = dirField(net.topType);
    it.range = gen::widthRange(net.bitDepth);
    it.name = net.name;
    it.comment = comments.value(net.name);
    it.cond = net.condState != 0;
    it.macro = net.condMacro;
    it.condState = net.condState;
    if (it.cond) { cond.append(it); continue; }
    normal.append(it);
  }
}

static QString emitPorts(const QVector<PortItem>& normal,
                  const QVector<PortItem>& cond,
                  bool* hasAny, QString& error) {
  *hasAny = !normal.isEmpty();
  if (normal.isEmpty()) {
    error = "Top 모듈에 선언할 조건 없는 input/output 포트가 없습니다.";
    return QString();
  }
  int rangeW = 0;
  int nameW = 0;
  for (const PortItem& p : normal + cond) {
    rangeW = qMax(rangeW, static_cast<int>(p.range.size()));
    nameW = qMax(nameW, static_cast<int>(p.name.size()));
  }
  auto fields = [&](const PortItem& p, const QString& prefix,
                    bool comma) {
    QString code = prefix + p.dir + " ";
    if (rangeW > 0) { code += gen::padRight(p.range, rangeW) + " "; }
    code += gen::padRight(p.name, nameW);
    if (comma) { code += ","; }
    return code;
  };
  QVector<gen::OutLine> lines;
  for (int i = 0; i < normal.size(); ++i) {
    gen::OutLine ln;
    ln.code = fields(normal.at(i), "  ", i + 1 < normal.size());
    ln.comment = normal.at(i).comment;
    lines.append(ln);
  }
  for (const PortItem& p : cond) {
    if (p.condState == 1) {
      lines.append(gen::OutLine{"`ifndef " + p.macro, "", true});
    } else {
      lines.append(gen::OutLine{"`ifdef " + p.macro, "", true});
    }
    gen::OutLine ln;
    ln.code = fields(p, "  , ", false);
    ln.comment = p.comment;
    lines.append(ln);
    lines.append(gen::OutLine{"`endif", "", true});
  }
  return gen::formatLines(lines).join("\n");
}

}  // namespace

bool emitPortsText(const QVector<NetInfo>& nets,
                   const QHash<QString, QString>& comments,
                   QString& portText, QString& error) {
  QVector<PortItem> normal;
  QVector<PortItem> cond;
  collectPortItems(nets, comments, normal, cond);
  bool hasAny = false;
  portText = emitPorts(normal, cond, &hasAny, error);
  return hasAny;
}

}  // namespace gen
}  // namespace top
