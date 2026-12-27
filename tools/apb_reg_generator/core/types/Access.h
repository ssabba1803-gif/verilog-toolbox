#pragma once
#include <QString>

namespace apb {

// Address Map 'Access' 열 값. 빈칸이면 기존 Read Only(O/X) 규칙을 따른다.
enum class Access { RW = 0, RO = 1, W1C = 2, RC = 3 };

inline const char* accessName(Access a) {
  switch (a) {
    case Access::RW: return "RW";
    case Access::RO: return "RO";
    case Access::W1C: return "W1C";
    case Access::RC: return "RC";
  }
  return "RW";
}

// 쉬운 한 줄 뜻(UI 툴팁·사양서·안내 문구용).
inline QString accessHelp(Access a) {
  switch (a) {
    case Access::RW: return QStringLiteral("읽고 쓰기");
    case Access::RO: return QStringLiteral("읽기 전용");
    case Access::W1C:
      return QStringLiteral("1 쓰면 0으로 초기화");
    case Access::RC:
      return QStringLiteral("읽으면 0으로 초기화");
  }
  return QString();
}

inline QString accessLabel(Access a) {
  return QString::fromLatin1(accessName(a)) + QStringLiteral(" (") +
         accessHelp(a) + QStringLiteral(")");
}

// "RW"/"RO"/"W1C"/"RC" 대소문자 무시. 실패하면 false.
inline bool parseAccess(const QString& text, Access& out) {
  const QString t = text.trimmed().toUpper();
  if (t == QLatin1String("RW")) { out = Access::RW; return true; }
  if (t == QLatin1String("RO")) { out = Access::RO; return true; }
  if (t == QLatin1String("W1C")) { out = Access::W1C; return true; }
  if (t == QLatin1String("RC")) { out = Access::RC; return true; }
  return false;
}

}  // namespace apb
