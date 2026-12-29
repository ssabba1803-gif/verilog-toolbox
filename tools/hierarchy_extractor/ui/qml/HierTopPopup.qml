import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 안전한 탑 후보 팝업: 검색 입력 + 노이즈 필터 + 높이 제한(≤320) 스크롤 목록.
Popup {
  id: popup
  objectName: "topPopup"
  property var picker: null
  property bool flipUp: false  // 화면 아래쪽이면 위로 펼친다

  x: 0
  y: picker ? (flipUp ? -(implicitHeight + 4) : picker.height + 4) : 0
  width: 360
  implicitHeight: Math.min(body.implicitHeight + 16, 340)
  padding: 8
  modal: false
  focus: true
  closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
  background: Rectangle {
    color: "#F21A1C26"
    radius: 10
    border.width: 1
    border.color: Theme.accent
  }
  ColumnLayout {
    id: body
    anchors.fill: parent
    spacing: 6
    TextField {
      id: search
      Layout.fillWidth: true
      placeholderText: "탑 모듈 검색…"
      placeholderTextColor: "#8A8A93"
      text: popup.picker ? popup.picker.query : ""
      color: Theme.textMain
      font.pixelSize: 12
      onTextEdited: popup.picker.query = search.text
      background: Rectangle {
        color: "#0AFFFFFF"
        radius: 6
        border.width: 1
        border.color: "#30FFFFFF"
      }
    }
    RowLayout {
      Layout.fillWidth: true
      spacing: 2
      CheckBox {
        checked: popup.picker ? popup.picker.filterNoise : true
        onToggled: popup.picker.filterNoise = checked
      }
      Text {
        text: "tb_* · 단독(하위 0) 숨기기"
        color: Theme.textBody
        font.pixelSize: 11
      }
      Item { Layout.fillWidth: true }
      Text {
        text: popup.picker
              ? "후보 " + popup.picker.shown.length + " / "
                + popup.picker.candidates.length : ""
        color: Theme.textDim
        font.pixelSize: 11
      }
    }
    ListView {
      id: list
      objectName: "topPopupList"
      Layout.fillWidth: true
      Layout.preferredHeight: Math.min(contentHeight, 240)
      clip: true
      spacing: 2
      model: popup.picker ? popup.picker.visibleList : []
      ScrollBar.vertical: ScrollBar { policy: ScrollBar.AlwaysOn }
      delegate: HierTopRow {
        width: list.width - 14
        item: modelData
        selected: popup.picker && modelData
                  && modelData.name === popup.picker.current
        onChosen: popup.picker.pick(index)
      }
    }
  }
}
