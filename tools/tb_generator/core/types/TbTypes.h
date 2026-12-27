#pragma once
#include <QRegularExpression>
#include <QString>
#include <QStringList>
#include <QVector>

namespace tb {

// 테스트벤치에 연결할 DUT 포트 하나.
struct TbPort {
  QString name;
  QString direction;    // input / output / inout
  int width = 1;
  bool widthKnown = true;
  QString widthExpr;    // 폭을 계산하지 못했을 때 원래 식

  bool isInput() const { return direction == QLatin1String("input"); }
  bool isOutput() const { return direction == QLatin1String("output"); }

  // 선언에 쓸 폭: 스칼라면 빈 문자열, 아니면 [msb:lsb].
  QString declRange() const {
    if (widthKnown) {
      return width <= 1 ? QString() : QString("[%1:0]").arg(width - 1);
    }
    if (widthExpr.trimmed().isEmpty()) { return QString(); }
    return QString("[%1-1:0]").arg(widthExpr.trimmed());
  }
};

struct TbDesign {
  QString moduleName;
  QString sourceFile;
  QVector<TbPort> ports;
  QStringList parameters;   // 폭 식에 나온 파라미터 이름(기본값 8)
  bool fromExcel = false;

  int paramIndex(const QString& name) const {
    for (int i = 0; i < parameters.size(); ++i) {
      if (parameters.at(i) == name) { return i; }
    }
    return -1;
  }

  // 폭 식에서 파라미터 같은 식별자를 뽑아 목록에 추가한다.
  void addParametersFrom(const QString& expr) {
    static const QRegularExpression re(
        QStringLiteral("[A-Za-z_][A-Za-z0-9_$]*"));
    auto it = re.globalMatch(expr);
    while (it.hasNext()) {
      const QString id = it.next().captured(0);
      if (id.startsWith(QLatin1Char('$'))) { continue; }
      if (paramIndex(id) >= 0) { continue; }
      parameters.append(id);
    }
  }
};

struct TbGenOptions {
  QString clockOverride;   // 빈칸이면 자동 감지
  QString resetOverride;   // 빈칸이면 자동 감지
  bool polarityOverride = false;
  bool resetActiveLow = true;
};

struct TbGenResult {
  bool ok = false;
  QString code;
  QString error;           // 3단 오류 안내(배지 포함)
  QString clockName;       // 실제 사용한 클럭 포트(없으면 빈 문자열)
  QString resetName;       // 실제 사용한 리셋 포트(없으면 빈 문자열)
  bool resetActiveLow = true;
};

}  // namespace tb
