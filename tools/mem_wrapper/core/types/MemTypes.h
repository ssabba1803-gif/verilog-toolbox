#pragma once
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include "ErrorHint.h"

namespace mem {

// Excel Memory Config / Ports 시트에서 읽은 원문 값.
struct RawPort {
  QString direction, bitDepth, signal, role;
  int row = 0;
};

// 검증 전 원본. Excel을 거치지 않고 테스트에서도 같은 구조를 만든다.
struct Design {
  bool fromExcel = false;
  QString sourcePath;
  QMap<QString, QString> settings;  // 소문자 설정 이름 → 값
  QMap<QString, int> settingRows;   // 설정 이름 → Excel 행(오류 위치용)
  QVector<RawPort> rawPorts;
};

struct Config {
  QString moduleName, memoryType;   // SRAM_1P/SRAM_2P/ROM/SDRAM/DRAM
  qlonglong depth = 0;
  int width = 0, addrWidth = 0;
  QString initFileRaw, initPath, ipModule;
  QString mode;         // READ_FIRST / WRITE_FIRST / NO_CHANGE
};

struct MemPort {
  QString direction, signal, role;
  int width = 0, excelRow = 0;
  bool roleAuto = false;
};

struct SourceError {
  QString file, column, cause, action;
  int row = 0;
  toolbox::ErrorTarget target = toolbox::ErrorTarget::ExcelFile;
  QString toText() const;
};

struct MemResult {
  bool ok = false;
  Config cfg;
  Design design;
  QVector<MemPort> ports;
  QString moduleName, outputName;   // <module>.v
  QString tclName;                  // create_<module>_ip.tcl
  QString hexName, coeName;         // <module>.hex / <module>.coe
  QString verilog, tcl, hexText, coeText;
  bool hasInit = false;
  int initCount = 0;
  QVector<SourceError> errors;
  QString errorText() const;
};

inline SourceError excelErr(const QString& f, int row, const QString& col,
                            const QString& cause, const QString& action) {
  SourceError e;
  e.file = f; e.row = row; e.column = col;
  e.cause = cause; e.action = action;
  return e;
}

QString memoryTypesList();

}  // namespace mem
