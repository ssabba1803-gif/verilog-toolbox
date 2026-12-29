#include "backend/ApbDemuxAppController.h"
#include <QClipboard>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QMimeData>
#include <QUrl>
#include "ErrorHint.h"
#include "diagram/DemuxDiagram.h"
#include "exporter/OutputWriter.h"

namespace {
const char* kGenSaveKey = "apb_demux_gen/saveDir";
}  // namespace

void ApbDemuxAppController::renderDiagram() {
  diagramSvg_.clear();
  diagramUrl_.clear();
  if (!hasFile_ || result_.rows.isEmpty()) { return; }
  const apb_demux::DiagramModel model =
      apb_demux::buildDiagramModel(result_, activeSubTop_, selectedRow_);
  if (!model.overview && model.slaves.isEmpty()) { return; }
  const QString svg = apb_demux::buildDiagramSvg(model);
  if (svg.isEmpty()) { return; }
  diagramSvg_ = svg;
  const QString dir = QDir::tempPath() +
      QStringLiteral("/verilog-toolbox-apbdemux-%1")
          .arg(QCoreApplication::applicationPid());
  QDir().mkpath(dir);
  diagramSerial_ += 1;
  const QString path = dir + QString("/diagram_%1.svg").arg(diagramSerial_);
  QFile f(path);
  const QByteArray data = svg.toUtf8();
  const bool ok = f.open(QIODevice::WriteOnly) && f.write(data) == data.size();
  f.close();
  if (!ok) {
    diagramSvg_.clear();
    return;
  }
  if (!diagramFile_.isEmpty()) { QFile::remove(diagramFile_); }
  diagramFile_ = path;
  diagramUrl_ = QUrl::fromLocalFile(path).toString();
}

bool ApbDemuxAppController::generate(const QString& folderUrlOrPath) {
  needFolder_ = false;
  if (!result_.ok) {
    statusText_ = QStringLiteral(
        "생성할 수 없습니다: 점검 항목을 먼저 해결하세요.");
    pushUi();
    return true;
  }
  const QString given = normalizePath(folderUrlOrPath);
  if (given.isEmpty() && !hasSaveDir_) {
    needFolder_ = true;
    pushUi();
    return false;
  }
  if (!given.isEmpty()) {
    saveDir_ = given;
    hasSaveDir_ = true;
    settings_.setValue(QLatin1String(kGenSaveKey), saveDir_);
    settings_.sync();
  }
  QStringList files;
  QString error;
  if (!apb_demux::writeOutputs(result_, saveDir_, files, error)) {
    statusText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QDir::toNativeSeparators(saveDir_), error,
        QStringLiteral("폴더 권한과 파일이 열려 있지 않은지 확인하세요."));
    pushUi();
    return true;
  }
  statusText_ = QString("저장했습니다: %1 (%2개 파일: global_define.vh + "
                        "apb_demux_top.v + SubTop %3개)")
                    .arg(QDir::toNativeSeparators(saveDir_))
                    .arg(files.size()).arg(result_.modules.size());
  pushUi();
  return true;
}

void ApbDemuxAppController::setSaveDir(const QString& folderUrlOrPath) {
  const QString path = normalizePath(folderUrlOrPath);
  if (path.isEmpty()) { return; }
  saveDir_ = path;
  hasSaveDir_ = true;
  settings_.setValue(QLatin1String(kGenSaveKey), saveDir_);
  settings_.sync();
  statusText_ = QStringLiteral("저장 폴더를 기억했습니다: ") +
                QDir::toNativeSeparators(saveDir_);
  pushUi();
}

void ApbDemuxAppController::selectChip(const QString& subTop) {
  activeSubTop_ = subTop;
  filterSubTop_ = subTop;
  selectedRow_ = -1;
  renderDiagram();
  pushUi();
}

void ApbDemuxAppController::toggleRow(int index) {
  if (index < 0 || index >= result_.rows.size()) { return; }
  if (selectedRow_ == index) {
    selectedRow_ = -1;
    renderDiagram();
    pushUi();
    return;
  }
  selectedRow_ = index;
  const bool keepActive = !activeSubTop_.isEmpty() &&
      (activeSubTop_ == apb_demux::topDiagramKey() ||
       result_.groups.value(activeSubTop_).contains(index));
  if (keepActive) {
    renderDiagram();
    pushUi();
    return;
  }
  const apb_demux::Row& row = result_.rows.at(index);
  if (!row.targets.isEmpty()) { activeSubTop_ = row.targets.first(); }
  if (row.targets.isEmpty() && !result_.subTops.isEmpty()) {
    activeSubTop_ = result_.subTops.first();
  }
  if (row.targets.isEmpty() && result_.subTops.isEmpty()) {
    activeSubTop_.clear();
  }
  filterSubTop_ = activeSubTop_;
  renderDiagram();
  pushUi();
}

void ApbDemuxAppController::copyDiagramSvg() {
  if (diagramSvg_.isEmpty()) { return; }
  QClipboard* board = QGuiApplication::clipboard();
  if (board == nullptr) { return; }
  QMimeData* mime = new QMimeData();
  mime->setData(QStringLiteral("image/svg+xml"), diagramSvg_.toUtf8());
  mime->setText(diagramSvg_);
  board->setMimeData(mime);
  statusText_ = QStringLiteral(
      "연결도 SVG를 클립보드에 복사했습니다. PPT에서 붙여넣기(Ctrl+V) 후 "
      "[도형으로 변환]을 누르세요.");
  pushUi();
}
