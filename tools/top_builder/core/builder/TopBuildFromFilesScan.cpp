#include "builder/TopBuildFromFilesInternal.h"
#include <QFileInfo>
#include "parser/FileNameRule.h"

namespace top::builderfiles {

bool makeFoundFile(const QString& raw, FoundFile& f,
                   QMap<int, QString>& seen,
                   QVector<SourceError>& errors) {
  const QFileInfo info(raw);
  f.fileName = info.fileName();
  f.filePath = info.absoluteFilePath();
  int index = 0;
  QString module;
  if (!parseModuleFileName(f.fileName, index, module)) {
    SourceError e;
    e.file = f.fileName;
    e.cause = "파일명이 su<숫자>_<모듈명>.xlsx 규칙과 다릅니다.";
    e.action = "파일명을 su1_src.xlsx 형식으로 바꾸세요.";
    errors.append(e);
    return false;
  }
  f.recognized = true;
  f.index = index;
  f.moduleName = module;
  f.instanceName = instanceNameFor(index, module);
  if (seen.contains(index)) {
    SourceError e;
    e.file = f.fileName;
    e.cause = QString("su%1 번호가 %2 파일과 중복됩니다.")
        .arg(index).arg(seen.value(index));
    e.action = "같은 숫자는 한 번만 쓰세요.";
    errors.append(e);
    return false;
  }
  seen.insert(index, f.fileName);
  return true;
}

}  // namespace top::builderfiles
