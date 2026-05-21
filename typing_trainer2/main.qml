import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15

Window {
    id: mainWindow
    visible: true
    width: 800
    height: 700
    
    property string currentTheme: "light"
    property string currentLanguage: "ru"
    property var localeData: ({
        "ru": {
            "app_title": "Тренажер печати",
            "button_press_start": "Начать тренировку",
            "button_statistics": "Статистика",
            "button_exit": "Выход",
            "button_back": "Назад",
            "button_new_text": "Новый текст",
            "statistics_title": "Статистика",
            "statistics_avg_speed": "Средняя скорость:",
            "statistics_best_speed": "Лучшая скорость:",
            "statistics_app_launches": "Запусков приложения:",
            "statistics_completed_trainings": "Завершено тренировок:",
            "statistics_auto_save": "Данные сохраняются автоматически",
            "trainer_title": "Начнем тренировку",
            "trainer_placeholder": "Печатайте здесь...",
            "trainer_hint": "Кликните для фокуса | Зеленый: введено | Жирный черный: текущий | Черный: не введено | _ = пробел",
            "trainer_complete": "Отлично! Завершено!",
            "language_russian": "Русский",
            "language_english": "Английский",
            "training_texts": ["привет мир как дела", "быстрая коричневая лиса", "программирование это весело"]
        },
        "en": {
            "app_title": "Typing Trainer",
            "button_press_start": "Press Start",
            "button_statistics": "Statistics",
            "button_exit": "Exit",
            "button_back": "Back",
            "button_new_text": "New Text",
            "statistics_title": "Statistics",
            "statistics_avg_speed": "Average Speed:",
            "statistics_best_speed": "Best Speed:",
            "statistics_app_launches": "App Launches:",
            "statistics_completed_trainings": "Completed Trainings:",
            "statistics_auto_save": "Data is automatically saved",
            "trainer_title": "Let's start training",
            "trainer_placeholder": "Type here...",
            "trainer_hint": "Click to focus | Green: typed | Bold black: current | Black: not typed | _ = space",
            "trainer_complete": "Great job! Complete!",
            "language_russian": "Russian",
            "language_english": "English",
            "training_texts": ["hello world how are you", "the quick brown fox jumps", "programming is fun and exciting"]
        }
    })
    
    // Статистика
    property int totalSessions: 0
    property int totalTrainings: 0
    property int totalCharsTyped: 0
    property int totalTimeSeconds: 0
    property int bestSpeed: 0
    property double averageSpeed: 0.0
    
    property string dataFilePath: Qt.resolvedUrl(".").toString().replace("file:///", "") + "typing_trainer_data.json"
    
    property string lightGradientStart: "#FFFFFF"
    property string lightGradientEnd: "#FFE4E1"
    property string lightRectangleColor: "#FFE4E1"
    property string lightTextColor: "#2D3436"
    property string lightButtonColor: "#FFF0F5"
    property string lightButtonPressedColor: "#FAF0E6"
    property string lightBorderColor: "#333333"
    
    property string darkGradientStart: "#16213e"
    property string darkGradientEnd: "#1a1a2e"
    property string darkRectangleColor: "#0f3460"
    property string darkTextColor: "#e94560"
    property string darkButtonColor: "#16213e"
    property string darkButtonPressedColor: "#0f3460"
    property string darkBorderColor: "#e94560"
    
    function getText(key) {
        if (localeData[currentLanguage] && localeData[currentLanguage][key]) {
            return localeData[currentLanguage][key]
        }
        return key
    }
    
    function changeLanguage(lang) {
        currentLanguage = lang
        updateUITexts()
        if (trainerLoader.item) {
            trainerLoader.item.updateUITexts(currentLanguage, localeData)
            trainerLoader.item.generateRandomTextFromLocale()
        }
    }
    
    function updateUITexts() {
        titleText.text = getText("app_title")
        startButton.text = getText("button_press_start")
        statisticsButton.text = getText("button_statistics")
        exitButton.text = getText("button_exit")
        backToMenuButton.text = getText("button_back")
        statisticsTitle.text = getText("statistics_title")
        avgSpeedLabel.text = getText("statistics_avg_speed")
        bestSpeedLabel.text = getText("statistics_best_speed")
        totalSessionsLabel.text = getText("statistics_app_launches")
        totalTrainingsLabel.text = getText("statistics_completed_trainings")
        autoSaveLabel.text = getText("statistics_auto_save")
        
        if (currentLanguage === "en") {
            languageSwitch.text = getText("language_russian")
        } else {
            languageSwitch.text = getText("language_english")
        }
    }
    
    function getGradientStart() { return currentTheme === "light" ? lightGradientStart : darkGradientStart }
    function getGradientEnd() { return currentTheme === "light" ? lightGradientEnd : darkGradientEnd }
    function getRectangleColor() { return currentTheme === "light" ? lightRectangleColor : darkRectangleColor }
    function getTextColor() { return currentTheme === "light" ? lightTextColor : darkTextColor }
    function getButtonColor() { return currentTheme === "light" ? lightButtonColor : darkButtonColor }
    function getButtonPressedColor() { return currentTheme === "light" ? lightButtonPressedColor : darkButtonPressedColor }
    function getBorderColor() { return currentTheme === "light" ? lightBorderColor : darkBorderColor }
    
    function updateColors() {
        rectangle1.color = getRectangleColor()
        rectangle1.border.color = getBorderColor()
        titleText.color = getTextColor()
        
        startButton.background.border.color = getBorderColor()
        statisticsButton.background.border.color = getBorderColor()
        exitButton.background.border.color = getBorderColor()
        backToMenuButton.background.border.color = getBorderColor()
        themeSwitch.background.border.color = getBorderColor()
        languageSwitch.background.border.color = getBorderColor()
        
        startButton.contentItem.color = getTextColor()
        statisticsButton.contentItem.color = getTextColor()
        exitButton.contentItem.color = getTextColor()
        backToMenuButton.contentItem.color = getTextColor()
        themeSwitch.contentItem.color = getTextColor()
        languageSwitch.contentItem.color = getTextColor()
        
        statisticsTitle.color = getTextColor()
        avgSpeedLabel.color = getTextColor()
        avgSpeedValue.color = getTextColor()
        bestSpeedLabel.color = getTextColor()
        bestSpeedValue.color = getTextColor()
        totalSessionsLabel.color = getTextColor()
        totalSessionsValue.color = getTextColor()
        totalTrainingsLabel.color = getTextColor()
        totalTrainingsValue.color = getTextColor()
        autoSaveLabel.color = getTextColor()
        
        gradientStop1.color = getGradientStart()
        gradientStop2.color = getGradientEnd()
    }
    
    function updateStatisticsDisplay() {
        avgSpeedValue.text = Math.round(averageSpeed) + " CPM"
        totalSessionsValue.text = totalSessions
        totalTrainingsValue.text = totalTrainings
        bestSpeedValue.text = bestSpeed + " CPM"
    }
    
    function loadAllData() {
        totalSessions = 1
        totalTrainings = 0
        totalCharsTyped = 0
        totalTimeSeconds = 0
        bestSpeed = 0
        averageSpeed = 0
        updateColors()
        updateStatisticsDisplay()
        updateUITexts()
    }
    
    function updateStatisticsFromTrainer(charsTyped, speed, timeSeconds) {
        totalTrainings++
        totalCharsTyped += charsTyped
        totalTimeSeconds += timeSeconds
        if (speed > bestSpeed) bestSpeed = speed
        var totalMinutes = totalTimeSeconds / 60.0
        if (totalMinutes > 0) averageSpeed = totalCharsTyped / totalMinutes
        updateStatisticsDisplay()
    }
    
    function changeTheme(themeName) {
        currentTheme = themeName
        updateColors()
    }
    
    Component.onCompleted: { 
        loadAllData()
    }
    
    Rectangle {
        id: backgroundRect
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { id: gradientStop1; position: 0.0; color: getGradientStart() }
            GradientStop { id: gradientStop2; position: 1.0; color: getGradientEnd() }
        }
    }
    
    Item {
        id: mainMenu
        anchors.fill: parent
        visible: true
        
        Rectangle {
            id: rectangle1
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 150
            color: getRectangleColor()
            border.color: getBorderColor()
            border.width: 1
            radius: 0
            
            Text {
                id: titleText
                anchors.centerIn: parent
                text: "Typing Trainer"
                font.pixelSize: 32
                font.bold: true
                color: getTextColor()
            }
        }
        
        Column {
            anchors.centerIn: parent
            spacing: 20
            
            Button {
                id: startButton
                width: 400
                height: 100
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Press Start"
                contentItem: Text {
                    text: startButton.text
                    font.pixelSize: 20
                    color: getTextColor()
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    color: startButton.pressed ? getButtonPressedColor() : getButtonColor()
                    radius: 8
                    border.color: getBorderColor()
                    border.width: 1
                }
                onClicked: {
                    mainMenu.visible = false
                    trainerArea.visible = true
                    if (!trainerLoader.item) trainerLoader.active = true
                    if (trainerLoader.item) {
                        trainerLoader.item.updateTheme(currentTheme)
                        trainerLoader.item.updateUITexts(currentLanguage, localeData)
                        trainerLoader.item.generateRandomTextFromLocale()
                        trainerLoader.item.inputField.forceActiveFocus()
                    }
                }
            }
            
            Button {
                id: statisticsButton
                width: 400
                height: 100
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Statistics"
                contentItem: Text {
                    text: statisticsButton.text
                    font.pixelSize: 20
                    color: getTextColor()
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    color: statisticsButton.pressed ? getButtonPressedColor() : getButtonColor()
                    radius: 8
                    border.color: getBorderColor()
                    border.width: 1
                }
                onClicked: {
                    mainMenu.visible = false
                    statisticsArea.visible = true
                    updateStatisticsDisplay()
                }
            }
        }
        
        Button {
            id: themeSwitch
            width: 100
            height: 40
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.bottomMargin: 20
            anchors.leftMargin: 20
            text: currentTheme === "light" ? "Dark" : "Light"
            contentItem: Text {
                text: themeSwitch.text
                font.pixelSize: 14
                color: getTextColor()
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
            background: Rectangle {
                color: themeSwitch.pressed ? getButtonPressedColor() : getButtonColor()
                border.color: getBorderColor()
                border.width: 1
                radius: 5
            }
            onClicked: changeTheme(currentTheme === "light" ? "dark" : "light")
        }
        
        Button {
            id: languageSwitch
            width: 120
            height: 40
            anchors.bottom: parent.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottomMargin: 20
            text: "Русский"
            contentItem: Text {
                text: languageSwitch.text
                font.pixelSize: 14
                color: getTextColor()
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
            background: Rectangle {
                color: languageSwitch.pressed ? getButtonPressedColor() : getButtonColor()
                border.color: getBorderColor()
                border.width: 1
                radius: 5
            }
            onClicked: {
                if (currentLanguage === "en") {
                    changeLanguage("ru")
                } else {
                    changeLanguage("en")
                }
            }
        }
        
        Button {
            id: exitButton
            width: 100
            height: 40
            anchors.bottom: parent.bottom
            anchors.right: parent.right
            anchors.bottomMargin: 20
            anchors.rightMargin: 20
            text: "Exit"
            contentItem: Text {
                text: exitButton.text
                font.pixelSize: 14
                color: getTextColor()
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
            background: Rectangle {
                color: exitButton.pressed ? getButtonPressedColor() : getButtonColor()
                border.color: getBorderColor()
                border.width: 1
                radius: 5
            }
            onClicked: Qt.quit()
        }
    }
    
    Item {
        id: statisticsArea
        anchors.fill: parent
        visible: false
        
        Column {
            anchors.centerIn: parent
            spacing: 25
            width: 400
            
            Text {
                id: statisticsTitle
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Statistics"
                font.pixelSize: 32
                font.bold: true
                color: getTextColor()
            }
            
            Rectangle {
                width: parent.width
                height: 2
                anchors.horizontalCenter: parent.horizontalCenter
                color: getBorderColor()
                opacity: 0.5
            }
            
            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: 20
                Text { id: avgSpeedLabel; text: "Average Speed:"; font.pixelSize: 18; color: getTextColor() }
                Text { id: avgSpeedValue; text: "0 CPM"; font.pixelSize: 18; font.bold: true; color: getTextColor() }
            }
            
            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: 20
                Text { id: bestSpeedLabel; text: "Best Speed:"; font.pixelSize: 18; color: getTextColor() }
                Text { id: bestSpeedValue; text: "0 CPM"; font.pixelSize: 18; font.bold: true; color: getTextColor() }
            }
            
            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: 20
                Text { id: totalSessionsLabel; text: "App Launches:"; font.pixelSize: 18; color: getTextColor() }
                Text { id: totalSessionsValue; text: "0"; font.pixelSize: 18; font.bold: true; color: getTextColor() }
            }
            
            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: 20
                Text { id: totalTrainingsLabel; text: "Completed Trainings:"; font.pixelSize: 18; color: getTextColor() }
                Text { id: totalTrainingsValue; text: "0"; font.pixelSize: 18; font.bold: true; color: getTextColor() }
            }
            
            Rectangle {
                width: parent.width
                height: 1
                anchors.horizontalCenter: parent.horizontalCenter
                color: getBorderColor()
                opacity: 0.3
            }
            
            Text {
                id: autoSaveLabel
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Data is automatically saved"
                font.pixelSize: 12
                color: getTextColor()
                opacity: 0.6
            }
        }
        
        Button {
            id: backToMenuButton
            width: 200
            height: 50
            anchors.bottom: parent.bottom
            anchors.right: parent.right
            anchors.bottomMargin: 20
            anchors.rightMargin: 20
            text: "Back to Main Menu"
            contentItem: Text {
                text: backToMenuButton.text
                font.pixelSize: 14
                color: backToMenuButton.pressed ? "white" : getTextColor()
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
            background: Rectangle {
                color: backToMenuButton.pressed ? getButtonPressedColor() : getButtonColor()
                border.color: getBorderColor()
                border.width: 1
                radius: 5
            }
            onClicked: {
                statisticsArea.visible = false
                mainMenu.visible = true
            }
        }
    }
    
    Item {
        id: trainerArea
        anchors.fill: parent
        visible: false
        
        Loader {
            id: trainerLoader
            anchors.fill: parent
            active: false
            source: "TypingTrainer.qml"
            
            onLoaded: {
                item.backClicked.connect(function() {
                    trainerArea.visible = false
                    mainMenu.visible = true
                })
                item.mainWindowRef = mainWindow
                item.updateTheme(currentTheme)
                item.updateUITexts(currentLanguage, localeData)
                item.generateRandomTextFromLocale()
                item.inputField.forceActiveFocus()
            }
        }
    }
}