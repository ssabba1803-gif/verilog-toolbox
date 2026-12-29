#pragma once
#include <QString>

namespace apb_demux {

// 샘플 SubTop 7종(A1A, A1B, A1C, A1D, A2A, A2B1, A2B2) 예시가 든
// APB Demux Excel 템플릿(.xlsx)을 저장한다.
bool writeTemplateXlsx(const QString& path, QString& error);

}  // namespace apb_demux
