import QtQuick

// 도구 화면 지연 로더. 한 번 연 도구는 계속 살려 두어(visible 토글) 탭을
// 오가도 입력·미리보기·검증 상태가 그대로 남는다.
Item {
  id: host
  clip: true
  property var tools: []
  property int currentIndex: 0

  Repeater {
    model: host.tools
    delegate: Item {
      id: slot
      anchors.fill: parent
      visible: index === host.currentIndex
      property bool everShown: index === host.currentIndex

      onVisibleChanged: {
        if (visible) { slot.everShown = true }
      }
      Loader {
        id: loader
        anchors.fill: parent
        active: slot.everShown
        asynchronous: true
        source: modelData.qmlUrl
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
              + "\nQML 모듈(VpeUi/ApbUi/TopUi)이 포함된 빌드인지 확인하세요"
      }
    }
  }
}
