import QtQuick 2.15
import QtQuick.Controls
import HardGame

Button{
    id:control;
    text:"Action";
    // 直接绑定全局配置
    background:Rectangle{
        color:control.pressed?(cfgUser.isDark?"#4a0a4a":"#dcdcdc"):(hovered?"#3a0a3a":(cfgUser.isDark?"#2a0a2a":"#fdfdfd"));
        border.color:cfgUser.isDark?"#ff00ff":"#8b008b";
        border.width:control.visualFocus?3:1;
        radius:2;
    }
    contentItem:MainText{
        text:control.text;
    }
}
