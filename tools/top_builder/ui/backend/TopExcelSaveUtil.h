#pragma once
#include <QString>
#include <QStringList>
#include "types/BuildResult.h"
#include "types/RowEdit.h"

namespace topsave {

struct SaveSummary {
  int files = 0;
  int rows = 0;
  QStringList savedNames;
  QStringList backups;
};

// 수정된 파일들을 저장한다(성공한 파일의 편집은 edits에서 지운다).
// 실패가 있으면 첫 오류 문장(3단 배지 포함)을 돌려주고, 없으면 빈 문자열.
QString saveAllEdits(const top::BuildResult& last, const QString& folder,
                     top::RowEditMap& edits, const QString& spec,
                     bool asCopy, SaveSummary& sum);
QString buildSaveStatus(const SaveSummary& sum, bool asCopy,
                        int remainingEdits);
int countEditedRows(const top::RowEditMap& edits);

}  // namespace topsave
