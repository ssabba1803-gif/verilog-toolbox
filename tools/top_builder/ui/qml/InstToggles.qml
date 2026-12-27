import QtQuick
import QtQuick.Layouts

// 모듈 한 줄의 토글: 포트별 자동 번호(_0,_1) · 공통 clk·rst 공유 · Bypass.
RowLayout {
  id: toggles
  property string fileName: ""
  property bool autoNumber: false
  property bool shareClockReset: true
  property bool bypass: false

  spacing: 6
  InstChip {
    text: "포트별 자동 번호(_0,_1)"
    checked: toggles.autoNumber
    onToggled: function (v) {
      topBuilder.setNetAutoNumber(toggles.fileName, v)
    }
  }
  InstChip {
    text: "공통 clk·rst 공유"
    checked: toggles.shareClockReset
    onToggled: function (v) {
      topBuilder.setShareClockReset(toggles.fileName, v)
    }
  }
  InstChip {
    text: "Bypass"
    checked: toggles.bypass
    onToggled: function (v) {
      topBuilder.setBypass(toggles.fileName, v)
    }
  }
}
