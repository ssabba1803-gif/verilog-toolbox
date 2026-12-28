#pragma once
#include <string>
#include <vector>
#include "../types/TopLinkTypes.h"
#include "TopLinkLogic.h"

#ifdef VPE_HAS_SLANG
#include <slang/ast/Expression.h>
#include <slang/ast/symbols/InstanceSymbols.h>
#include <slang/text/SourceManager.h>

namespace vpe {
namespace topdetail {
// 넷 심볼 경로 + 비트 범위(lo < 0 이면 넷 전체).
struct NetRef {
  std::string symPath;
  int lo = -1;
  int hi = -1;
};

// 인스턴스 한 포트가 연결한 넷 참조 목록.
struct PortNets {
  std::string portName;
  std::string direction;  // input | output | inout (서브모듈 포트 방향)
  std::vector<NetRef> refs;
};

// 최상위 아래 인스턴스 하나의 포트별 넷 참조.
struct InstanceNets {
  std::string path;
  int line = 0;
  std::vector<PortNets> ports;
};

// 연결 식에서 넷 참조를 뽑는다(변환식은 벗기고 연결·선택은 쪼갠다).
void collectConnRefs(const slang::ast::Expression& expr,
                     std::vector<NetRef>& out);
// 인스턴스 하나의 모든 포트 연결을 수집한다.
void collectInstanceNets(const slang::ast::InstanceSymbol& inst,
                         const std::string& rootPath,
                         const slang::SourceManager& sm,
                         InstanceNets& out);
// wire/reg 포트의 connectedTo·checkNote에 다른 인스턴스와 Top 로직을 채운다.
void fillConnectedTo(const std::vector<InstanceNets>& all,
                     TopInstanceLink& link, const toplogic::Db* db = nullptr);
}  // namespace topdetail
}  // namespace vpe
#endif
