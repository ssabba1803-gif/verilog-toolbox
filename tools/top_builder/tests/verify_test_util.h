#pragma once
#include <gtest/gtest.h>
#include <QRegularExpression>
#include <QString>
#include <QVector>
#include "generator/TopGenerator.h"
#include "test_util.h"
#include "types/BuildResult.h"
#include "validator/ConcatValidator.h"
#include "validator/ModuleSignalChecks.h"
#include "validator/NetValidator.h"
#include "verify/Verify.h"

namespace vtest {

inline top::BuildResult makeBuild(const QString& topName,
    QVector<top::ModuleSource> mods, QVector<top::SourceError>& errors) {
  top::BuildResult res;
  top::validateConcatRows(mods, errors);
  top::checkModuleSignals(mods, errors);
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  res.modules = mods;
  res.instanceCount = static_cast<int>(mods.size());
  res.nets = chk.nets;
  res.params = chk.params;
  res.errors = errors;
  QString code;
  QString err;
  if (!top::generateTop(topName, mods, chk.nets, chk.params, code, err)) {
    ADD_FAILURE() << err.toStdString();
    return res;
  }
  res.code = code;
  res.ok = errors.isEmpty();
  return res;
}

inline int count(const top::verify::VerifyResult& r, top::verify::Status s) {
  return r.statusRows[top::verify::statusIndex(s)];
}

inline bool hasPortStatus(const top::verify::VerifyResult& r,
                          top::verify::Status s, const QString& port) {
  for (const auto& row : r.rows) {
    if (row.status == s && row.port == port) { return true; }
  }
  return false;
}

inline std::string dumpRows(const top::verify::VerifyResult& r) {
  std::string out = "fatal=" + r.fatalError.toStdString() + "\n";
  for (const auto& row : r.rows) {
    out += top::verify::statusKey(row.status).toStdString() + " " +
        row.instance.toStdString() + "." + row.port.toStdString() +
        row.portBits.toStdString() + " exp=" + row.expected.toStdString() +
        " act=" + row.actual.toStdString() + " " +
        row.message.toStdString() + "\n";
  }
  return out;
}

inline int rowBits(const top::verify::VerifyResult& r,
                   top::verify::Status s, const QString& port) {
  for (const auto& row : r.rows) {
    if (row.status == s && row.port == port) { return row.bitCount; }
  }
  return 0;
}

// 생성 코드는 컬럼 정렬로 공백 수가 달라지므로 from의 공백을 \s*로 맞춘다.
inline QString replaceOnce(QString text, const QString& from,
                           const QString& to) {
  const QStringList parts = from.split(QLatin1Char(' '));
  QString pat;
  for (int i = 0; i < parts.size(); ++i) {
    if (i > 0) { pat += QStringLiteral("\\s*"); }
    pat += QRegularExpression::escape(parts.at(i));
  }
  const QRegularExpression re(pat);
  if (!re.match(text).hasMatch()) {
    ADD_FAILURE() << "missing text: " << from.toStdString();
    return text;
  }
  return text.replace(re, to);
}

inline top::verify::VerifyResult verifyMutated(
    const top::BuildResult& b, const QString& code,
    const QHash<QString, QString>& stubs = {}) {
  return top::verify::verifyTopCode("top_v", b.modules, b.nets, b.params,
                                    code, stubs);
}

}  // namespace vtest
