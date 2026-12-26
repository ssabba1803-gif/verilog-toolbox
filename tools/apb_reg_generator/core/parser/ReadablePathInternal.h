#pragma once
#include <QString>

namespace apb {
namespace rpdetail {

bool isAsciiText(const QString& text);

// 비ASCII 경로일 때만 호출한다(ASCII는 호출부에서 바로 통과).
bool resolveNonAsciiPath(const QString& inputPath, QString& openPath,
                         QString& tempCopy, QString& error);

}  // namespace rpdetail
}  // namespace apb
