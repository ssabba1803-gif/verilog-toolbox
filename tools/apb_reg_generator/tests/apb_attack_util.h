#pragma once
#include <gtest/gtest.h>
#include <QMap>
#include <QString>
#include <QStringList>
#include "generator/VerilogGenerator.h"
#include "test_util.h"

namespace attackutil {

inline QString generateOk(apb::MapDocument& doc) {
  const apb::ValidationResult result = testutil::validate(doc);
  EXPECT_TRUE(result.ok()) << result.errors.first().toText().toStdString();
  return apb::VerilogGenerator::generate(result.design, "apb_reg_map");
}

inline QString stripComments(const QString& code) {
  QStringList out;
  for (const QString& line : code.split(QLatin1Char('\n'))) {
    const int at = line.indexOf(QStringLiteral("//"));
    out << (at < 0 ? line : line.left(at));
  }
  return out.join(QLatin1Char('\n'));
}

inline void expectBalanced(const QString& code) {
  const QString body = stripComments(code);
  EXPECT_EQ(body.count(QLatin1Char('(')), body.count(QLatin1Char(')')));
  EXPECT_EQ(body.count(QLatin1Char('{')), body.count(QLatin1Char('}')));
  EXPECT_EQ(body.count(QLatin1Char('[')), body.count(QLatin1Char(']')));
}

inline void expectRegWireDeclaredOnce(const QString& code) {
  QMap<QString, int> seen;
  for (const QString& line : code.split(QLatin1Char('\n'))) {
    const QString t = line.trimmed();
    if (!t.startsWith(QStringLiteral("wire")) ||
        !t.contains(QStringLiteral("REG_"))) {
      continue;
    }
    const int at = t.indexOf(QStringLiteral("REG_"));
    const QString name = t.mid(at).section(QLatin1Char(';'), 0, 0)
                             .section(QLatin1Char(' '), 0, 0);
    seen[name] += 1;
  }
  for (auto it = seen.constBegin(); it != seen.constEnd(); ++it) {
    EXPECT_EQ(it.value(), 1) << it.key().toStdString();
  }
}

}  // namespace attackutil
