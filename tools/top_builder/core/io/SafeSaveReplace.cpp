#include "io/SafeSaveInternal.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRandomGenerator>
#include <cstdio>
#include <string>
#ifdef _WIN32
#include <windows.h>
#include "io/XlsxPathInternal.h"
#endif

namespace top {
namespace savedetail {

bool tempDirFor(const QString& finalPath, QString& tempDir, QString& error) {
  const QString dir = QFileInfo(finalPath).absolutePath();
  if (!QFileInfo(dir).isDir()) {
    error = "저장할 폴더가 없습니다: " + dir;
    return false;
  }
#ifdef _WIN32
  if (pathdetail::cp949Encodable(dir)) { tempDir = dir; return true; }
  // 대상과 같은 볼륨(폴더)의 ASCII 짧은 경로를 우선 쓴다. 다른 볼륨의
  // 시스템 임시 폴더로 넘어가면 원자적 교체가 보장되지 않으므로 실패한다.
  const QString shortDir = pathdetail::shortAsciiPath(dir);
  if (!shortDir.isEmpty()) { tempDir = shortDir; return true; }
  error = QString("저장 폴더('%1')와 같은 볼륨에 ASCII 임시 경로를 만들 수 "
                  "없어 저장할 수 없습니다. 폴더 경로를 영문으로 바꾸세요.")
              .arg(dir);
  return false;
#else
  tempDir = dir;
  return true;
#endif
}

QString uniqueTempName() {
  const qint64 ms = QDateTime::currentMSecsSinceEpoch();
  const quint32 rnd = QRandomGenerator::global()->generate();
  return QString(".topbuilder_%1_%2_%3.tmp")
      .arg(QCoreApplication::applicationPid())
      .arg(ms)
      .arg(rnd, 8, 16, QLatin1Char('0'));
}

bool replaceFile(const QString& tempPath, const QString& finalPath,
                 QString& error) {
#ifdef _WIN32
  const std::wstring src = tempPath.toStdWString();
  const std::wstring dst = finalPath.toStdWString();
  // COPY_ALLOWED를 쓰지 않아 다른 볼륨으로의 복사·삭제식 이동을 막는다.
  const DWORD flags = MOVEFILE_REPLACE_EXISTING;
  if (MoveFileExW(src.c_str(), dst.c_str(), flags)) { return true; }
  error = QString("임시 파일을 최종 경로로 옮기지 못했습니다(Win 오류 %1). "
                  "원본 파일은 그대로 유지됩니다.")
              .arg(static_cast<qulonglong>(GetLastError()));
  return false;
#else
  const QByteArray tempBytes = QFile::encodeName(tempPath);
  const QByteArray finalBytes = QFile::encodeName(finalPath);
  if (std::rename(tempBytes.constData(), finalBytes.constData()) == 0) {
    return true;
  }
  error = "임시 파일을 최종 경로로 옮기지 못했습니다. 원본은 그대로 유지됩니다.";
  return false;
#endif
}

}  // namespace savedetail
}  // namespace top
