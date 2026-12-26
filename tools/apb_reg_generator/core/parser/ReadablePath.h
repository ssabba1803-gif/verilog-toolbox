#pragma once
#include <QString>

namespace apb {

// APB Excel 입력 경로를 검사하고 OpenXLSX로 열 수 있는 경로를 만든다.
//  - 빈 경로·없는 파일·폴더·260자 초과 경로는 명확한 오류.
//  - Windows에서 비ASCII 경로(예: 한글 폴더)는 8.3 짧은 경로를 쓰고,
//    없으면 ASCII 임시 폴더로 복사한다(tempCopy가 채워지면 읽은 뒤 지운다).
//  - 임시 폴더마저 CP949로 표현할 수 없으면 명확한 오류.
bool resolveApbReadablePath(const QString& inputPath, QString& openPath,
                            QString& tempCopy, QString& error);

}  // namespace apb
