#pragma once
#include <gtest/gtest.h>
#include <QDir>
#include <QString>
#include <QTemporaryDir>
#include "builder/TopBuilder.h"
#include "test_util.h"
#include "xlsx_make_util.h"

#ifdef TOP_HAS_OPENXLSX_TEST
namespace cbx {
inline QString makeFolder(const QTemporaryDir& tmp, const QString& name) {
  const QString dir = tmp.path() + "/" + name;
  QDir().mkpath(dir);
  return dir;
}

inline bool hasErrorNeedle(const top::BuildResult& res,
                           const QString& needle, const QString& badge) {
  for (const top::SourceError& e : res.errors) {
    if (e.cause.contains(needle) && e.toText().contains(badge)) {
      return true;
    }
  }
  return false;
}

inline void expectNoErrors(const top::BuildResult& res) {
  for (const top::SourceError& e : res.errors) {
    ADD_FAILURE() << e.toText().toStdString();
  }
}
}  // namespace cbx
#endif
