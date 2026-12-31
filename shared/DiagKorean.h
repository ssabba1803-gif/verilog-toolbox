#pragma once
#include <QString>
#include "DiagKoreanKo.h"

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
  const QString c = code.toLower();
  const QString hay = (code + " " + message).toLower();
  const QString name = quotedDiagName(message);
  if (c == QLatin1String("vpe-include-missing") ||
      hay.contains("couldnotopeninclude") || hay.contains("include file")) {
    return withName(name, "`include 헤더 파일을 찾지 못했습니다.");
  }
  if (c == QLatin1String("vpe-file-open")) { return "파일을 열지 못했습니다."; }
  if (c == QLatin1String("vpe-encoding")) {
    return "인코딩을 판별하지 못했습니다(UTF-8/CP949 아님).";
  }
  if (c == QLatin1String("vpe-file-too-large")) {
    return "파일이 너무 커서 읽지 않았습니다(최대 64 MiB).";
  }
  if (c == QLatin1String("vpe-ext")) { return "지원하지 않는 파일 형식입니다."; }
  if (c == QLatin1String("vpe-no-module")) { return "module 선언을 찾지 못했습니다."; }
  if (c == QLatin1String("vpe-temp") || c == QLatin1String("vpe-stage")) {
    return "임시 작업 폴더·ASCII 경로 문제입니다.";
  }
  if (c == QLatin1String("vpe-select")) { return "최상위 모듈을 정하지 못했습니다."; }
  if (c == QLatin1String("vpe-top-instance")) {
    return "Top 파일에서 이 모듈의 인스턴스를 찾지 못했습니다.";
  }
  if (c == QLatin1String("vpe-top-parse")) {
    return "Top 파일 문법을 해석하지 못했습니다.";
  }
  const QString ko = koreanDiagCauseKo(hay);
  if (!ko.isEmpty()) { return ko; }
  if (hay.contains("undeclared") || hay.contains("not declared") ||
      hay.contains("unknown identifier")) {
    return withName(name, "선언되지 않은 이름을 사용했습니다.");
  }
  if (hay.contains("unknown module") || hay.contains("unknownmodule")) {
    return withName(name, "정의되지 않은 모듈을 인스턴스화했습니다.");
  }
  if (hay.contains("duplicate") || hay.contains("redefinition") ||
      hay.contains("already declared")) {
    return withName(name, "같은 이름이 중복 선언되었습니다.");
  }
  if (hay.contains("expected") || hay.contains("unexpected") ||
      hay.contains("syntax") || hay.contains("token")) {
    return withName(name, "문법이 맞지 않습니다(빠진 기호·키워드 확인).");
  }
  if (hay.contains("recursive")) {
    return "재귀 인스턴스는 지원하지 않습니다.";
  }
  if (hay.contains("not found") || hay.contains("cannot find")) {
    return withName(name, "찾으려는 대상(파일·모듈·이름)을 찾지 못했습니다.");
  }
  if (hay.contains("width") || hay.contains("range") ||
      hay.contains("dimension")) {
    return "비트 폭(범위)이 맞지 않습니다.";
  }
  if (hay.contains("unused")) { return "사용하지 않는 선언이 있습니다."; }
  if (hay.contains("implicit")) { return "암묵적으로 선언된 이름이 있습니다."; }
  if (hay.contains("unknown")) { return withName(name, "알 수 없는 이름·값이 있습니다."); }
  if (hay.contains("cannot") || hay.contains("could not")) {
    return "해석할 수 없는 구문이 있습니다.";
  }
  if (message.trimmed().isEmpty()) { return "Verilog 분석 중 문제가 있습니다."; }
  return "Verilog 분석 중 문제가 보고되었습니다(원문 참고).";
}

}  // namespace toolbox
