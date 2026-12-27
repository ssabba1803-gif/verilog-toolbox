#include "backend/TopAppController.h"
#include <QDir>
#include <QFileInfo>
#include <QUrl>
#include "ErrorHint.h"

namespace {

QString describeInstances(const top::InstanceOptions& opt,
                          const QStringList& names) {
  const int n = static_cast<int>(names.size());
  const QString head = n <= 1
      ? QString("×1 · 이름 %1 유지").arg(names.value(0))
      : QString("×%1").arg(n);
  QString num = "모든 포트 네트 이름 공유";
  if (opt.autoNumber) {
    num = n > 1 ? "비공통 네트 _0/_1 자동 번호"
                : "복제 시 비공통 네트 _0/_1 자동 번호";
  }
  const QString clk = opt.shareClockReset ? "공통 clk·rst 공유"
                                          : "clk·rst도 인스턴스별 번호";
  const QString base = QString("%1 · %2 · %3").arg(head, num, clk);
  return opt.bypass ? base + " · bypass(_bypass)" : base;
}

}  // namespace

QString TopAppController::suggestedSaveUrl() const {
  if (folderPath_.isEmpty()) { return QString(); }
  const QString name = topName_.isEmpty() ? QString("top.v")
                                          : topName_ + ".v";
  return QUrl::fromLocalFile(QDir(folderPath_).filePath(name)).toString();
}

QString TopAppController::suggestedExportUrl(const QString& suffix) const {
  if (folderPath_.isEmpty()) { return QString(); }
  const QString base = topName_.isEmpty() ? QString("top") : topName_;
  return QUrl::fromLocalFile(
      QDir(folderPath_).filePath(base + suffix)).toString();
}

QVariantList TopAppController::filesToVariant() const {
  QVariantList list;
  for (const top::FoundFile& f : last_.files) {
    QVariantMap m;
    m.insert("fileName", f.fileName);
    m.insert("recognized", f.recognized);
    if (!f.recognized) {
      m.insert("note", QString("인식되지 않는 파일명 형식"));
      list.append(m);
      continue;
    }
    const top::InstanceOptions opt = instOpts_.value(f.fileName);
    const QStringList names =
        top::effectiveInstanceNames(f.index, f.moduleName, opt);
    m.insert("moduleName", f.moduleName);
    m.insert("instanceNames", names);
    m.insert("instanceCount", static_cast<int>(names.size()));
    m.insert("namesText", names.join(", "));
    m.insert("autoNumber", opt.autoNumber);
    m.insert("shareClockReset", opt.shareClockReset);
    m.insert("bypass", opt.bypass);
    m.insert("note", QString("모듈 %1 · 인스턴스 %2개")
                         .arg(f.moduleName).arg(names.size()));
    m.insert("desc", describeInstances(opt, names));
    list.append(m);
  }
  return list;
}

QVariantList TopAppController::errorsToVariant() const {
  QVariantList list;
  for (const top::SourceError& e : last_.errors) {
    QVariantMap m;
    m.insert("where", e.whereText());
    m.insert("cause", e.cause);
    m.insert("action", e.action);
    m.insert("hint", toolbox::errorBadge(e.target));
    list.append(m);
  }
  return list;
}
