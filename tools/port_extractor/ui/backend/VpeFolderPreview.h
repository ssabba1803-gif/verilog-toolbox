#pragma once
#include <QHash>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>
#include <vector>
#include "../../core/types/ModuleInfo.h"

// 폴더 일괄 미리보기 상태: 클릭한 항목과 모듈/인스턴스별 SVG 캐시.
struct VpeFolderPreviewState {
  int selectedIndex = -1;
  QVariantMap preview;
  QHash<QString, QString> svgCache;  // key -> 임시 SVG 파일 URL
  QStringList order;                 // 캐시 삽입 순서(최대 64개)
  int serial = 0;
  void reset();
};

QVariantList folderPortRows(const std::vector<vpe::PortInfo>& ports);
QString folderBlockStats(int in, int out, int io, double ms, bool cached);
QString writeFolderBlockSvg(const QString& svg, int serial);
void cacheFolderSvg(VpeFolderPreviewState& pv, const QString& key,
                    const QString& url);
