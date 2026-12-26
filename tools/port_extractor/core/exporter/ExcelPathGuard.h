#pragma once
#include <string>

namespace vpe {

// Windows _MAX_PATH(260자) 한도를 코드 포인트 기준으로 검사한다.
// 넘으면 명확한 오류를 채우고 false를 돌려준다.
bool excelPathLengthOk(const std::string& utf8Path, std::string& error);

// 최종 저장 경로와 실제 쓰기(임시) 경로를 모두 검사한다.
bool excelWritePathOk(const std::string& finalPath,
                      const std::string& writePath, std::string& error);

}  // namespace vpe
