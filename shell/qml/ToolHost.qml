import QtQuick

// 도구 화면 지연 로더. 한 번 연 도구는 계속 살려 두어(visible 토글) 탭을
// 오가도 입력·미리보기·검증 상태가 그대로 남는다.
Item {
  id: host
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
        anchors.fill: parent
        active: slot.everShown
        asynchronous: true
        source: modelData.qmlUrl
      }
    }
  }
}
