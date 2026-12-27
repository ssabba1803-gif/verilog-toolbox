#pragma once
#include "parser/NetSlice.h"

namespace top {
namespace slicedetail {

// 잘못된 템플릿에 원인·해결 문장을 채워 돌려준다.
NetTemplate fail(NetTemplate t, const QString& error,
                 const QString& action);
NetTemplate badName(NetTemplate t, const QString& text);
NetTemplate badSlice(NetTemplate t, const QString& text);

// 대괄호 안 비트 번호 하나를 읽는다. 숫자가 아니거나 상한을 넘으면 오류.
NetTemplate parseIndex(NetTemplate t, const QString& text,
                       const QString& digits, int& out);

}  // namespace slicedetail
}  // namespace top
