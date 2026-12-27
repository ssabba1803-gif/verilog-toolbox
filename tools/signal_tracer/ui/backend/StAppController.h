#pragma once
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantMap>
#include <vector>
#include "backend/HierAppController.h"
#include "adapter/GraphFromHierarchy.h"
#include "tracer/SignalTracer.h"

// 8번째 도구 Signal Tracer의 QML 컨트롤러. 컨텍스트 이름은 signalTracer.
class StAppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
 public:
  explicit StAppController(HierAppController* hier = nullptr,
                           QObject* parent = nullptr);
  QVariantMap ui() const { return ui_; }

  Q_INVOKABLE void useHierarchyCache();
  Q_INVOKABLE void autoUseHierarchyCache();
  Q_INVOKABLE void openFolder(const QString& pathOrUrl);
  Q_INVOKABLE void setQuery(const QString& text);
  Q_INVOKABLE void trace(const QString& signal);
  Q_INVOKABLE void copySvg();
  Q_INVOKABLE void copyPng();
  Q_INVOKABLE void savePptx(const QString& pathOrUrl);

 signals:
  void uiChanged();

 private:
  QString normalizePath(const QString& pathOrUrl) const;
  void adoptGraph(sig::DesignGraph g, bool fromHier, const QString& source);
  void refreshSuggestions();
  void buildPreview();
  void writePreview();
  void failSettings(const QString& where, const QString& cause,
                    const QString& solve);
  QVariantList buildRows() const;
  QString signalText() const;
  QString pptxSuggestedUrl() const;
  void pushUi();

  HierAppController* hier_ = nullptr;
  sig::DesignGraph graph_;
  sig::TraceResult trac_;
  QString sourceText_;
  QString query_;
  QStringList signalList_;
  QStringList suggestions_;
  QString svgText_;
  QString previewUrl_;
  QString lastPreviewPath_;
  QString statusText_;
  QString errorText_;
  QString savedNote_;
  bool hasGraph_ = false;
  bool usingHier_ = false;
  bool hasTrace_ = false;
  int graphSerial_ = -1;
  int previewSerial_ = 0;
  QVariantMap ui_;
};
