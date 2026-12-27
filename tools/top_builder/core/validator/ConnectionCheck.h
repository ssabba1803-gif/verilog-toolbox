#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/BuildResult.h"

namespace top {

// 연결 점검 패널 한 줄: 미연결(빈 Top Net Name)이거나 행 오류가 있는 포트.
struct ConnectionIssue {
  QString file;
  int row = 0;
  QString moduleName;
  QString direction;
  QString bitDepth;
  QString signal;
  QString topNet;
  QString topType;
  bool unconnected = false;
  bool edited = false;
  QStringList badges;   // 3단 배지(예: [Excel 파일 수정])
  QStringList causes;
  QStringList actions;
};

struct ConnectionSummary {
  int unconnected = 0;
  int errors = 0;
  QVector<ConnectionIssue> issues;
};

// 조립 결과의 파일별 원본 행과 행 오류를 대조해 점검 목록을 만든다.
ConnectionSummary checkConnections(const BuildResult& res);

}  // namespace top
