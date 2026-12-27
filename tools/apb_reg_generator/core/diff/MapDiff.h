#pragma once
#include <QString>
#include <QStringList>
#include <QVector>

namespace apb {

// Address Map 두 버전 비교 결과 한 줄. kindLabel/mark는 화면용 한글 배지다.
struct DiffEntry {
  QString scope;        // "신호" 또는 "레지스터"
  QString kind;         // Added/Removed/Moved/Access/Reset/Direction
  QString kindLabel;    // 추가/삭제/주소 이동/속성 변경/리셋 변경/방향 변경
  QString mark;         // +, -, ↔, ✎ 등 짧은 기호
  QString name;         // 신호명 또는 I2C 주소
  QString before;
  QString after;
  QString detail;       // 쉬운 한글 설명
  bool headerImpact = false;
};

struct DiffSummary {
  int added = 0;
  int removed = 0;
  int moved = 0;
  int accessChanged = 0;
  int resetChanged = 0;
  int directionChanged = 0;
  int headerAdded = 0;
  int headerRemoved = 0;
  int headerChanged = 0;
  bool headerImpact = false;   // C 헤더 매크로에 영향이 있는가
  QStringList headerDetails;   // 매크로 추가/삭제/변경 목록(짧게)
  int total() const {
    return added + removed + moved + accessChanged + resetChanged +
           directionChanged;
  }
};

struct MapDiffResult {
  bool ok = false;
  QString error;          // 3단 오류 안내(배지 포함) 또는 빈 문자열
  QString oldFile;
  QString newFile;
  QVector<DiffEntry> entries;
  DiffSummary summary;
};

// 이미 읽은 두 MapDocument를 검증해 신호·레지스터·Access·Reset·방향·
// C 헤더 매크로 영향을 비교한다.
class MapDiff {
 public:
  static MapDiffResult compareFiles(const QString& oldPath,
                                    const QString& newPath,
                                    const QString& moduleName);
};

}  // namespace apb
