#pragma once
#include <QMap>
#include <QString>
#include <QVariantList>
#include "../../core/types/ExtractResult.h"

// Port Extractor의 자동 감지 Top 연동 UI 상태와 표시값 계산.
class VpeTopLinkUi {
 public:
  QString path;                   // 자동 감지된 Top 파일 경로(비면 Top 없음)
  QMap<QString, QString> choice;  // 모듈명 -> 고른 인스턴스 경로

  void reset();
  QVariantList instanceList(const vpe::ExtractResult& res,
                            int moduleIndex) const;
  int instanceIndex(const vpe::ExtractResult& res, int moduleIndex) const;
  QString moduleName(const vpe::ExtractResult& res,
                     int moduleIndex) const;
};
