#pragma once

namespace tb {

using TbProbeFn = void (*)(void*);

// Temporary debug helper: runs fn(arg) under a Windows SEH guard and
// prints the exception address + module/offset stack trace to stderr.
bool tbRunSeh(TbProbeFn fn, void* arg, const char* tag);

}  // namespace tb
