#pragma once
#include <QString>
#include <QVector>
#include <atomic>
#include "SimTools.h"
#include "sim/VerifyRunner.h"
#include "types/DemuxTypes.h"

namespace apb_demux {
namespace vcases {

VerifyCase makeSkipped(const QString& name, const QString& why);

// 정적 도구(iverilog/verilator) 1건을 실행해 rep에 추가한다.
void appendStaticTool(VerifyReport& rep, const QString& name,
                      const QString& tool, const QStringList& args,
                      const QString& outDir, const QString& label,
                      const std::atomic<bool>* cancel);

// 한 모듈의 동적 검증(컴파일+vvp). 작업 파일은 workDir에 만든다.
void appendDynamic(VerifyReport& rep, const ModuleUnit& unit,
                   const QVector<Row>& rows, const QString& outDir,
                   const QString& workDir, const toolbox::SimTools& tools,
                   const std::atomic<bool>* cancel);

}  // namespace vcases
}  // namespace apb_demux
