import QtQuick
import QtQuick.Controls;
import QtQuick.Layouts;
import HardGame

Item {
    signal requestChangePage(int type);

    ColumnLayout{

        id:tabContainer;
        anchors.fill:parent;
        anchors.margins: 4;

        spacing:0;

        // 1. 标签栏 (对应 QTabBar)

        RowLayout{
            MainTabBar{
                id:bar;

                // 具体的标签 (对应 Tab)
                MainTabButton{
                    text:"普通";
                }
                MainTabButton{
                    text:"游戏";
                }
            }

        }


        // 2. 内容区域 (对应 QStackedWidget)
        StackLayout{
            id: content;
            Layout.fillWidth:true;
            Layout.fillHeight:true;
            // 核心：把内容页的索引和标签栏的索引绑定
            currentIndex:bar.currentIndex;

            NormalPage{
                id:normal;
                Layout.fillWidth:true;
                Layout.fillHeight:true;
            }

            GamePage{
                id:game;
                Layout.fillWidth:true;
                Layout.fillHeight:true;
            }
        }

        RowLayout{

            Item{
                Layout.fillWidth: true;
            }

            MainButton{
                text:"确认";
                onClicked: {
                    requestChangePage(EnumList.Welcome);
                }
            }

            MainButton{
                text:"保存";
                onClicked: {
                    cfgManager.writeConfig(EnumList.User);
                }
            }

            MainButton{
                text:"重置";
                onClicked: {
                    cfgManager.initObject(EnumList.User);
                }
            }
        }
    }
}
