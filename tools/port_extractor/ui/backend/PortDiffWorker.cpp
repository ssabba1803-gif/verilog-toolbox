#include "backend/PortDiffWorker.h"
#include <exception>
#include <utility>

PortDiffWorker::PortDiffWorker(QString oldPath, QString newPath,
                               QString tempBase, QObject* parent)
    : QThread(parent),
      oldPath_(std::move(oldPath)),
      newPath_(std::move(newPath)),
      tempBase_(std::move(tempBase)) {}

void PortDiffWorker::run() {
  try {
    result = vpe::diffPortFiles(oldPath_.toStdString(),
                                newPath_.toStdString(),
                                tempBase_.toStdString());
  } catch (const std::exception& e) {
    result = vpe::PortDiffResult();
    result.error = std::string("버전 비교 중 예외: ") + e.what();
  } catch (...) {
    result = vpe::PortDiffResult();
    result.error = "버전 비교 중 알 수 없는 예외가 발생했습니다.";
  }
}
