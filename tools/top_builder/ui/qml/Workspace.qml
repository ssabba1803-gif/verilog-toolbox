import QtQuick
import QtQuick.Layouts

RowLayout {
  id: space
  property string codeText: ""
  property bool codeReady: false
  signal saveRequested()
  signal svgRequested()
  signal stubRequested()
  signal constraintRequested()

  spacing: 14

  FileList {
    Layout.fillWidth: true
    Layout.fillHeight: true
    Layout.preferredWidth: 460
  }
  CodeView {
    Layout.fillWidth: true
    Layout.fillHeight: true
    Layout.preferredWidth: 580
    codeText: space.codeText
    codeReady: space.codeReady
    onSaveRequested: space.saveRequested()
    onSvgRequested: space.svgRequested()
    onStubRequested: space.stubRequested()
    onConstraintRequested: space.constraintRequested()
  }
}
