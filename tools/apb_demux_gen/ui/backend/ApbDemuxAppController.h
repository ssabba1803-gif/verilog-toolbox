#pragma once
#include <QObject>
#include <QSettings>
#include <QString>
#include <QVariantMap>
#include "types/DemuxTypes.h"

// APB Demux Gen(QML 컨텍스트 이름 apbDemux) 컨트롤러.
// Excel 주소 맵 -> apb_demux_<SubTop>.v + global_define.vh 생성/저장.
class ApbDemuxAppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
 public:
  explicit ApbDemuxAppController(QObject* parent = nullptr);
  QVariantMap ui() const { return ui_; }

  Q_INVOKABLE void openFile(const QString& pathOrUrl);
  Q_INVOKABLE void refresh();
  Q_INVOKABLE void saveTemplate(const QString& pathOrUrl);
  Q_INVOKABLE bool generate(const QString& folderUrlOrPath);
  Q_INVOKABLE void setSaveDir(const QString& folderUrlOrPath);
  Q_INVOKABLE void selectChip(const QString& subTop);
  Q_INVOKABLE void toggleRow(int index);
  Q_INVOKABLE void copyDiagramSvg();

 signals:
  void uiChanged();

 private:
  QString normalizePath(const QString& pathOrUrl) const;
  QString templateSuggestedUrl() const;
  void loadFile(const QString& path);
  void renderDiagram();
  void pushUi();
  QVariantMap rowToVariant(int i) const;
  QString shortenPath(const QString& path) const;

  apb_demux::DemuxResult result_;
  QSettings settings_;
  QString inputPath_;
  QString fileName_;
  QString saveDir_;
  bool hasSaveDir_ = false;
  QString activeSubTop_;
  QString filterSubTop_;
  int selectedRow_ = -1;
  bool hasFile_ = false;
  bool needFolder_ = false;
  QString statusText_;
  QString fileErrorText_;
  QString diagramSvg_;
  QString diagramUrl_;
  QString diagramFile_;
  int diagramSerial_ = 0;
  QVariantMap ui_;
};
