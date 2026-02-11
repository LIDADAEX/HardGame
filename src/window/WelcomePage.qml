import QtQuick
import QtQuick.Layouts

import HardGame

Item {

    signal requestChangePage(int type);

    ColumnLayout{
        anchors.fill: parent;
        anchors.margins: 20;
        spacing: 15;

        MainText{
            Layout.fillHeight: true;
            Layout.preferredHeight: 10;
            Layout.alignment: Qt.AlignCenter
            text:cfgSystem.appName + "\nversion:" + cfgSystem.appVersion;
        }

        MainButton{
            Layout.alignment: Qt.AlignCenter
            text:"开始游戏"
        }

        MainButton{
            Layout.alignment: Qt.AlignCenter
            text:"继续游戏"
        }

        MainButton{
            Layout.alignment: Qt.AlignCenter
            text:"读取存档"
        }

        MainButton{
            Layout.alignment: Qt.AlignCenter
            text:"游戏设置"
            onClicked: {
                requestChangePage(EnumList.Setting);
            }
        }

        MainButton{
            Layout.alignment: Qt.AlignCenter
            text:"退出游戏"
            onClicked: {
                Qt.quit();
            }
        }
    }
}
