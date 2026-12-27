#include "Worker.h"
#include <exception>
#include <utility>
#include "../../core/parser/SlangFrontend.h"
#include "ErrorHint.h"

Worker::Worker(QString path, vpe::ExtractConfig config, QString tempBase,
               QObject* parent)
    : QThread(parent),
      path_(std::move(path)),
      config_(std::move(config)),
      tempBase_(std::move(tempBase)) {}

void Worker::run() {
  vpe::SlangFrontend fe;
  auto progress = [this](int step, const std::string& state) {
    emit this->step(step, QString::fromStdString(state));
  };
  try {
    result = vpe::analyzeInputs(config_, fe, tempBase_.toStdString(),
                                progress);
  } catch (const std::exception& e) {
    result = vpe::ExtractResult{};
    result.status = "error";
    errorText = toolbox::internalError(
        QString("분석 중"), QString::fromUtf8(e.what()));
  } catch (...) {
    result = vpe::ExtractResult{};
    result.status = "error";
    errorText = toolbox::internalError(
        QString("분석 중"), QStringLiteral("알 수 없는 예외가 발생했습니다"));
  }
  exitCode = 0;
  if (result.status == "warning") { exitCode = 1; }
  if (result.status == "error") { exitCode = 2; emit step(5, "skipped"); }
  emit done();
}
