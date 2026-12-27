#pragma once
#include <QString>

// 사용자에게 보여 주는 오류를 "어디를 고쳐야 하는지" 1초에 알게 하는 공통
// 3단 구조 헬퍼: [수정 대상 배지] + 위치 + 원인 + 한 줄 해결 방법.
namespace toolbox {

enum class ErrorTarget {
  VerilogCode,   // .v 파일의 구문·문법·중복 포트
  ExcelFile,     // .xlsx 시트/열/값/행 상한/깨진 파일
  Settings,      // 모듈명·출력 이름·경로 설정
  Environment,   // iverilog 미설치, 잠김, 권한, 260자 경로
  ProgramBug     // 내부 예외 — 사용자 실수가 아닌 프로그램 문제
};

inline QString errorBadge(ErrorTarget target) {
  switch (target) {
    case ErrorTarget::VerilogCode: return QStringLiteral("[Verilog 코드 수정]");
    case ErrorTarget::ExcelFile: return QStringLiteral("[Excel 파일 수정]");
    case ErrorTarget::Settings: return QStringLiteral("[설정 확인]");
    case ErrorTarget::Environment: return QStringLiteral("[PC 환경 확인]");
    case ErrorTarget::ProgramBug:
      return QStringLiteral("[프로그램 점검 필요]");
  }
  return QStringLiteral("[프로그램 점검 필요]");
}

// 배지 한 개 + 짧은 한 줄(원인 또는 상태).
inline QString hintLine(ErrorTarget target, const QString& text) {
  return errorBadge(target) + QStringLiteral(" ") + text;
}

inline QString solveLine(const QString& solution) {
  return QStringLiteral("해결: ") + solution;
}

// 배지 + 위치(파일·시트·셀·줄) + 원인 + 해결 줄을 한 문자열로 만든다.
inline QString formatError(ErrorTarget target, const QString& where,
                           const QString& cause, const QString& solution) {
  QString out = errorBadge(target);
  if (!where.isEmpty()) { out += QStringLiteral(" ") + where; }
  if (!cause.isEmpty()) {
    out += QStringLiteral("\n원인: ") + cause;
  }
  if (!solution.isEmpty()) {
    out += QStringLiteral("\n") + solveLine(solution);
  }
  return out;
}

inline QString internalError(const QString& what, const QString& detail) {
  return formatError(ErrorTarget::ProgramBug, what,
                     detail.isEmpty() ? QStringLiteral("예상치 못한 내부 오류")
                                      : detail,
                     QStringLiteral("같은 조작을 다시 해 보고, 계속되면 "
                                    "[오류 복사]로 내용을 전달해 주세요."));
}

inline ErrorTarget targetForApbSheet(const QString& sheet) {
  if (sheet == QLatin1String("Module Name")) {
    return ErrorTarget::Settings;
  }
  if (sheet == QLatin1String("Address Map") ||
      sheet == QLatin1String("Signal Connection")) {
    return ErrorTarget::ExcelFile;
  }
  return ErrorTarget::ProgramBug;
}

}  // namespace toolbox
