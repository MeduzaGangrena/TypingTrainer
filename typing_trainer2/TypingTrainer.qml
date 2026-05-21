import QtQuick 2.15
import QtQuick.Controls 2.15

Rectangle {
    id: typingTrainer
    color: "transparent"
    signal backClicked()
    
    property string targetText: ""
    property int currentIndex: 0
    property string visualText: ""
    
    // Текущая тема (получаем из main.qml)
    property string currentTheme: "light"
    property string currentLanguage: "en"
    property var localeData: ({})
    property var mainWindowRef: null
    
    // Цвета для светлой темы
    property string lightTextColor: "#2D3436"
    property string lightButtonColor: "#FFF0F5"
    property string lightButtonPressedColor: "#FAF0E6"
    property string lightBorderColor: "#333333"
    
    // Цвета для темной темы
    property string darkTextColor: "#e94560"
    property string darkButtonColor: "#16213e"
    property string darkButtonPressedColor: "#0f3460"
    property string darkBorderColor: "#e94560"
    
    function getText(key, defaultValue) {
        if (localeData[currentLanguage] && localeData[currentLanguage][key]) {
            return localeData[currentLanguage][key]
        }
        return defaultValue || key
    }
    
    function updateUITexts(lang, locale) {
        currentLanguage = lang
        localeData = locale
        if (localeData[currentLanguage]) {
            titleText.text = getText("trainer_title", "Let's start training")
            inputField.placeholderText = getText("trainer_placeholder", "Type here...")
            hintText.text = getText("trainer_hint", "Click to focus | Green: typed | Bold black: current | Black: not typed | _ = space")
            newTextButton.text = getText("button_new_text", "New Text")
            backButton.text = getText("button_back", "Back to Main Menu")
            if (targetTextArea.text === "<font color=\"#199423\"><b>Отлично! Завершено!</b></font>" ||
                targetTextArea.text === "<font color=\"#199423\"><b>Great job! Complete!</b></font>") {
                targetTextArea.text = "<font color=\"#199423\"><b>" + getText("trainer_complete", "Great job! Complete!") + "</b></font>"
            }
        }
    }
    
    function generateRandomTextFromLocale() {
        var texts = []
        if (localeData[currentLanguage] && localeData[currentLanguage].training_texts) {
            texts = localeData[currentLanguage].training_texts
        }
        
        if (texts.length > 0) {
            var randomIndex = Math.floor(Math.random() * texts.length)
            var selectedText = texts[randomIndex]
            
            // Преобразуем выбранный текст в формат для тренажера
            var words = selectedText.split(" ")
            var halfIndex = Math.floor(words.length / 2)
            var firstLine = words.slice(0, halfIndex).join("_")
            var secondLine = words.slice(halfIndex).join("_")
            
            targetText = firstLine + "_" + secondLine
            visualText = firstLine + " " + "\n" + secondLine
            
            currentIndex = 0
            resetStats()
            hiddenInputField.text = ""
            updateDisplay()
            console.log("Generated text from locale:", selectedText)
        } else {
            // fallback - генерируем случайные буквы если нет текстов в локали
            generateRandomText()
        }
    }
    
    function generateRandomText() {
        var letters = "abcdefghijklmnopqrstuvwxyz"
        var words = []
        var wordCount = Math.floor(Math.random() * 8) + 5
        
        for (var i = 0; i < wordCount; i++) {
            var wordLength = Math.floor(Math.random() * 8) + 2
            var word = ""
            for (var j = 0; j < wordLength; j++) {
                word += letters.charAt(Math.floor(Math.random() * letters.length))
            }
            words.push(word)
        }
        
        var halfIndex = Math.floor(words.length / 2)
        var firstLine = words.slice(0, halfIndex).join("_")
        var secondLine = words.slice(halfIndex).join("_")
        
        targetText = firstLine + "_" + secondLine
        visualText = firstLine + " " + "\n" + secondLine
        
        currentIndex = 0
        resetStats()
        hiddenInputField.text = ""
        updateDisplay()
    }
    
    function getTextColor() { 
        return currentTheme === "light" ? lightTextColor : darkTextColor 
    }
    function getButtonColor() { 
        return currentTheme === "light" ? lightButtonColor : darkButtonColor 
    }
    function getButtonPressedColor() { 
        return currentTheme === "light" ? lightButtonPressedColor : darkButtonPressedColor 
    }
    function getBorderColor() { 
        return currentTheme === "light" ? lightBorderColor : darkBorderColor 
    }
    
    function updateTheme(theme) {
        currentTheme = theme
        updateColors()
    }
    
    function updateColors() {
        titleText.color = getTextColor()
        speedValueText.color = getTextColor()
        
        newTextButton.contentItem.color = getTextColor()
        backButton.contentItem.color = getTextColor()
        
        newTextButton.background.border.color = getBorderColor()
        backButton.background.border.color = getBorderColor()
        
        newTextButton.background.color = getButtonColor()
        backButton.background.color = getButtonColor()
        
        speedPanel.color = getButtonColor()
        speedPanel.border.color = getBorderColor()
        
        inputField.color = getTextColor()
        inputField.background.border.color = getBorderColor()
        inputField.background.color = getButtonColor()
        
        hintText.color = "#666666"
    }
    
    // Переменные для подсчета скорости
    property int totalChars: 0
    property int activeTypingSeconds: 0
    property int currentCPM: 0
    property bool isActive: false
    
    // Флаг активации мигания
    property bool blinkingActive: false
    
    // Таймер для мигания текущего символа
    Timer {
        id: blinkTimer
        interval: 500
        repeat: true
        onTriggered: {
            if (blinkingActive) {
                updateDisplay()
            }
        }
    }
    
    // Таймер бездействия
    property int idleTimerCounter: 0
    Timer {
        id: idleTimer
        interval: 1000
        repeat: true
        onTriggered: {
            if (isActive) {
                idleTimerCounter++
                if (idleTimerCounter >= 3) {
                    isActive = false
                    cpmTimer.stop()
                }
            }
        }
    }
    
    // Таймер для отсчета активного времени печати
    Timer {
        id: cpmTimer
        interval: 1000
        repeat: true
        onTriggered: {
            if (isActive) {
                activeTypingSeconds++
                var minutes = activeTypingSeconds / 60
                if (minutes > 0) {
                    currentCPM = Math.round(totalChars / minutes)
                    speedValueText.text = currentCPM.toString()
                }
            }
        }
    }
    
    function resetStats() {
        totalChars = 0
        activeTypingSeconds = 0
        currentCPM = 0
        isActive = false
        idleTimerCounter = 0
        speedValueText.text = "0"
        cpmTimer.stop()
        idleTimer.stop()
    }
    
    function resumeTyping() {
        if (!isActive && totalChars > 0 && currentIndex < targetText.length) {
            isActive = true
            idleTimerCounter = 0
            cpmTimer.start()
            idleTimer.start()
        }
    }
    
    function activateBlinking() {
        if (!blinkingActive && currentIndex < targetText.length) {
            blinkingActive = true
            blinkTimer.start()
            updateDisplay()
        }
    }
    
    function deactivateBlinking() {
        if (blinkingActive) {
            blinkingActive = false
            blinkTimer.stop()
            updateDisplay()
        }
    }
    
    property bool blinkState: true
    
    function updateDisplay() {
        var text = ""
        var visualIndex = 0
        
        for (var i = 0; i < visualText.length; i++) {
            var ch = visualText.charAt(i)
            
            if (ch === "\n") {
                text += "<br>"
                continue
            }
            
            if (ch === "_") {
                ch = " "
            }
            
            if (visualIndex < currentIndex) {
                text += "<font color=\"#199423\">" + ch + "</font>"
            } else if (visualIndex === currentIndex) {
                if (blinkingActive && blinkState) {
                    text += "<span style='font-weight: 600'><font color=\"#000000\">" + ch + "</font></span>"
                } else if (blinkingActive && !blinkState) {
                    text += "<span style='font-weight: 400'><font color=\"#000000\">" + ch + "</font></span>"
                } else {
                    text += "<span style='font-weight: 400'><font color=\"#000000\">" + ch + "</font></span>"
                }
            } else {
                text += "<font color=\"#000000\">" + ch + "</font>"
            }
            visualIndex++
        }
        targetTextArea.text = text
        
        if (blinkingActive) {
            blinkState = !blinkState
        }
    }
    
    function checkInput(input) {
        if (currentIndex >= targetText.length) {
            return
        }
        
        var expectedChar = targetText.charAt(currentIndex)
        
        var actualChar = input
        if (actualChar === " ") {
            actualChar = "_"
        }
        
        if (actualChar === expectedChar) {
            currentIndex++
            totalChars++
            
            if (!isActive && totalChars === 1) {
                isActive = true
                idleTimerCounter = 0
                cpmTimer.start()
                idleTimer.start()
            } else if (!isActive && totalChars > 1) {
                resumeTyping()
            } else {
                idleTimerCounter = 0
            }
            
            hiddenInputField.text = ""
            blinkState = true
            updateDisplay()
            
            if (currentIndex >= targetText.length) {
                isActive = false
                cpmTimer.stop()
                idleTimer.stop()
                deactivateBlinking()
                var finalCPM = currentCPM
                if (activeTypingSeconds > 0) {
                    var minutes = activeTypingSeconds / 60
                    finalCPM = Math.round(totalChars / minutes)
                    speedValueText.text = finalCPM.toString()
                }
                targetTextArea.text = "<font color=\"#199423\"><b>" + getText("trainer_complete", "Great job! Complete!") + "</b></font>"
                
                // Сохраняем статистику в главное окно
                if (mainWindowRef) {
                    mainWindowRef.updateStatisticsFromTrainer(totalChars, finalCPM, activeTypingSeconds)
                    console.log("Saving stats - chars: " + totalChars + ", CPM: " + finalCPM + ", time: " + activeTypingSeconds)
                }
            }
        } else {
            hiddenInputField.text = ""
        }
    }
    
    Component.onCompleted: {
        generateRandomTextFromLocale()
    }
    
    // Невидимое поле ввода
    TextField {
        id: hiddenInputField
        anchors.fill: parent
        opacity: 0
        focus: true
        color: "transparent"
        background: Rectangle {
            color: "transparent"
        }
        onTextChanged: {
            if (text.length === 1) {
                checkInput(text)
            }
        }
        onActiveFocusChanged: {
            if (activeFocus) {
                activateBlinking()
            } else {
                deactivateBlinking()
            }
        }
    }
    
    // Кликабельная область для фокуса
    MouseArea {
        anchors.fill: parent
        onClicked: {
            hiddenInputField.forceActiveFocus()
        }
    }
    
    // Заголовок
    Text {
        id: titleText
        anchors {
            top: parent.top
            topMargin: 50
            horizontalCenter: parent.horizontalCenter
        }
        text: "Let's start training"
        font.pixelSize: 24
        font.bold: true
        color: getTextColor()
    }
    
    // Область отображения текста
    Text {
        id: targetTextArea
        anchors {
            centerIn: parent
            verticalCenterOffset: -20
        }
        width: parent.width - 80
        wrapMode: Text.WordWrap
        horizontalAlignment: Text.AlignHCenter
        font.pixelSize: 32
        font.family: "Courier New"
        textFormat: Text.RichText
        lineHeight: 1.5
    }
    
    // Отображение скорости печати
    Rectangle {
        id: speedPanel
        anchors {
            top: parent.top
            right: parent.right
            margins: 20
        }
        width: 90
        height: 50
        color: getButtonColor()
        border.color: getBorderColor()
        border.width: 1
        radius: 8
        
        Row {
            anchors.centerIn: parent
            spacing: 5
            
            Text {
                id: speedValueText
                text: "0"
                font.pixelSize: 20
                font.bold: true
                color: getTextColor()
            }
            
            Text {
                text: "CPM"
                font.pixelSize: 12
                color: getTextColor()
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
    
    // Подсказка
    Text {
        id: hintText
        anchors {
            bottom: parent.bottom
            left: parent.left
            margins: 20
        }
        text: "Click to focus | Green: typed | Bold black: current | Black: not typed | _ = space"
        font.pixelSize: 11
        color: "#666666"
    }
    
    // Кнопки
    Column {
        anchors {
            bottom: parent.bottom
            right: parent.right
            margins: 20
        }
        spacing: 15
        
        Button {
            id: newTextButton
            width: 180
            height: 50
            text: "New Text"
            contentItem: Text {
                text: newTextButton.text
                font.pixelSize: 14
                color: getTextColor()
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
            background: Rectangle {
                color: newTextButton.pressed ? getButtonPressedColor() : getButtonColor()
                border.color: getBorderColor()
                border.width: 1
                radius: 5
            }
            onClicked: {
                generateRandomTextFromLocale()
                hiddenInputField.forceActiveFocus()
            }
        }
        
        Button {
            id: backButton
            width: 180
            height: 50
            text: "Back to Main Menu"
            contentItem: Text {
                text: backButton.text
                font.pixelSize: 14
                color: getTextColor()
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
            background: Rectangle {
                color: backButton.pressed ? getButtonPressedColor() : getButtonColor()
                border.color: getBorderColor()
                border.width: 1
                radius: 5
            }
            
            onClicked: {
                backClicked()
            }
        }
    }
}