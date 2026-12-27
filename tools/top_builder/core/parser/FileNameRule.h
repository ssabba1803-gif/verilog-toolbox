#pragma once
#include <QString>

namespace top {

// "su<숫자>_<모듈명>.xlsx" 규칙을 해석한다(확장자 대소문자 무시).
// 규칙에 맞으면 true와 index·moduleName을 채운다.
bool parseModuleFileName(const QString& fileName, int& index,
                         QString& moduleName);

// 인스턴스 이름: 엑셀 파일명 stem 그대로 su<숫자>_<모듈명>
QString instanceNameFor(int index, const QString& moduleName);

}  // namespace top
