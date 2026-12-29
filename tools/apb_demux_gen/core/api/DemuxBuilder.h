#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/DemuxTypes.h"

namespace apb_demux {

// 이미 읽은 원본 행으로 검증·코드 생성을 한 번에 한다(테스트/CLI 공용).
bool buildFromRaw(const QVector<RawRow>& raw, DemuxResult& out);

// Excel(.xlsx)을 읽어 검증·코드 생성까지 한 번에 한다.
bool buildFromExcel(const QString& path, DemuxResult& out);

// 샘플 SubTop 7종 예시가 든 Excel 템플릿을 저장한다.
bool writeTemplate(const QString& path, QString& error);

// 템플릿 샘플 행(헤더 제외) - 테스트·문서 확인용.
QVector<RawRow> templateSampleRows();

}  // namespace apb_demux
