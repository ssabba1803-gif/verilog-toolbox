#pragma once
#include <QByteArray>
#include <QJsonObject>
#include <QJsonValue>
#include <QString>

namespace toolbox {

// 작업 파일은 경로 몇 개면 충분하다. 초대형 파일·배열은 읽지 않고 거부한다.
inline constexpr qsizetype kMaxWorkspaceBytes = 64 * 1024;

inline bool checkWorkspaceVersion(const QJsonObject& root, QString& error) {
  const QJsonValue ver = root.value(QStringLiteral("version"));
  if (ver.isUndefined()) { return true; }
  const double v = ver.toDouble(0.0);
  const bool whole = ver.isDouble() && v > -9.0e15 && v < 9.0e15 &&
      v == static_cast<double>(static_cast<qint64>(v));
  if (!whole) {
    error = QStringLiteral("작업 파일 버전 값이 올바르지 않습니다(1만 지원).");
    return false;
  }
  if (v != 1.0) {
    error = QStringLiteral("지원하지 않는 작업 파일 버전입니다: %1").arg(v);
    return false;
  }
  return true;
}

// NUL·줄바꿈·제어문자와 양방향 제어문자(RLO 등)가 값에 있으면 거부한다.
inline bool hasUnsafeControlChars(const QString& text) {
  for (const QChar c : text) {
    const ushort u = c.unicode();
    const bool c0 = u < 0x20 || u == 0x7F;
    const bool bidi = (u >= 0x202A && u <= 0x202E) ||
                      (u >= 0x2066 && u <= 0x2069);
    if (c0 || bidi) { return true; }
  }
  return false;
}

inline bool workspaceFieldsSafe(const QString& topFolder,
                                const QString& topName,
                                const QString& apbExcelPath,
                                const QString& apbModuleName,
                                const QString& vpeInputPath, QString& error) {
  const QString* fields[] = {&topFolder, &topName, &apbExcelPath,
                             &apbModuleName, &vpeInputPath};
  for (const QString* f : fields) {
    if (!hasUnsafeControlChars(*f)) { continue; }
    error = QStringLiteral("작업 파일에 제어문자가 포함된 값이 있습니다.");
    return false;
  }
  return true;
}

}  // namespace toolbox
