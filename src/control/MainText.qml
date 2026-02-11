import QtQuick 2.15
import HardGame

Text {
    color:cfgUser.isDark?"#ffccff":"#222222";
    font.family: cfgUser.fontFamilies;
    font.pointSize: cfgUser.fontSize;
    font.weight: cfgUser.fontWeight;
    lineHeight: cfgUser.lineHeight;
    horizontalAlignment: Text.AlignHCenter;
    verticalAlignment: Text.AlignVCenter;
}
