#include "validator/DuplicateCheck.h"
#include <QMap>
#include "validator/RowChecks.h"

namespace apb_demux {
namespace {

const QString kFixAlg =
    QStringLiteral("Algorithm을 서로 다른 이름으로 바꾸세요(대소문자만 다른 "
                   "이름도 Define이 겹칩니다).");

void checkAlgorithms(DemuxResult& res) {
  QMap<QString, int> firstByUpper;
  for (int i = 0; i < res.rows.size(); ++i) {
    const Row& row = res.rows.at(i);
    if (row.algorithm.isEmpty()) { continue; }
    const QString key = row.algorithm.toUpper();
    const auto it = firstByUpper.constFind(key);
    if (it == firstByUpper.constEnd()) {
      firstByUpper.insert(key, i);
      continue;
    }
    const Row& first = res.rows.at(it.value());
    vdetail::addRowError(res, i, QStringLiteral("Algorithm"),
        QString("%1 · %2 — Algorithm '%3'이 %4행과 중복입니다 (생성 차단)")
            .arg(row.subTop, row.algorithm, row.algorithm)
            .arg(first.excelRow),
        QStringLiteral("중복"),
        QString("Algorithm '%1'이 %2행에서 이미 사용되었습니다.")
            .arg(row.algorithm).arg(first.excelRow),
        kFixAlg);
  }
}

}  // namespace

void markDuplicates(DemuxResult& res) {
  checkAlgorithms(res);
}

}  // namespace apb_demux
