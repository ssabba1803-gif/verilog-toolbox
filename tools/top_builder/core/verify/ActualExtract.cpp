#include "verify/ActualExtract.h"
#include <QDir>
#include <QFile>
#include <QSet>
#include <QTemporaryDir>
#include "io/XlsxPathInternal.h"
#include "verify/VerifyStub.h"
namespace top::verify {
namespace extractdetail {
QString injectParams(const QString& code, const QString& topName,
                     const QStringList& params) {
  if (params.isEmpty()) { return code; }
  QStringList decl;
  for (const QString& p : params) {
    decl << QString("parameter %1 = 8").arg(p);
  }
  const QString marker = "module " + topName + " (";
  const int at = code.indexOf(marker);
  if (at < 0) { return code; }
  QString out = code;
  out.replace(at, marker.size(),
              "module " + topName + " #(" + decl.join(", ") + ") (");
  return out;
}
bool writeText(const QString& path, const QString& text) {
  QFile file(path);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
    return false;
  }
  return file.write(text.toUtf8()) >= 0;
}
bool addStubFile(const QDir& d, int& stubNo, const QString& text,
                 QStringList& files) {
  const QString path = d.filePath(QString("stub_%1.v").arg(stubNo++));
  if (!writeText(path, text)) { return false; }
  files << path;
  return true;
}
}  // namespace extractdetail
RawTop extractActual(const QString& topName, const QString& topCode,
                     const QVector<ModuleSource>& modules,
                     const QStringList& params,
                     const QHash<QString, QString>& stubOverrides) {
  RawTop fail;
  if (topCode.trimmed().isEmpty()) {
    fail.fatalError = "검증할 top.v 코드가 비어 있습니다.";
    return fail;
  }
  if (modules.isEmpty()) {
    fail.fatalError = "검증할 su<숫자>_<모듈명>.xlsx 모듈이 없습니다.";
    return fail;
  }
  // 한글 %TEMP%에서는 slang이 경로를 못 열 수 있으니 ASCII 임시 폴더를 쓴다.
  QTemporaryDir dir(pathdetail::tempDirTemplate("top_l1"));
  if (!dir.isValid()) {
    fail.fatalError = "임시 폴더를 만들지 못했습니다.";
    return fail;
  }
  const QDir d(dir.path());
  const QString topPath = d.filePath("top_verify.v");
  const QString topText =
      extractdetail::injectParams(topCode, topName, params);
  if (!extractdetail::writeText(topPath, topText)) {
    fail.fatalError = "임시 top.v 파일을 쓰지 못했습니다.";
    return fail;
  }
  QStringList files{topPath};
  const QMap<QString, QString> generated = buildVerifyStubs(modules, params);
  QSet<QString> written;
  int stubNo = 0;
  const QString stubErr = "임시 스텁 파일을 쓰지 못했습니다.";
  for (auto it = generated.constBegin(); it != generated.constEnd(); ++it) {
    const QString text = stubOverrides.value(it.key(), it.value());
    if (!extractdetail::addStubFile(d, stubNo, text, files)) {
      fail.fatalError = stubErr;
      return fail;
    }
    written.insert(it.key());
  }
  for (auto it = stubOverrides.constBegin();
       it != stubOverrides.constEnd(); ++it) {
    if (written.contains(it.key())) { continue; }
    if (!extractdetail::addStubFile(d, stubNo, it.value(), files)) {
      fail.fatalError = stubErr;
      return fail;
    }
  }
  return runSlangFiles(files, topName);
}
}  // namespace top::verify
