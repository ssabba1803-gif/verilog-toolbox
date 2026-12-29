#include "validator/SubTopRules.h"
#include <QMap>
#include "parser/Ident.h"
#include "validator/RowChecks.h"

namespace apb_demux {
namespace subrules {
namespace {

const QString kFixSub =
    QStringLiteral("SubTop 이름을 서로 다르게 바꾸세요(Windows 파일 이름은 "
                   "대소문자를 구분하지 않습니다).");
const QString kSubTplAction =
    QStringLiteral("[Excel 템플릿 다운로드] 양식을 참고해 값을 고치세요.");

bool isAllToken(const QString& token) {
  return token == QLatin1String("*") ||
         token.compare(QLatin1String("ALL"), Qt::CaseInsensitive) == 0;
}

void addSubTopError(DemuxResult& res, int idx, const QString& column,
                    const QString& message, const QString& note,
                    const QString& cause, const QString& action) {
  vdetail::addRowError(res, idx, column, message, note, cause, action);
}

bool checkOneToken(DemuxResult& res, int idx, const QString& token) {
  if (isReservedWord(token)) {
    addSubTopError(res, idx, QStringLiteral("SubTop"),
        QString("%1: SubTop이 Verilog 예약어입니다 (생성 차단)").arg(token),
        QStringLiteral("예약어"),
        QString("'%1'은 Verilog 예약어입니다.").arg(token), kSubTplAction);
    return false;
  }
  if (isSimpleIdentifier(token)) { return true; }
  addSubTopError(res, idx, QStringLiteral("SubTop"),
      QString("%1: SubTop이 Verilog 식별자가 아닙니다 (생성 차단)").arg(token),
      QStringLiteral("비식별자"),
      QString("SubTop '%1'는 영문·숫자·밑줄만 쓰고 영문/밑줄로 "
              "시작해야 합니다.").arg(token),
      kSubTplAction);
  return false;
}

}  // namespace

void parseSubTop(const QString& raw, bool& all, QStringList& targets) {
  all = false;
  targets.clear();
  const QStringList parts = raw.split(QLatin1Char(','));
  for (const QString& part : parts) {
    const QString token = part.trimmed();
    if (token.isEmpty()) { continue; }
    if (isAllToken(token)) { all = true; continue; }
    if (!targets.contains(token)) { targets.append(token); }
  }
}

void checkSubTopTokens(DemuxResult& res, int idx) {
  const Row& row = res.rows.at(idx);
  if (row.targets.isEmpty() && !row.all) {
    addSubTopError(res, idx, QStringLiteral("SubTop"),
        QString("행 %1: SubTop이 비어 있습니다 (생성 차단)").arg(row.excelRow),
        QStringLiteral("빈 SubTop"),
        QStringLiteral("SubTop 값이 비어 있습니다."), kSubTplAction);
    return;
  }
  for (const QString& token : row.targets) {
    checkOneToken(res, idx, token);
  }
}

void checkSubTopCase(DemuxResult& res) {
  QMap<QString, QPair<int, QString>> firstByLower;
  for (int i = 0; i < res.rows.size(); ++i) {
    const Row& row = res.rows.at(i);
    for (const QString& token : row.targets) {
      const QString key = token.toLower();
      const auto it = firstByLower.constFind(key);
      if (it == firstByLower.constEnd()) {
        firstByLower.insert(key, qMakePair(i, token));
        continue;
      }
      const int firstRow = res.rows.at(it.value().first).excelRow;
      const QString firstToken = it.value().second;
      if (firstToken == token) { continue; }
      addSubTopError(res, i, QStringLiteral("SubTop"),
          QString("%1 — SubTop이 '%2'와 대소문자만 다릅니다 "
                  "(Windows 파일 이름 충돌 · 생성 차단)").arg(token, firstToken),
          QStringLiteral("대소문자 중복"),
          QString("SubTop '%1'은 %2행의 '%3'과 대소문자만 다릅니다.")
              .arg(token).arg(firstRow).arg(firstToken),
          kFixSub);
    }
  }
}

void checkAllTargets(DemuxResult& res) {
  bool hasIndividual = false;
  int firstAll = -1;
  for (int i = 0; i < res.rows.size(); ++i) {
    const Row& row = res.rows.at(i);
    if (!row.targets.isEmpty()) { hasIndividual = true; }
    if (row.all && firstAll < 0) { firstAll = i; }
  }
  if (hasIndividual || firstAll < 0) { return; }
  const Row& row = res.rows.at(firstAll);
  addSubTopError(res, firstAll, QStringLiteral("SubTop"),
      QString("%1: 개별 SubTop이 없어 ALL을 펼칠 수 없습니다 (생성 차단)")
          .arg(row.subTop),
      QStringLiteral("개별 SubTop 없음"),
      QStringLiteral("ALL/* 행만 있고 개별 SubTop(예: A1A) 행이 없습니다."),
      QStringLiteral("개별 SubTop이 든 행을 하나 이상 추가하세요."));
}

void buildExpandedGroups(DemuxResult& res) {
  res.subTops.clear();
  res.groups.clear();
  for (const Row& row : res.rows) {
    for (const QString& token : row.targets) {
      if (res.groups.contains(token)) { continue; }
      res.subTops << token;
      res.groups.insert(token, QVector<int>());
    }
  }
  for (int i = 0; i < res.rows.size(); ++i) {
    const Row& row = res.rows.at(i);
    if (row.all) {
      for (const QString& sub : res.subTops) { res.groups[sub].append(i); }
      continue;
    }
    for (const QString& token : row.targets) { res.groups[token].append(i); }
  }
}

QVector<int> uniqueRows(const DemuxResult& res, const QString& subTop) {
  QVector<int> out;
  const QVector<int> idxs = res.groups.value(subTop);
  for (int idx : idxs) {
    const Row& row = res.rows.at(idx);
    if (row.all || row.targets.size() != 1) { continue; }
    if (row.targets.at(0) != subTop) { continue; }
    if (!row.baseOk || !row.endOk || row.base > row.end) { continue; }
    out.append(idx);
  }
  return out;
}

}  // namespace subrules
}  // namespace apb_demux
