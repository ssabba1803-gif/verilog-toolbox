#pragma once
#include <QString>
#include <QVector>
#include "types/LintWarning.h"
#include "types/TopModel.h"

namespace top {

// 점검 열 문장("점검해 보세요: assign L88 (...)")을 비차단 경고 문장으로.
QString logicNoteMessage(const QString& note);

// 점검 열(Top 로직 연결)이 있는 행을 비차단 경고로 돌려준다.
QVector<LintWarning> checkTopLogicNotes(const QVector<ModuleSource>& modules);

}  // namespace top
