#pragma once
#include <QString>

namespace top {

// 입력 파일 경로 검사(존재·파일 여부·260자 한계). 문제가 없으면 true.
bool checkInputPath(const QString& inputPath, QString& error);

// OpenXLSX로 열 수 있는 경로를 만든다.
//  - 260자를 넘는 경로는 명확한 오류.
//  - Windows에서 비ASCII 경로는 8.3 짧은 경로를 쓰고, 없으면 ASCII 임시
//    폴더로 복사본을 만든다(tempCopy가 채워지면 읽은 뒤 지운다).
//  - 임시 폴더마저 CP949로 표현할 수 없으면 명확한 오류.
bool resolveReadablePath(const QString& inputPath, QString& openPath,
                         QString& tempCopy, QString& error);

}  // namespace top
