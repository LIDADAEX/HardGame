import QtQuick 2.15
import QtQuick.Controls
import QtQuick.Layouts
import HardGame

Item {
    ScrollView{
        id:scroll;
        anchors.fill:parent;
        clip:true;

        ColumnLayout{
            id:rootLayout;
            width:scroll.availableWidth;
            spacing:20;

            MainText{
                Layout.fillWidth:true;
                text:"字体设置";
            }

            GridLayout{
                id:grid;
                Layout.fillWidth:true;
                uniformCellHeights:true;
                uniformCellWidths:true;
                columns:2;

                MainText{
                    Layout.fillWidth:true;
                    text:"字体列表：";
                }

                MainText{
                    Layout.fillWidth:true;
                    text:cfgUser.fontFamilies.join('，');
                    wrapMode:Text.WordWrap;
                }

                MainText{
                    Layout.fillWidth:true;
                    text:"字体修改：";
                }

                RowLayout{
                    Layout.fillWidth:true;

                    MainFontComboBox{
                        Layout.fillWidth:true;
                        id:fontComboBox;
                    }

                    MainButton{
                        Layout.fillWidth:true;
                        text:"添加字体";

                        onClicked:{
                            if(cfgUser.fontFamilies.includes(fontComboBox.currentText)) return;
                            cfgUser.fontFamilies.push(fontComboBox.currentText);
                        }
                    }

                    MainButton{
                        Layout.fillWidth:true;
                        text:"重置字体";

                        onClicked:{
                            cfgUser.fontFamilies.length = 0;
                        }
                    }
                }

                MainText{
                    Layout.fillWidth:true;
                    text:"字体字号：";
                }

                MainSpinBox{
                    editable: true;
                    from: 2;
                    to: 120;

                    value: cfgUser.fontSize;

                    onValueModified: {
                        cfgUser.fontSize = value;
                    }
                }

                MainText{
                    Layout.fillWidth:true;
                    text:"字体粗细：";
                }

                MainSpinBox{
                    editable: true;
                    from: 100;
                    to: 1000;

                    value: cfgUser.fontWeight;

                    onValueModified: {
                        cfgUser.fontWeight = value;
                    }
                }

                MainText{
                    Layout.fillWidth:true;
                    text:"行距宽度：";
                }

                MainSpinBox{
                    editable: true;
                    from: 20;
                    to: 1000;

                    value: cfgUser.lineHeight * 100.0;

                    onValueModified: {
                        cfgUser.lineHeight = value / 100.0;
                    }
                }

                MainText{
                    Layout.fillWidth:true;
                    text:"样式切换：";
                }

                MainButton{
                    checkable: true;
                    text: checked ? "暗夜" : "明亮";
                    checked: cfgUser.isDark;
                    onClicked: {
                        cfgUser.isDark = checked;
                    }
                }
            }
        }
    }
}
