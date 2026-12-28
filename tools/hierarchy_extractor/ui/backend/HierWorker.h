#pragma once
#include <QPointer>
#include <atomic>
#include <memory>
#include "backend/HierLoader.h"

namespace hierui {

// 워커 스레드 본체: 추출 → (선택) 후처리 → 결과를 메인 스레드로 큐 전달.
void runLoadWorker(QPointer<HierLoader> guard, const hv::ScanConfig& cfg,
                   std::shared_ptr<std::atomic_bool> flag, quint64 id,
                   HierLoader::PostFn post);

}  // namespace hierui
