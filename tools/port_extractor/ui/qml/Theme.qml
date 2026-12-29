pragma Singleton
import QtQuick

QtObject {
  readonly property color bg: "#0E0F12"
  readonly property color panel: "#1A1C26"
  readonly property color panelStrong: "#1E202C"
  readonly property color panelHover: "#20222E"
  readonly property color borderTop: "#3B3E56"
  readonly property color borderMid: "#2A2D3D"
  readonly property color borderSoft: "#232634"
  readonly property color accent: "#A78BFA"
  readonly property color accentStrong: "#8B5CF6"
  readonly property color accentHover: "#7C3AED"
  readonly property color accentPressed: "#6D28D9"
  readonly property color accentTint: "#2E2448"
  readonly property color accentDark: "#FFFFFF"
  readonly property color dirInput: "#38BDF8"
  readonly property color dirOutput: "#34D399"
  readonly property color dirInout: "#94A3B8"
  readonly property color textMain: "#F3F4F6"
  readonly property color textBody: "#C6CADA"
  readonly property color textDim: "#9AA0B5"
  readonly property color warn: "#FBBF24"
  readonly property color danger: "#EF4444"
  readonly property color success: "#34D399"
  readonly property int radius: 16
  readonly property int radiusButton: 12
  readonly property int radiusInput: 10
  readonly property int radiusChip: 10
  readonly property int radiusDialog: 14
  readonly property int radiusWindow: 18
  readonly property int pill: 999
  readonly property var dirColor: function (d) {
    if (d === "input") { return dirInput }
    if (d === "output") { return dirOutput }
    if (d === "inout") { return dirInout }
    return textBody
  }
}
