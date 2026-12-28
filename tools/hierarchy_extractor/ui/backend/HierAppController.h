#pragma once
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantMap>
#include <set>
#include <string>
#include <vector>
#include "RecentFilesStore.h"
#include "api/FolderSyntaxCheck.h"
#include "api/HierarchyExtractor.h"
#include "types/ResultTypes.h"
#include "types/ScanConfig.h"
namespace hierui { class HierLoadBridge; class HierTreeModel; }

// 7번째 도구 Hierarchy Extractor의 QML 컨트롤러. 컨텍스트 이름은 hierExtractor.
class HierAppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
  Q_PROPERTY(QVariantMap load READ load NOTIFY loadChanged)
 public:
  explicit HierAppController(QObject* parent = nullptr);
  QVariantMap ui() const { return ui_; }
  QVariantMap load() const;
  // Signal Tracer 공유 캐시 접근자(재파싱 없이 결과를 넘긴다).
  bool hasResult() const { return result_.ok; }
  const hv::HierarchyResult& lastResult() const { return result_; }
  int cacheSerial() const { return cacheSerial_; }
  bool isLoading() const;
  const hv::ScanConfig& lastConfig() const { return cfg_; }
  // Signal Tracer가 먼저 연 같은 폴더의 결과를 재파싱 없이 물려받는다.
  void adoptSharedResult(const hv::HierarchyResult& r,
                         const hv::ScanConfig& cfg);
  Q_INVOKABLE void openFolder(const QString& pathOrUrl);
  Q_INVOKABLE void openFilelist(const QString& pathOrUrl);
  Q_INVOKABLE void openFiles(const QStringList& paths);
  Q_INVOKABLE void openRecent(const QString& pathOrUrl);
  Q_INVOKABLE void selectTop(const QString& top);
  Q_INVOKABLE void applyOptions(const QString& excludes,
                                const QString& defines);
  Q_INVOKABLE void setDisplayDepth(int depth);
  Q_INVOKABLE void toggleTreeNode(const QString& path);
  Q_INVOKABLE void setTreeSearch(const QString& text);
  Q_INVOKABLE void cancelLoad();
  Q_INVOKABLE void saveExcel(const QString& pathOrUrl);
  Q_INVOKABLE void saveTreeTxt(const QString& pathOrUrl);
  Q_INVOKABLE void saveUsedF(const QString& pathOrUrl);
  Q_INVOKABLE void saveSyntaxTxt(const QString& pathOrUrl);
 signals:
  void uiChanged();
  void loadChanged();
 private:
  QString normalizePath(const QString& pathOrUrl) const;
  void extract();
  void applyResult();
  void finishLoad(bool cancelled);
  void resetTreeState();
  void applyOptionsToConfig(const QString& excludes,
                            const QString& defines);
  void pushUi();
  bool writeText(const QString& path, const QString& text,
                 const QString& what);
  QVariantList diagItems() const;
  QVariantList treeRows(int& shown, int& matches) const;
  QStringList depthOptions() const; QStringList summaryLines() const;
  QStringList unconnectedRows() const;
  QString syntaxSummary() const;
  QVariantList topItems() const;
  QString suggestedUrl(const QString& suffix) const;
  hv::ScanConfig cfg_;
  hv::HierarchyResult result_;
  hv::SyntaxReport syntax_;
  toolbox::RecentFilesStore recent_{QStringLiteral("hierarchy_extractor")};
  std::set<std::string> expanded_;
  QString search_;
  int depthLimit_ = -1;  // -1 = 전체, >= 1 = 깊이 <= N
  QString inputPath_;
  QString inputLabel_;
  QString statusText_;
  QString errorText_;
  QString excludeText_;
  QString definesText_;
  QString savedNote_;
  bool hasInput_ = false;
  bool hasSyntax_ = false;
  int cacheSerial_ = 0;
  QVariantMap ui_;
  hierui::HierLoadBridge* load_ = nullptr;
  hierui::HierTreeModel* treeModel_ = nullptr;
};
