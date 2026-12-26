#include "parser/FolderScan.h"
#include <QDir>
#include <QFileInfo>
#include <QMap>
#include <algorithm>
#include "parser/FileNameRule.h"

namespace top {
namespace {
bool isXlsxName(const QString& name) {
  return QFileInfo(name).suffix().compare(QLatin1String("xlsx"),
                                          Qt::CaseInsensitive) == 0;
}

bool byName(const FoundFile& a, const FoundFile& b) {
  return a.fileName < b.fileName;
}

void flagDuplicateIndex(const FoundFile& f, QMap<int, QString>& firstByIndex,
                        QVector<SourceError>& errors) {
  if (!firstByIndex.contains(f.index)) {
    firstByIndex.insert(f.index, f.fileName);
    return;
  }
  SourceError e;
  e.file = f.fileName;
  e.cause = QString("su%1 번호가 %2 파일과 중복됩니다.")
                .arg(f.index)
                .arg(firstByIndex.value(f.index));
  e.action = "같은 숫자는 한 번만 쓰세요. 번호를 바꾸면 조립 순서도 바뀝니다.";
  errors.append(e);
}
}  // namespace

ScanResult scanFolder(const QString& folderPath) {
  ScanResult out;
  QDir dir(folderPath);
  QVector<FoundFile> recognized;
  QVector<FoundFile> others;
  QMap<int, QString> firstByIndex;
  const QFileInfoList all = dir.entryInfoList(QDir::Files);
  for (const QFileInfo& info : all) {
    const QString name = info.fileName();
    if (name.startsWith(QStringLiteral("~$"))) { continue; }  // Excel 잠금
    if (!isXlsxName(name)) { continue; }
    FoundFile f;
    f.fileName = name;
    f.filePath = info.absoluteFilePath();
    int index = 0;
    QString module;
    if (!parseModuleFileName(name, index, module)) {
      others.append(f);
      continue;
    }
    f.recognized = true;
    f.index = index;
    f.moduleName = module;
    f.instanceName = instanceNameFor(index, module);
    flagDuplicateIndex(f, firstByIndex, out.errors);
    recognized.append(f);
  }
  std::sort(recognized.begin(), recognized.end(),
            [](const FoundFile& a, const FoundFile& b) {
              if (a.index != b.index) { return a.index < b.index; }
              return a.fileName < b.fileName;
            });
  std::sort(others.begin(), others.end(), byName);
  out.files = recognized + others;
  return out;
}

}  // namespace top
