#include <gtest/gtest.h>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include "api/DemuxBuilder.h"
#include "dmx_test_util.h"
#include "exporter/OutputWriter.h"

namespace {

QVector<apb_demux::RawRow> twoSlaveRows() {
  return {apb_demux_test::mkRow(2, "A1A", "AAA", "0x0000", "0x03FF"),
          apb_demux_test::mkRow(3, "A1A", "BBB", "0x0400", "0x07FF")};
}

}  // namespace

TEST(DmxGen, WriteOutputsBacksUpExistingAndKeepsOnFailure) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  apb_demux::DemuxResult res;
  ASSERT_TRUE(apb_demux::buildFromRaw(twoSlaveRows(), res));
  QStringList files;
  QString error;
  ASSERT_TRUE(apb_demux::writeOutputs(res, dir.path(), files, error));
  const QString defPath = dir.filePath(QStringLiteral("global_define.vh"));
  QFile f(defPath);
  ASSERT_TRUE(f.open(QIODevice::WriteOnly));
  f.write("OLD");
  f.close();
  ASSERT_TRUE(apb_demux::writeOutputs(res, dir.path(), files, error))
      << error.toStdString();
  const QStringList baks =
      QDir(dir.path()).entryList({QStringLiteral(".apbdemux_bak_*")},
                                 QDir::Dirs | QDir::Hidden);
  ASSERT_EQ(baks.size(), 1);
  QFile bf(QDir(dir.path()).filePath(baks.at(0) +
                                     QStringLiteral("/global_define.vh")));
  ASSERT_TRUE(bf.open(QIODevice::ReadOnly));
  EXPECT_EQ(bf.readAll(), QByteArray("OLD"));
  bf.close();
  // 대소문자만 다른 파일 이름 중복은 저장 전에 차단한다.
  apb_demux::DemuxResult dup = res;
  dup.modules.append(dup.modules.at(0));
  dup.modules.last().fileName = dup.modules.at(0).fileName.toUpper();
  EXPECT_FALSE(apb_demux::writeOutputs(dup, dir.path(), files, error));
  EXPECT_TRUE(error.contains(QStringLiteral("중복")));
  EXPECT_TRUE(files.isEmpty());
}
