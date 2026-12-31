import QtQuick

// 도구 화면 지연 로더. 한 번 연 도구는 계속 살려 두어(visible 토글) 탭을
// 오가도 입력·미리보기·검증 상태가 그대로 남는다.
// popup 모드에서는 지정한 도구 하나만 열고 대상 경로를 자동으로 불러온다.
Item {
  id: host
  clip: true
  property var tools: []
  property string currentId: ""
  property string autoLoadTool: ""
  property string autoLoadPath: ""
  // 도구 화면(예: Hier Tree의 [Signal Tracer 열기])이 요청한 화면 전환.
  signal navigateRequested(string toolId)

  function openHierPath(path) { hierExtractor.openFolder(path) }
  function autoLoad(toolId, path) {
    if (toolId === "port_extractor") { portExtractor.startPath(path) }
    else if (toolId === "top_builder") { topBuilder.openFolder(path) }
    else if (toolId === "tb_generator") { tbController.openFile(path) }
    else if (toolId === "stub_gen") { stubGen.openFile(path) }
    else if (toolId === "hierarchy_extractor") { openHierPath(path) }
    else if (toolId === "signal_tracer") { signalTracer.openFolder(path) }
  }

  Repeater {
    model: host.tools
    delegate: Item {
      id: slot
      anchors.fill: parent
      visible: modelData.id === host.currentId
      property bool everShown: visible
      property bool didAutoLoad: false
      onVisibleChanged: {
        if (visible) { slot.everShown = true }
      }
      Loader {
        id: loader
        anchors.fill: parent
        active: slot.everShown
        asynchronous: true
        source: modelData.qmlUrl
        onLoaded: {
          if (loader.item && loader.item.navigateRequested) {
            loader.item.navigateRequested.connect(function (id) {
              host.navigateRequested(id)
            })
          }
          if (slot.didAutoLoad) { return }
          if (host.autoLoadPath.length === 0) { return }
          if (modelData.id !== host.autoLoadTool) { return }
          slot.didAutoLoad = true
          host.autoLoad(host.autoLoadTool, host.autoLoadPath)
        }
      }
      // QML 모듈(VpeUi/ApbUi) 플러그인·리소스가 빠진 배포본에서도 빈 화면 대신
      // 어떤 화면을 못 열었는지 보여 준다(Loader에는 errorString이 없다).
      Text {
        anchors.centerIn: parent
        width: parent.width - 64
        visible: loader.status === Loader.Error
        horizontalAlignment: Text.AlignHCenter
        wrapMode: Text.Wrap
        color: Theme.danger
        font.pixelSize: 14
        text: "도구 화면을 불러오지 못했습니다.\n" + modelData.qmlUrl
              + "\nQML 모듈(VpeUi/TopUi/TbUi/StubUi/HierUi/StUi)이 "
              + "포함된 빌드인지 확인하세요"
      }
    }
  }
}
