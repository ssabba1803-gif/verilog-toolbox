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
  signal editSaveRequested()
  signal verifyReportRequested()

  spacing: 14
  ColumnLayout {
    Layout.fillWidth: true
    Layout.fillHeight: true
    Layout.preferredWidth: 450
    spacing: 12
    FileList {
      Layout.fillWidth: true
      Layout.fillHeight: true
      Layout.preferredHeight: 250
      Layout.minimumHeight: 190
    }
    ConnectionPanel {
      Layout.fillWidth: true
      Layout.fillHeight: true
      Layout.preferredHeight: 360
      Layout.minimumHeight: 150
      onSaveRequested: space.editSaveRequested()
    }
  }
  CodeView {
    Layout.fillWidth: true
    Layout.fillHeight: true
    Layout.preferredWidth: 560
    codeText: space.codeText
    codeReady: space.codeReady
    onSaveRequested: space.saveRequested()
    onSvgRequested: space.svgRequested()
    onStubRequested: space.stubRequested()
    onConstraintRequested: space.constraintRequested()
    onEditSaveRequested: space.editSaveRequested()
    onVerifyReportRequested: space.verifyReportRequested()
  }
}
