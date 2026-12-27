#pragma once
#include <string>
#include <vector>

namespace vpe {

// 폴더 일괄 추출 미리보기 목록의 한 파일.
struct FolderEntry {
  std::string path = "";      // 절대 경로(UTF-8)
  std::string relPath = "";   // 선택 폴더 기준 상대 경로('/' 구분)
  std::string name = "";      // 파일 이름
  std::string ext = "";       // 소문자 확장자(".v", ".sv", ".txt" ...)
  bool recognized = false;    // Verilog 소스(.v/.sv) 여부
  std::string reason = "";    // 제외 사유(인식된 파일은 빈 문자열)
};

struct FolderScan {
  bool ok = false;
  std::string error = "";
  int recognized = 0;
  int ignored = 0;
  std::vector<FolderEntry> entries;  // 인식 우선, 상대 경로 순
};

// .v / .sv(대소문자 무시)를 Verilog 소스로 본다.
bool isVerilogSourceName(const std::string& fileName);

// 폴더 하위(재귀)를 스캔해 인식/제외 파일 목록을 돌려준다.
// 숨김(점으로 시작) 항목은 건너뛰고 최대 2000개까지 모은다.
FolderScan scanVerilogFolder(const std::string& folder);

}  // namespace vpe
