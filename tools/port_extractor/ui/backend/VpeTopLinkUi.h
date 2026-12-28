#pragma once
#include <QMap>
#include <QString>
#include <QVariantList>
#include "../../core/types/ExtractResult.h"

// Port Extractor의 Top Verilog 연동 UI 상태와 표시값 계산.
class VpeTopLinkUi {
 public:
  QString path;                   // 고른 Top 파일 경로(비면 미연동)
  QString status;                 // 상단 바 상태 문구
  bool warn = false;              // 상태 문구를 경고 색으로
  QMap<QString, QString> choice;  // 모듈명 -> 고른 인스턴스 경로

  void reset();
  void refresh(const vpe::ExtractResult& res, int moduleIndex);
  QVariantList instanceList(const vpe::ExtractResult& res,
                            int moduleIndex) const;
  int instanceIndex(const vpe::ExtractResult& res, int moduleIndex) const;
  QString moduleName(const vpe::ExtractResult& res,
                     int moduleIndex) const;
};
