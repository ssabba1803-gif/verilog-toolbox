import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 클럭·리셋 이름 입력용 모노스페이스 입력칸.
TextField {
  property string fallbackText: ""
  Layout.preferredWidth: 140
  Layout.preferredHeight: 32
  placeholderText: fallbackText
  placeholderTextColor: Theme.textDim
  color: Theme.textMain
  font.family: Theme.mono
  font.pixelSize: 12
  background: Rectangle {
    radius: 8
    color: "#12FFFFFF"
    border.width: 1
    border.color: "#30FFFFFF"
  }
}
