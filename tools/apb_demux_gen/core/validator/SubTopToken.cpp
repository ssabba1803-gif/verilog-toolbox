#include "validator/SubTopRules.h"
#include "parser/Ident.h"
#include "validator/RowChecks.h"

namespace apb_demux {
namespace subrules {
namespace {

const QString kTplAction =
    QStringLiteral("[Excel 템플릿 다운로드] 양식을 참고해 값을 고치세요.");

void addTokenError(DemuxResult& res, int idx, const QString& message,
                   const QString& note, const QString& cause,
                   const QString& action) {
  vdetail::addRowError(res, idx, QStringLiteral("SubTop"), message, note,
                       cause, action);
}

// 상위 모듈 apb_demux_top·마스터 포트 PSEL_M과 겹치는 예약 이름을 막는다.
bool checkReservedNames(DemuxResult& res, int idx, const QString& token) {
  const bool isTop =
      token.compare(QLatin1String("top"), Qt::CaseInsensitive) == 0;
  if (isTop) {
    addTokenError(res, idx,
        QString("%1: SubTop은 'top'으로 쓸 수 없습니다 (생성 차단)")
            .arg(token),
        QStringLiteral("예약된 이름"),
        QStringLiteral("'%1'은 상위 모듈 apb_demux_top과 이름이 겹칩니다.")
            .arg(token),
        QStringLiteral("SubTop 이름을 top이 아닌 다른 이름으로 바꾸세요."));
    return false;
  }
  const bool isM =
      token.compare(QLatin1String("M"), Qt::CaseInsensitive) == 0;
  if (isM) {
    addTokenError(res, idx,
        QString("%1: SubTop에 'M'은 쓸 수 없습니다 (생성 차단)").arg(token),
        QStringLiteral("예약된 이름"),
        QStringLiteral("SubTop 'M'은 마스터 포트 PSEL_M·PADDR_M과 "
                       "겹칩니다."),
        QStringLiteral("SubTop 이름을 M이 아닌 다른 이름으로 바꾸세요."));
    return false;
  }
  return true;
}

}  // namespace

bool checkSubTopToken(DemuxResult& res, int idx, const QString& token) {
  if (!checkReservedNames(res, idx, token)) { return false; }
  if (isReservedWord(token)) {
    addTokenError(res, idx,
        QString("%1: SubTop이 Verilog 예약어입니다 (생성 차단)").arg(token),
        QStringLiteral("예약어"),
        QString("'%1'은 Verilog 예약어입니다.").arg(token), kTplAction);
    return false;
  }
  if (isSimpleIdentifier(token)) { return true; }
  addTokenError(res, idx,
      QString("%1: SubTop이 Verilog 식별자가 아닙니다 (생성 차단)")
          .arg(token),
      QStringLiteral("비식별자"),
      QString("SubTop '%1'는 영문·숫자·밑줄만 쓰고 영문/밑줄로 "
              "시작해야 합니다.").arg(token),
      kTplAction);
  return false;
}

}  // namespace subrules
}  // namespace apb_demux
