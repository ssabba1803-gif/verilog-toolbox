#pragma once
#include <QString>

// 파서(slang)의 영문 진단 메시지를 초보자용 쉬운 한국어 원인 문장으로 바꾼다.
// 메시지 안의 따옴표 친 이름('foo')은 그대로 살려 문장에 넣는다.
namespace toolbox {

inline QString quotedDiagName(const QString& message) {
  const int a = message.indexOf(QLatin1Char('\''));
  if (a < 0) { return QString(); }
  const int b = message.indexOf(QLatin1Char('\''), a + 1);
  if (b <= a + 1) { return QString(); }
  return message.mid(a + 1, b - a - 1);
}

inline QString withName(const QString& name, const QString& base) {
  if (name.isEmpty()) { return base; }
  return QString("%1 (%2)").arg(base, name);
}

inline QString koreanDiagCause(const QString& code, const QString& message) {
  const QString hay = (code + " " + message).toLower();
  const QString name = quotedDiagName(message);
  if (hay.contains("undeclared")) {
    return withName(name, "선언되지 않은 이름을 사용했습니다.");
  }
  if (hay.contains("expected")) {
    return withName(name, "문법이 맞지 않습니다: 빠진 기호·키워드가 있습니다.");
  }
  if (hay.contains("unexpected")) {
    return withName(name, "문법이 맞지 않습니다: 예상치 못한 기호가 있습니다.");
  }
  if (hay.contains("duplicate")) {
    return withName(name, "같은 이름이 중복 선언되었습니다.");
  }
  if (hay.contains("not found") || hay.contains("cannot find")) {
    return withName(name, "찾으려는 대상(파일·모듈·이름)을 찾지 못했습니다.");
  }
  if (hay.contains("recursive")) {
    return QStringLiteral("재귀 인스턴스는 지원하지 않습니다.");
  }
  if (hay.contains("width") || hay.contains("range") ||
      hay.contains("dimension")) {
    return QStringLiteral("비트 폭(범위)이 맞지 않습니다.");
  }
  if (hay.contains("unused")) {
    return QStringLiteral("사용하지 않는 선언이 있습니다.");
  }
  if (hay.contains("implicit")) {
    return QStringLiteral("암묵적으로 선언된 이름이 있습니다.");
  }
  if (hay.contains("unknown")) {
    return withName(name, "알 수 없는 이름·값이 있습니다.");
  }
  if (hay.contains("syntax")) {
    return QStringLiteral("문법(구문) 오류가 있습니다.");
  }
  if (hay.contains("cannot")) {
    return QStringLiteral("해석할 수 없는 구문이 있습니다.");
  }
  return QStringLiteral("Verilog 문법·이름 문제가 있습니다.");
}

}  // namespace toolbox
