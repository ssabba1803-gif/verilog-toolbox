#include "parser/TbSehProbe.h"
#include <cstdio>

#ifdef _MSC_VER
#include <windows.h>

namespace tb {
namespace {

void tbReportSeh(EXCEPTION_POINTERS* ep, const char* tag) {
  const auto* rec = ep->ExceptionRecord;
  const void* ip = rec->ExceptionAddress;
  HMODULE mod = nullptr;
  char path[MAX_PATH] = {0};
  const DWORD flags = GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
      GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT;
  if (GetModuleHandleExA(flags, static_cast<LPCSTR>(ip), &mod) && mod) {
    GetModuleFileNameA(mod, path, MAX_PATH);
  }
  fprintf(stderr, "TBSEH %s code=0x%08lX ip=%p mod=%s off=0x%llX fault=%p\n",
          tag, rec->ExceptionCode, ip, path,
          static_cast<unsigned long long>(
              reinterpret_cast<uintptr_t>(ip) -
              reinterpret_cast<uintptr_t>(mod)),
          reinterpret_cast<const void*>(rec->ExceptionInformation[1]));
  void* frames[24];
  const USHORT n = CaptureStackBackTrace(0, 24, frames, nullptr);
  for (USHORT i = 0; i < n; ++i) {
    HMODULE m = nullptr;
    char mp[MAX_PATH] = {0};
    if (GetModuleHandleExA(flags, static_cast<LPCSTR>(frames[i]), &m) && m) {
      GetModuleFileNameA(m, mp, MAX_PATH);
    }
    fprintf(stderr, "TBSEH %s #%u %s+0x%llX\n", tag, i, mp,
            static_cast<unsigned long long>(
                reinterpret_cast<uintptr_t>(frames[i]) -
                reinterpret_cast<uintptr_t>(m)));
  }
}

}  // namespace

bool tbRunSeh(TbProbeFn fn, void* arg, const char* tag) {
  __try {
    fn(arg);
    return true;
  } __except (tbReportSeh(GetExceptionInformation(), tag),
              EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

}  // namespace tb
#else
namespace tb {
bool tbRunSeh(TbProbeFn fn, void* arg, const char*) {
  fn(arg);
  return true;
}
}  // namespace tb
#endif
