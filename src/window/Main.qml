import QtQuick
import HardGame

Window {
    id: root;
    width: 720;
    height: 1280;
    minimumHeight: 720;
    minimumWidth: 1280;
    visible: true;
    title: cfgSystem.appName + "v" +  cfgSystem.appVersion;
    color: "#696969";

    Component.onCompleted: {
        cfgManager.readConfig(EnumList.User);
        changePage(EnumList.Welcome);
    }

    Loader {
        id: pageLoader;
        anchors.fill: parent;
    }

    Connections{
        id: pageConnections;
        target: pageLoader.item;
        function onRequestChangePage(type){
            changePage(type);
        }
    }

    function changePage(windowType) {
        if(windowType === EnumList.currentWindow) return;
        if(windowType === EnumList.uninit) return;

        switch(windowType){
        case EnumList.Last:
            changePage(lastWindow);
            return;
        case EnumList.Welcome:
            pageLoader.source="WelcomePage.qml";
            break;
        case EnumList.Setting:
            cfgManager.readConfig(EnumList.User);
            pageLoader.source="SettingPage.qml";
            break;
        case EnumList.Archive:
            pageLoader.source="ArchivePage.qml";
            break;
        case EnumList.Game:
            pageLoader.source="GamePage.qml";
            break;
        case EnumList.Status:
            pageLoader.source="StatusPage.qml";
            break;
        case EnumList.Inventory:
            pageLoader.source="InventoryPage.qml";
            break;
        case EnumList.Skill:
            pageLoader.source="SkillPage.qml";
            break;
        case EnumList.Battle:
            pageLoader.source="BattlePage.qml";
            break;
        case EnumList.Pause:
            pageLoader.source="PausePage.qml";
            break;
        }

        WindowManager.lastWindow = WindowManager.currentWindow;
        WindowManager.currentWindow = windowType;
    }
}
