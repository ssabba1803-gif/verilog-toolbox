#pragma once
#include <QString>
#include <QThread>
#include <string>
#include <vector>
#include "pipeline/FolderBatch.h"

// 폴더 일괄 추출(파일별 분석 + 5열 Ports .xlsx 저장)을 백그라운드에서 실행한다.
class BatchWorker : public QThread {
  Q_OBJECT
 public:
  BatchWorker(std::vector<std::string> inputs, vpe::ExtractConfig base,
              QString tempBase, QString stamp, QObject* parent = nullptr,
              vpe::BatchTopOptions top = {}, bool useTop = false);
  vpe::BatchResult result;
  QString errorText;

 signals:
  void progress(int done, int total, const QString& input);
  void done();

 protected:
  void run() override;

 private:
  std::vector<std::string> inputs_;
  vpe::ExtractConfig base_;
  QString tempBase_;
  QString stamp_;
  vpe::BatchTopOptions top_;
  bool useTop_ = false;
};
