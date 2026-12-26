#pragma once
#include <QString>
#include <QVector>
#include "types/RtlDesign.h"

namespace apb {
namespace sim {

// TB 생성 시 기대값을 계산하는 레지스터 저장 모델(byte 512개).
struct SimModel {
  QVector<int> bytes;

  explicit SimModel(const RtlDesign& design);
  void applyWrite(const RtlDesign& design, int word, quint32 data, int strb);
  quint32 expectedWord(const RtlDesign& design, int word) const;
};

int simWriteMask(const RtlByte& byte);
int simInputMask(const RtlByte& byte);
int simMappedMask(const RtlByte& byte);

QString tbPreamble(const RtlDesign& design, const QString& moduleName);
QString tbTasks();
QString tbFooter();
QString buildCheckSteps(const RtlDesign& design);

QString tbAddr9(int word);
QString tbData32(quint32 value);
QString tbStrb4(int strb);
QString hex2(int value);
void emitSimWrite(SimModel& model, const RtlDesign& design, int word,
                  quint32 data, int strb, QString& out);
bool wordUsed(const RtlDesign& design, int word);
bool wordHasProtectedBits(const RtlDesign& design, int word);

}  // namespace sim
}  // namespace apb
