import QtQuick
import QtQuick.Layouts

// 포트 표 머리글(열 폭은 PortRowCells와 같다).
RowLayout {
  Layout.fillWidth: true
  Layout.leftMargin: 4
  Layout.rightMargin: 6
  spacing: 5

  Item { Layout.preferredWidth: 18; height: 1 }
  Item { Layout.preferredWidth: 14; height: 1 }
  Text { text: "Dir"; color: Theme.textDim; font.pixelSize: 12
         Layout.preferredWidth: 44 }
  Text { text: "Bits"; color: Theme.textDim; font.pixelSize: 12
         Layout.preferredWidth: 44 }
  Text { text: "Signal Name"; color: Theme.textDim; font.pixelSize: 12
         Layout.fillWidth: true; elide: Text.ElideRight }
  Text { text: "Top Net"; color: Theme.textDim; font.pixelSize: 12
         Layout.preferredWidth: 68 }
  Text { text: "Type"; color: Theme.textDim; font.pixelSize: 12
         Layout.preferredWidth: 42 }
  Text { text: "Connected"; color: Theme.textDim; font.pixelSize: 12
         Layout.preferredWidth: 64 }
  Text { text: "점검"; color: Theme.textDim; font.pixelSize: 12
         Layout.preferredWidth: 130 }
  Item { Layout.preferredWidth: 14; height: 1 }
}
