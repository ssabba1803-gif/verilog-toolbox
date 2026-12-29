#include "generator/GenAlign.h"

namespace top {
namespace gen {
namespace {

void appendUnique(QStringList& list, const QString& name) {
  if (name.isEmpty()) { return; }
  if (list.contains(name)) { return; }
  list << name;
}

QString baseOfNetText(const QString& netText) {
  const int at = netText.indexOf(QLatin1Char('['));
  return at < 0 ? netText : netText.left(at);
}

}  // namespace

QString padRight(const QString& s, int width) {
  if (s.size() >= width) { return s; }
  return s + QString(width - s.size(), QLatin1Char(' '));
}

QStringList formatLines(const QVector<OutLine>& lines) {
  int width = 0;
  for (const OutLine& line : lines) {
    if (line.raw) { continue; }
    width = qMax(width, static_cast<int>(line.code.size()));
  }
  QStringList out;
  for (const OutLine& line : lines) {
    if (line.raw) {
      out << line.code;
      continue;
    }
    if (line.comment.isEmpty()) {
      out << line.code;
      continue;
    }
    out << padRight(line.code, width) + "  // " + line.comment;
  }
  return out;
}

QString routeComment(const NetInfo& net) {
  QStringList src;
  QStringList dst;
  if (net.topType == QLatin1String("input")) { src << "TOP"; }
  for (const NetUse& use : net.uses) {
    if (use.subDirection == QLatin1String("output")) {
      appendUnique(src, use.instanceName);
      continue;
    }
    appendUnique(dst, use.instanceName);
  }
  if (net.topType == QLatin1String("output")) { dst << "TOP"; }
  if (src.isEmpty()) { src << "NC"; }
  if (dst.isEmpty()) { dst << "NC"; }
  return src.join(", ") + " -> " + dst.join(", ");
}

QHash<QString, QString> buildNetComments(const QVector<NetInfo>& nets) {
  QHash<QString, QString> out;
  for (const NetInfo& net : nets) {
    out.insert(net.name, routeComment(net));
  }
  return out;
}

QString commentForNet(const QString& netText,
                      const QHash<QString, QString>& comments) {
  if (netText == QLatin1String("/*NC*/")) { return QStringLiteral("NC"); }
  const QString base = baseOfNetText(netText);
  const auto it = comments.constFind(base);
  if (it != comments.constEnd()) { return it.value(); }
  if (base.size() < 2) { return QStringLiteral("const ") + netText; }
  const QChar last = base.at(base.size() - 1);
  if (last < QLatin1Char('1') || last > QLatin1Char('4')) {
    return QStringLiteral("const ") + netText;
  }
  const auto rootIt = comments.constFind(base.left(base.size() - 1));
  if (rootIt != comments.constEnd()) { return rootIt.value(); }
  return QStringLiteral("const ") + netText;
}

}  // namespace gen
}  // namespace top
