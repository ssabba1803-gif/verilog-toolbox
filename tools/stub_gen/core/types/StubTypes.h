#pragma once
#include <QString>
#include <QStringList>
#include <QVector>

namespace stub {

enum class Dir { Input, Output, Inout };
enum class Mode { Zero, One, Ff1Clk, Direct };

struct Port {
  QString name;
  Dir dir = Dir::Input;
  bool isReg = false;
  bool isSigned = false;
  QString range;      // "[7:0]"·"[3:0][7:0]" 또는 빈 문자열
  int widthBits = 1;  // 0이면 파라미터 폭(미확정)
  QString widthExpr;  // 복제에 쓸 폭: "8", "WIDTH" 등
};

struct OutputSetting {
  QString port;
  Mode mode = Mode::Zero;
  QString sourceInput;  // Ff1Clk / Direct 입력 포트
  bool autoDetected = true;
};

struct StubDesign {
  bool ok = false;
  QString error;
  QString moduleName;
  bool ansi = true;         // ANSI 포트 목록이면 헤더에 선언 포함
  QString headerText;      // "module ... (" ... ");" 원문 그대로
  QStringList preamble;    // module 앞 `define/`timescale/`include 줄
  QStringList extraDecls;  // 본문의 parameter/localparam 선언 유지
  QVector<Port> ports;
  QStringList clockCandidates;
  QStringList resetCandidates;
  QString autoClock;
  QString autoReset;
  bool autoResetActiveLow = true;
  bool apbDetected = false;
  QVector<OutputSetting> outputs;  // output 포트별 기본 설정
};

QString modeKey(Mode m);
Mode modeFromKey(const QString& key, bool* ok = nullptr);
QString modeLabel(Mode m);

}  // namespace stub
