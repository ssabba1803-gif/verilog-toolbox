#pragma once
#include <QObject>

// QML 렌더링 없이 백엔드 컨트롤러(API·상태)를 점검하는 Qt Test.
// 구현은 test_backend_vpe_qt / test_backend_vpe_filter_qt /
// test_backend_hier_st_qt 파일에 있다.
class BackendQtTest : public QObject {
  Q_OBJECT
 private slots:
  void vpeControllerState();
  void vpeFolderOutputDir();
  void previewModelSearch();
  void previewFilterAndCounts();
  void previewCheckAndConcat();
  void snippetAroundCheckLine();
  void snippetDecodesCp949Korean();
  void snippetPartialReadEdgeCases();
  void hierDepthState();
  void signalTracerCodePicker();
  void signalTracerPptxTempCleanup();
  void signalTracerPptxKoreanTempPath();
};
