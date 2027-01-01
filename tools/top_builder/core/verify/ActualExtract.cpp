#include "verify/ActualExtract.h"
#include <QMap>
#include <QSet>
#include <QStringList>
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
  // 임시 파일을 만들지 않고 원문을 slang에 그대로 넘긴다(한글 %TEMP%·
  // ANSI 코드페이지 경로 문제를 피한다).
  QVector<SlangText> sources;
  sources.append(SlangText{QStringLiteral("top_verify.v"),
                           extractdetail::injectParams(topCode, topName,
                                                       params)});
  const QMap<QString, QString> generated = buildVerifyStubs(modules, params);
  QSet<QString> written;
  int stubNo = 0;
  const QString stubName = QStringLiteral("stub_%1.v");
  for (auto it = generated.constBegin(); it != generated.constEnd(); ++it) {
    const QString text = stubOverrides.value(it.key(), it.value());
    sources.append(SlangText{stubName.arg(stubNo++), text});
    written.insert(it.key());
  }
  for (auto it = stubOverrides.constBegin();
       it != stubOverrides.constEnd(); ++it) {
    if (written.contains(it.key())) { continue; }
    sources.append(SlangText{stubName.arg(stubNo++), it.value()});
  }
  return runSlangTexts(sources, topName);
}
}  // namespace top::verify
