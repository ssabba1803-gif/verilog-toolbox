#pragma once
#include <QString>
#include <QStringList>

namespace top {

// 같은 Excel 파일 하나로 만들 인스턴스 설정.
struct InstanceOptions {
  int count = 1;                 // 1..kMaxInstancesPerModule
  QStringList names;             // 사용자 지정 이름(빈 칸은 자동 이름)
  bool autoNumber = false;       // 비공통 네트에 _0/_1 자동 번호
  bool shareClockReset = true;   // clk·rst 이름 포트는 공유
  bool bypass = false;           // 켜면 모듈명을 <모듈명>_bypass로 대체
};

inline constexpr int kMaxInstancesPerModule = 16;

// 1개면 su<번호>_<모듈>, 2개 이상은 su<번호>_<모듈>_<칸> (엑셀 stem 그대로).
inline QString autoInstanceName(int index, const QString& moduleName,
                                int slot, int count) {
  const QString base = QString("su%1_%2").arg(index).arg(moduleName);
  if (count <= 1) { return base; }
  return QString("%1_%2").arg(base).arg(slot);
}

// 설정을 반영한 실제 인스턴스 이름 목록(빈 칸·범위 밖은 자동 이름).
QStringList effectiveInstanceNames(int index, const QString& moduleName,
                                   const InstanceOptions& opt);

}  // namespace top
