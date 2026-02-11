import QtQuick
import HardGame

Item {
    signal requestChangePage(int type)

    MainButton{
        anchors.centerIn: parent
        onClicked: {
            requestChangePage(EnumList.Welcome);
        }
    }
}
