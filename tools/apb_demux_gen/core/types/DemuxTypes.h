#pragma once
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QtGlobal>
#include "ErrorHint.h"

// APB Demux Gen: Excel 행/검증/생성 결과의 공용 자료 구조.
namespace apb_demux {

// Excel에서 그대로 읽은 한 행(검증 전).
struct RawRow {
  int excelRow = 0;
  QString subTop, algorithm, baseText, endText, description;
};

// 점검 목록 한 줄(오류). row=0이면 파일 수준 오류.
struct Issue {
  int row = 0;
  QString file, column, message, note;
  QString cause, action;
  bool error = true;
  toolbox::ErrorTarget target = toolbox::ErrorTarget::ExcelFile;
  QString toText() const;
};

// 검증·해석을 마친 한 행.
struct Row {
  int excelRow = 0;
  QString subTop, algorithm, baseText, endText, description;
  bool baseOk = false, endOk = false;
  quint16 base = 0, end = 0;
  QString defineBase, defineEnd;
  QStringList notes;
  int errorCount = 0;
  bool hasError() const { return errorCount > 0; }
  QString baseHex() const;
  QString endHex() const;
  QString rangeText() const;
  QString defineText() const;
  QString pselPort() const;
  bool inRange(quint16 addr) const;
};

// SubTop 하나 = apb_demux_<SubTop>.v 모듈 하나.
struct ModuleUnit {
  QString subTop;
  QString moduleName;
  QString fileName;
  QString verilog;
  QVector<int> rowIndexes;
};

struct DemuxResult {
  bool ok = false;
  bool fromExcel = false;
  QString sourcePath;
  QVector<Row> rows;
  QVector<Issue> issues;
  QStringList subTops;
  QMap<QString, QVector<int>> groups;
  QString globalDefine;
  QVector<ModuleUnit> modules;
  int errorCount() const;
  int slaveCount(const QString& subTop) const;
  QString errorText() const;
  int moduleIndex(const QString& subTop) const;
};

// Algorithm 원문 -> Define 접두어(대문자). 예: spi -> APB_SPI.
QString definePrefix(const QString& algorithm);

}  // namespace apb_demux
