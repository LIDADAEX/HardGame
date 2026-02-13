import QtQuick 2.15
import QtQuick.Controls

ComboBox{
    id:fontBox;
    model:Qt.fontFamilies();

    // 自定义下拉列表的每一项;
    delegate:ItemDelegate{
        width:fontBox.width;
        contentItem:Text{
            text:modelData; // 字体名称;
            font.family:modelData; // 让文字直接以该字体显示;
            font.pixelSize:16;
            color:cfgUser.isDark?"#efefef":"#1a1a1a";
            verticalAlignment:Text.AlignVCenter;
        }
        background:Rectangle{
            color:highlighted?(cfgUser.isDark?"#4a0a4a":"#f0f0f0"):"transparent";
        }
    }
}
