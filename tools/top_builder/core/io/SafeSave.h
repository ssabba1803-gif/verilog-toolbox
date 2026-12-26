#pragma once
#include <QString>

namespace top {

// .v 파일을 임시 파일에 쓴 뒤 원자적으로 교체한다.
// 실패하면 원본은 그대로 두고 임시 파일을 지운다(롤백).
// 260자 초과 경로와 CP949로 표현 불가능한 임시 경로는 명확히 오류로 알린다.
bool saveTextFileSafely(const QString& finalPath, const QString& content,
                        QString& error);

}  // namespace top
