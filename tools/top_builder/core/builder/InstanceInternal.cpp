#include "builder/InstanceInternal.h"

namespace top {
namespace instdetail {

void settingsError(QVector<SourceError>& errors, const QString& file,
                   const QString& cause, const QString& action) {
  SourceError e;
  e.file = file;
  e.cause = cause;
  e.action = action;
  e.target = toolbox::ErrorTarget::Settings;
  errors.append(e);
}

int checkedCount(const QString& fileName, const InstanceOptions& opt,
                 QVector<SourceError>& errors) {
  if (opt.count >= 1 && opt.count <= kMaxInstancesPerModule) {
    return opt.count;
  }
  settingsError(errors, fileName,
      QString("인스턴스 수 %1이(가) 허용 범위(1~%2)를 벗어났습니다.")
          .arg(opt.count).arg(kMaxInstancesPerModule),
      QString("[복제] 버튼으로 인스턴스를 1~%1개 사이에서 정하세요.")
          .arg(kMaxInstancesPerModule));
  if (opt.count < 1) { return 1; }
  return kMaxInstancesPerModule;
}

}  // namespace instdetail
}  // namespace top
