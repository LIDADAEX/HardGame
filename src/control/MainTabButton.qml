import QtQuick 2.15
import QtQuick.Controls

TabButton {
    id:control;

    contentItem: MainText{
        text:control.text;
    }
}
