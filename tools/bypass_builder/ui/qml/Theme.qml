pragma Singleton
import QtQuick

QtObject {
  readonly property color bg: "#0B0B0D"
  readonly property color panel: "#14FFFFFF"
  readonly property color panelStrong: "#26FFFFFF"
  readonly property color borderTop: "#55FFFFFF"
  readonly property color borderMid: "#18FFFFFF"
  readonly property color accent: "#E03E63"
  readonly property color accentStrong: "#A50034"
  readonly property color accentTint: "#2A1119"
  readonly property color accentDark: "#FFFFFF"
  readonly property color textMain: "#FFFFFF"
  readonly property color textBody: "#C9C9CF"
  readonly property color textDim: "#8A8A93"
  readonly property color warn: "#FFD24A"
  readonly property color danger: "#EF4444"
  readonly property color success: "#2DD4BF"
  readonly property color ruleDirect: "#E03E63"
  readonly property color rulePready: "#5AC8FA"
  readonly property color ruleZero: "#8A8A93"
  readonly property color ruleConst: "#FFD24A"
  readonly property int radius: 16
  readonly property int pill: 999
  readonly property string mono:
      Qt.platform.os === "windows" ? "Consolas" : "Monospace"
}
