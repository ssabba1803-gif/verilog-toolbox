#include "BatchWorker.h"
#include <exception>
#include <utility>
#include "ErrorHint.h"
#include "parser/SlangFrontend.h"

BatchWorker::BatchWorker(std::vector<std::string> inputs,
                         vpe::ExtractConfig base, QString tempBase,
                         QString stamp, QObject* parent,
                         vpe::BatchTopOptions top, bool useTop)
    : QThread(parent),
      inputs_(std::move(inputs)),
      base_(std::move(base)),
      tempBase_(std::move(tempBase)),
      stamp_(std::move(stamp)),
      top_(std::move(top)),
      useTop_(useTop) {}

void BatchWorker::run() {
  vpe::SlangFrontend fe;
  auto progress = [this](int done, int total, const std::string& input) {
    emit this->progress(done, total, QString::fromStdString(input));
  };
  try {
    if (useTop_) {
      result = vpe::extractBatchWithTop(inputs_, base_, top_, fe,
          tempBase_.toStdString(), stamp_.toStdString(), progress);
    } else {
      result = vpe::extractBatch(inputs_, base_, fe,
          tempBase_.toStdString(), stamp_.toStdString(), progress);
    }
  } catch (const std::exception& e) {
    result = vpe::BatchResult{};
    errorText = toolbox::internalError(
        QString("일괄 추출 중"), QString::fromUtf8(e.what()));
  } catch (...) {
    result = vpe::BatchResult{};
    errorText = toolbox::internalError(
        QString("일괄 추출 중"), QStringLiteral("알 수 없는 예외가 발생했습니다"));
  }
  emit done();
}
