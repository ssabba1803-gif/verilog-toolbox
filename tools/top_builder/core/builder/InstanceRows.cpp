#include "builder/InstanceInternal.h"
#include "parser/NetSlice.h"
#include "parser/VerilogKeywords.h"
#include "validator/ClockResetNames.h"

namespace top {
namespace instdetail {
namespace {

// net 행 하나의 Top Net Name을 이 인스턴스용으로 바꾼다.
// 1) {i}가 있으면 슬롯 번호로 치환  2) 자동 번호가 켜져 있고 공유 대상이
// 아니면 _<슬롯>을 붙인다. 공유 대상은 공통 clk·rst 이름의 포트다.
bool rewriteNetRow(InputRow& row, int slot, int count,
                   const InstanceOptions& opt, const QString& instName,
                   const QString& fileName, QVector<SourceError>& errors) {
  if (!row.isNet) { return true; }
  QString base = row.netBase.isEmpty() ? row.topNet : row.netBase;
  const bool shared = opt.shareClockReset && isClockResetName(row.signal);
  if (row.hasIndexPlaceholder) {
    base = expandIndexPlaceholder(base, slot);
  } else if (opt.autoNumber && count > 1 && !shared) {
    base += QString("_%1").arg(slot);
  }
  if (isVerilogIdentifier(base)) {
    row.netBase = base;
    row.topNet = base + sliceSuffixText(row.sliced, row.sliceHi, row.sliceLo);
    return true;
  }
  SourceError e;
  e.file = fileName;
  e.row = row.excelRow;
  e.column = "D";
  e.cause = QString("Top Net Name '%1'을(를) 인스턴스 %2용 이름 '%3'으로 "
                    "바꾸니 올바른 Verilog 식별자가 아닙니다.")
                .arg(row.topNet, instName, base);
  e.action = "인스턴스 이름을 바꾸거나 Top Net Name을 영문/숫자/_/$로 "
             "적으세요.";
  errors.append(e);
  return false;
}

}  // namespace

void buildSlot(const ModuleSource& def, int slot, int count,
               const InstanceOptions& opt, int id, const QString& name,
               ModuleSource& out, QVector<SourceError>& errors) {
  out = def;
  out.instanceName = name;
  out.instanceId = id;
  out.instanceIndex = slot;
  out.instanceCount = count;
  out.bypass = opt.bypass;
  for (InputRow& row : out.rows) {
    rewriteNetRow(row, slot, count, opt, name, def.fileName, errors);
  }
}

}  // namespace instdetail
}  // namespace top
