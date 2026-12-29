#include "verify/TopBuildCli.h"

namespace top::verify {
namespace {

void splitComma(const QString& value, QStringList& out) {
  for (const QString& part : value.split(QLatin1Char(','))) {
    if (!part.trimmed().isEmpty()) { out << part.trimmed(); }
  }
}

void setError(TopBuildOptions& opt, const QString& msg) {
  if (!opt.ok) { return; }
  opt.ok = false;
  opt.error = msg;
}

}  // namespace

QString topBuildUsage() {
  return QStringLiteral(
      "사용법: top_build --excel <폴더|xlsx파일,...> [옵션]\n"
      "  --top <이름>            Top 모듈명(기본 top, 외부 검증은 자동 감지)\n"
      "  --out <top.v>           생성한 Top Verilog 저장\n"
      "  --verify                L1 정적 왕복 검증\n"
      "  --verify-external <top.v>  기존 외부 top.v를 L1로 검증\n"
      "  --emit-l2-tb <tb.v>     L2 walking-one 스텁 연결 TB 저장\n"
      "  --sim                   L2 TB를 iverilog/vvp로 실제 실행\n"
      "  --report <out.txt|out.csv>  검증 보고서 저장\n"
      "  --strict                MANUAL(수동 확인)도 실패로 처리\n"
      "  --timeout <ms>          L2 시뮬레이터 제한 시간(기본 60000)\n"
      "종료 코드: 0 PASS · 1 FAIL · 2 입력 오류 · 3 도구 없음\n");
}

TopBuildOptions parseTopBuildOptions(const QStringList& args) {
  TopBuildOptions opt;
  for (int i = 0; i < args.size(); ++i) {
    const QString arg = args.at(i);
    QString key = arg;
    QString val;
    bool hasVal = false;
    const int eq = arg.indexOf(QLatin1Char('='));
    if (eq >= 0) {
      key = arg.left(eq);
      val = arg.mid(eq + 1);
      hasVal = true;
    }
    const bool needs = key == "--excel" || key == "--folder" ||
        key == "--top" || key == "--out" || key == "--verify-external" ||
        key == "--check-top" || key == "--emit-l2-tb" ||
        key == "--report" || key == "--timeout";
    if (needs && !hasVal && i + 1 >= args.size()) {
      setError(opt, key + " 값이 없습니다.");
      return opt;
    }
    if (needs && !hasVal) { val = args.at(++i); }
    if (key == "--help" || key == "-h") { opt.help = true; }
    else if (key == "--excel" || key == "--folder") {
      splitComma(val, opt.excel);
    }
    else if (key == "--top") { opt.topName = val; }
    else if (key == "--out") { opt.outTop = val; }
    else if (key == "--verify") { opt.verify = true; }
    else if (key == "--verify-external" || key == "--check-top") {
      opt.externalTop = val;
    }
    else if (key == "--emit-l2-tb") { opt.emitL2Tb = val; }
    else if (key == "--sim") { opt.sim = true; }
    else if (key == "--report") { opt.report = val; }
    else if (key == "--strict") { opt.strict = true; }
    else if (key == "--timeout") {
      bool ok = false;
      const int ms = val.toInt(&ok);
      if (!ok || ms < 1) { setError(opt, "--timeout 값이 올바르지 않습니다."); }
      opt.timeoutMs = ms;
    }
    else { setError(opt, "알 수 없는 옵션: " + key); }
    if (!opt.ok) { return opt; }
  }
  return opt;
}

}  // namespace top::verify
