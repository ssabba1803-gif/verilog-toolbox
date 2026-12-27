#pragma once
#include <QVector>
#include "types/MemTypes.h"

namespace mem {

constexpr qlonglong kMinDepth = 2;
constexpr qlonglong kMaxDepth = 1048576;
constexpr int kMinWidth = 1;
constexpr int kMaxWidth = 1024;

// Depth로 필요한 주소 비트 수(ceil(log2(Depth))).
int addrWidthFor(qlonglong depth);

// Memory Config 설정 맵을 검증해 Config를 채운다. 오류는 errors에 모은다.
bool parseConfig(const Design& d, const QString& file, Config& cfg,
                 QVector<SourceError>& errors);

// ROM 초기값 파일을 읽어 Width 비트로 정규화한 16진수 단어를 돌려준다.
bool loadInit(const Config& cfg, const QString& file, int row,
              QStringList& words, QVector<SourceError>& errors);

}  // namespace mem
