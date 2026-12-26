#pragma once
#include <QString>
#include <QThread>
#include "exporter/PortDiff.h"

// 버전 비교(이전 .v vs 새 .v)를 작업 스레드에서 실행한다.
class PortDiffWorker : public QThread {
  Q_OBJECT
 public:
  PortDiffWorker(QString oldPath, QString newPath, QString tempBase,
                 QObject* parent = nullptr);
  vpe::PortDiffResult result;

 protected:
  void run() override;

 private:
  QString oldPath_;
  QString newPath_;
  QString tempBase_;
};
