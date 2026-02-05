import QtQuick

Window {
    width: 640;
    height: 480;
    visible: true;
    title: cfgSystem.appName + "v" +  cfgSystem.appVersion;

    Text {
        anchors.centerIn: parent;
        lineHeight: cfgUser.lineHight;
        font{
            family: cfgUser.fontFamilies;
            pointSize: cfgUser.fontSize;
            weight: cfgUser.fontWeight;
        }
        text: qsTr("测试样式\n测试语句！\nABCD&&&&&");
    }
}
