#pragma once
#include <QString>
#include "types/MemTypes.h"

namespace mem {

// 이미 읽은 Design 원문으로 검증·코드 생성·초기값 변환을 한 번에 한다.
bool buildFromDesign(const Design& design, MemResult& out);

// 메모리 래퍼 Excel(.xlsx)을 읽어 결과를 만든다.
bool buildFromExcel(const QString& path, MemResult& out);

// 5종(SRAM_1P/2P/ROM/SDRAM/DRAM) 예시가 든 템플릿 .xlsx를 저장한다.
bool writeTemplate(const QString& path, QString& error);

}  // namespace mem
