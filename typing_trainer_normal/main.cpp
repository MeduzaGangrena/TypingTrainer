// UTF-8 BOM: 
#ifndef UNICODE
#define UNICODE
#endif

#include <windows.h>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <ctime>
#include <commdlg.h>
#include "resource.h"
#include "json_helper.h"

// Глобальные переменные
HINSTANCE hInst;
HWND hwndMain;

// Состояния приложения
enum AppState {
    STATE_MAIN_MENU,
    STATE_TRAINER,
    STATE_STATISTICS,
    STATE_ADD_TEXT
};

AppState currentState = STATE_MAIN_MENU;

// Настройки
bool isDarkTheme = false;
bool isRussianLanguage = true;

// Статистика
struct Statistics {
    int totalSessions = 0;
    int totalTrainings = 0;
    int totalCharsTyped = 0;
    int totalTimeSeconds = 0;
    int bestSpeed = 0;
    double averageSpeed = 0.0;
};

Statistics stats;

// Тренажер
std::wstring targetText;
std::wstring typedText;
std::wstring inputBuffer;
DWORD startTime = 0;
bool trainingActive = false;

// Тексты для тренировки
std::vector<std::wstring> russianTexts;
std::vector<std::wstring> englishTexts;
std::vector<std::wstring> customTexts;

// Цвета для светлой темы
COLORREF LIGHT_BG_START = RGB(255, 255, 255);
COLORREF LIGHT_BG_END = RGB(255, 228, 225);
COLORREF LIGHT_RECT_COLOR = RGB(255, 228, 225);
COLORREF LIGHT_TEXT_COLOR = RGB(45, 52, 54);
COLORREF LIGHT_BUTTON_COLOR = RGB(255, 240, 245);
COLORREF LIGHT_BORDER_COLOR = RGB(51, 51, 51);

// Цвета для темной темы
COLORREF DARK_BG_START = RGB(22, 33, 62);
COLORREF DARK_BG_END = RGB(26, 26, 46);
COLORREF DARK_RECT_COLOR = RGB(15, 52, 96);
COLORREF DARK_TEXT_COLOR = RGB(233, 69, 96);
COLORREF DARK_BUTTON_COLOR = RGB(22, 33, 62);
COLORREF DARK_BORDER_COLOR = RGB(233, 69, 96);

// Локализация
struct LocaleStrings {
    const wchar_t* appTitle;
    const wchar_t* buttonStart;
    const wchar_t* buttonStatistics;
    const wchar_t* buttonExit;
    const wchar_t* buttonBack;
    const wchar_t* buttonNewText;
    const wchar_t* buttonAddText;
    const wchar_t* statisticsTitle;
    const wchar_t* avgSpeed;
    const wchar_t* bestSpeed;
    const wchar_t* appLaunches;
    const wchar_t* completedTrainings;
    const wchar_t* autoSave;
    const wchar_t* trainerTitle;
    const wchar_t* trainerHint;
    const wchar_t* trainerComplete;
    const wchar_t* languageSwitch;
    const wchar_t* addTextTitle;
    const wchar_t* addTextHint;
    const wchar_t* buttonSave;
};

LocaleStrings russianStrings = {
    L"Тренажер печати",
    L"Начать тренировку",
    L"Статистика",
    L"Выход",
    L"Назад",
    L"Новый текст",
    L"Добавить текст",
    L"Статистика",
    L"Средняя скорость:",
    L"Лучшая скорость:",
    L"Запусков приложения:",
    L"Завершено тренировок:",
    L"Данные сохраняются автоматически",
    L"Начнем тренировку",
    L"Зеленый: введено | Жирный: текущий | Черный: не введено | _ = пробел",
    L"Отлично! Завершено!",
    L"English",
    L"Добавить свой текст",
    L"Введите текст для тренировки:",
    L"Сохранить"
};

LocaleStrings englishStrings = {
    L"Typing Trainer",
    L"Press Start",
    L"Statistics",
    L"Exit",
    L"Back",
    L"New Text",
    L"Add Text",
    L"Statistics",
    L"Average Speed:",
    L"Best Speed:",
    L"App Launches:",
    L"Completed Trainings:",
    L"Data is automatically saved",
    L"Let's start training",
    L"Green: typed | Bold: current | Black: not typed | _ = space",
    L"Great job! Complete!",
    L"Russian",
    L"Add Custom Text",
    L"Enter text for training:",
    L"Save"
};

LocaleStrings* currentLocale = &russianStrings;

// Функции для работы с цветами
COLORREF GetBgColor() {
    return isDarkTheme ? DARK_BG_START : LIGHT_BG_START;
}

COLORREF GetRectColor() {
    return isDarkTheme ? DARK_RECT_COLOR : LIGHT_RECT_COLOR;
}

COLORREF GetTextColor() {
    return isDarkTheme ? DARK_TEXT_COLOR : LIGHT_TEXT_COLOR;
}

COLORREF GetButtonColor() {
    return isDarkTheme ? DARK_BUTTON_COLOR : LIGHT_BUTTON_COLOR;
}

COLORREF GetBorderColor() {
    return isDarkTheme ? DARK_BORDER_COLOR : LIGHT_BORDER_COLOR;
}

// Функция для создания градиента
void DrawGradient(HDC hdc, RECT rect, COLORREF color1, COLORREF color2) {
    int r1 = GetRValue(color1), g1 = GetGValue(color1), b1 = GetBValue(color1);
    int r2 = GetRValue(color2), g2 = GetGValue(color2), b2 = GetBValue(color2);
    
    for (int i = 0; i < rect.bottom; i++) {
        int r = r1 + (r2 - r1) * i / rect.bottom;
        int g = g1 + (g2 - g1) * i / rect.bottom;
        int b = b1 + (b2 - b1) * i / rect.bottom;
        
        HBRUSH brush = CreateSolidBrush(RGB(r, g, b));
        RECT lineRect = {rect.left, i, rect.right, i + 1};
        FillRect(hdc, &lineRect, brush);
        DeleteObject(brush);
    }
}

// Функция для рисования кнопки
void DrawButton(HDC hdc, RECT rect, const wchar_t* text, bool pressed = false) {
    COLORREF btnColor = pressed ? GetBorderColor() : GetButtonColor();
    HBRUSH brush = CreateSolidBrush(btnColor);
    HPEN pen = CreatePen(PS_SOLID, 2, GetBorderColor());
    
    SelectObject(hdc, brush);
    SelectObject(hdc, pen);
    RoundRect(hdc, rect.left, rect.top, rect.right, rect.bottom, 15, 15);
    
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, GetTextColor());
    
    HFONT hFont = CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    
    SelectObject(hdc, hFont);
    DrawText(hdc, text, -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    DeleteObject(hFont);
    DeleteObject(brush);
    DeleteObject(pen);
}

// Инициализация текстов по умолчанию
void InitializeDefaultTexts() {
    russianTexts.clear();
    russianTexts.push_back(L"Привет мир как дела");
    russianTexts.push_back(L"Быстрая коричневая лиса прыгает через ленивую собаку");
    russianTexts.push_back(L"Программирование это весело и интересно");
    russianTexts.push_back(L"Практика делает мастера");
    
    englishTexts.clear();
    englishTexts.push_back(L"hello world how are you");
    englishTexts.push_back(L"the quick brown fox jumps over the lazy dog");
    englishTexts.push_back(L"programming is fun and exciting");
    englishTexts.push_back(L"practice makes perfect");
}

// Генерация случайного текста
void GenerateRandomText() {
    std::vector<std::wstring>* texts = nullptr;
    
    if (!customTexts.empty()) {
        texts = &customTexts;
    } else if (isRussianLanguage) {
        texts = &russianTexts;
    } else {
        texts = &englishTexts;
    }
    
    if (texts && !texts->empty()) {
        int index = rand() % texts->size();
        targetText = (*texts)[index];
        typedText.clear();
        trainingActive = true;
        startTime = GetTickCount();
    }
}

// Сохранение статистики в JSON
void SaveStatistics() {
    SimpleJSON json;
    json.Set(L"totalSessions", std::to_wstring(stats.totalSessions));
    json.Set(L"totalTrainings", std::to_wstring(stats.totalTrainings));
    json.Set(L"totalCharsTyped", std::to_wstring(stats.totalCharsTyped));
    json.Set(L"totalTimeSeconds", std::to_wstring(stats.totalTimeSeconds));
    json.Set(L"bestSpeed", std::to_wstring(stats.bestSpeed));
    json.Set(L"averageSpeed", std::to_wstring(stats.averageSpeed));
    json.SaveToFile(L"typing_trainer_data.json");
}

// Загрузка статистики из JSON
void LoadStatistics() {
    SimpleJSON json;
    if (json.LoadFromFile(L"typing_trainer_data.json")) {
        stats.totalSessions = json.GetInt(L"totalSessions", 0);
        stats.totalTrainings = json.GetInt(L"totalTrainings", 0);
        stats.totalCharsTyped = json.GetInt(L"totalCharsTyped", 0);
        stats.totalTimeSeconds = json.GetInt(L"totalTimeSeconds", 0);
        stats.bestSpeed = json.GetInt(L"bestSpeed", 0);
        stats.averageSpeed = json.GetDouble(L"averageSpeed", 0.0);
    }
    stats.totalSessions++;
    SaveStatistics();
}

// Сохранение пользовательских текстов
void SaveCustomTexts() {
    std::wofstream file(L"custom_texts.txt");
    if (file.is_open()) {
        for (const auto& text : customTexts) {
            file << text << L"\n";
        }
        file.close();
    }
}

// Загрузка пользовательских текстов
void LoadCustomTexts() {
    std::wifstream file(L"custom_texts.txt");
    if (file.is_open()) {
        std::wstring line;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                customTexts.push_back(line);
            }
        }
        file.close();
    }
}

// Обновление статистики после тренировки
void UpdateStatistics(int charsTyped, int speed, int timeSeconds) {
    stats.totalTrainings++;
    stats.totalCharsTyped += charsTyped;
    stats.totalTimeSeconds += timeSeconds;
    if (speed > stats.bestSpeed) {
        stats.bestSpeed = speed;
    }
    double totalMinutes = stats.totalTimeSeconds / 60.0;
    if (totalMinutes > 0) {
        stats.averageSpeed = stats.totalCharsTyped / totalMinutes;
    }
    SaveStatistics();
}

// Рисование главного меню
void DrawMainMenu(HDC hdc, RECT clientRect) {
    // Градиентный фон
    COLORREF bgStart = isDarkTheme ? DARK_BG_START : LIGHT_BG_START;
    COLORREF bgEnd = isDarkTheme ? DARK_BG_END : LIGHT_BG_END;
    DrawGradient(hdc, clientRect, bgStart, bgEnd);
    
    // Верхний прямоугольник с заголовком
    RECT headerRect = {0, 0, clientRect.right, 150};
    HBRUSH headerBrush = CreateSolidBrush(GetRectColor());
    HPEN headerPen = CreatePen(PS_SOLID, 1, GetBorderColor());
    SelectObject(hdc, headerBrush);
    SelectObject(hdc, headerPen);
    Rectangle(hdc, headerRect.left, headerRect.top, headerRect.right, headerRect.bottom);
    
    // Заголовок
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, GetTextColor());
    HFONT titleFont = CreateFont(32, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    SelectObject(hdc, titleFont);
    DrawText(hdc, currentLocale->appTitle, -1, &headerRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    // Кнопки
    int centerX = clientRect.right / 2;
    int centerY = clientRect.bottom / 2;
    
    RECT startBtn = {centerX - 200, centerY - 120, centerX + 200, centerY - 20};
    DrawButton(hdc, startBtn, currentLocale->buttonStart);
    
    RECT statsBtn = {centerX - 200, centerY + 10, centerX + 200, centerY + 110};
    DrawButton(hdc, statsBtn, currentLocale->buttonStatistics);
    
    RECT addTextBtn = {centerX - 200, centerY + 140, centerX + 200, centerY + 240};
    DrawButton(hdc, addTextBtn, currentLocale->buttonAddText);
    
    // Нижние кнопки
    RECT themeBtn = {20, clientRect.bottom - 60, 120, clientRect.bottom - 20};
    DrawButton(hdc, themeBtn, isDarkTheme ? L"Light" : L"Dark");
    
    RECT langBtn = {centerX - 60, clientRect.bottom - 60, centerX + 60, clientRect.bottom - 20};
    DrawButton(hdc, langBtn, currentLocale->languageSwitch);
    
    RECT exitBtn = {clientRect.right - 120, clientRect.bottom - 60, clientRect.right - 20, clientRect.bottom - 20};
    DrawButton(hdc, exitBtn, currentLocale->buttonExit);
    
    DeleteObject(titleFont);
    DeleteObject(headerBrush);
    DeleteObject(headerPen);
}

// Рисование статистики
void DrawStatistics(HDC hdc, RECT clientRect) {
    COLORREF bgStart = isDarkTheme ? DARK_BG_START : LIGHT_BG_START;
    COLORREF bgEnd = isDarkTheme ? DARK_BG_END : LIGHT_BG_END;
    DrawGradient(hdc, clientRect, bgStart, bgEnd);
    
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, GetTextColor());
    
    HFONT titleFont = CreateFont(32, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    
    HFONT textFont = CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    
    int centerX = clientRect.right / 2;
    int startY = 100;
    
    // Заголовок
    RECT titleRect = {0, startY, clientRect.right, startY + 50};
    SelectObject(hdc, titleFont);
    DrawText(hdc, currentLocale->statisticsTitle, -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    SelectObject(hdc, textFont);
    startY += 100;
    
    // Статистика
    wchar_t buffer[256];
    
    wsprintf(buffer, L"%s %d CPM", currentLocale->avgSpeed, (int)stats.averageSpeed);
    RECT avgRect = {centerX - 200, startY, centerX + 200, startY + 30};
    DrawText(hdc, buffer, -1, &avgRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    startY += 50;
    
    wsprintf(buffer, L"%s %d CPM", currentLocale->bestSpeed, stats.bestSpeed);
    RECT bestRect = {centerX - 200, startY, centerX + 200, startY + 30};
    DrawText(hdc, buffer, -1, &bestRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    startY += 50;
    
    wsprintf(buffer, L"%s %d", currentLocale->appLaunches, stats.totalSessions);
    RECT sessionsRect = {centerX - 200, startY, centerX + 200, startY + 30};
    DrawText(hdc, buffer, -1, &sessionsRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    startY += 50;
    
    wsprintf(buffer, L"%s %d", currentLocale->completedTrainings, stats.totalTrainings);
    RECT trainingsRect = {centerX - 200, startY, centerX + 200, startY + 30};
    DrawText(hdc, buffer, -1, &trainingsRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    // Кнопка назад
    RECT backBtn = {clientRect.right - 220, clientRect.bottom - 70, clientRect.right - 20, clientRect.bottom - 20};
    DrawButton(hdc, backBtn, currentLocale->buttonBack);
    
    DeleteObject(titleFont);
    DeleteObject(textFont);
}

// Рисование тренажера
void DrawTrainer(HDC hdc, RECT clientRect) {
    COLORREF bgStart = isDarkTheme ? DARK_BG_START : LIGHT_BG_START;
    COLORREF bgEnd = isDarkTheme ? DARK_BG_END : LIGHT_BG_END;
    DrawGradient(hdc, clientRect, bgStart, bgEnd);
    
    SetBkMode(hdc, TRANSPARENT);
    
    HFONT titleFont = CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    
    // Изменен шрифт на Consolas и увеличен размер
    HFONT textFont = CreateFont(36, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Consolas");
    
    int centerX = clientRect.right / 2;
    int startY = 50;
    
    // Заголовок
    SetTextColor(hdc, GetTextColor());
    RECT titleRect = {0, startY, clientRect.right, startY + 40};
    SelectObject(hdc, titleFont);
    DrawText(hdc, currentLocale->trainerTitle, -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    startY += 100;
    
    // Целевой текст с подсветкой
    SelectObject(hdc, textFont);
    int x = 50;
    int y = startY;
    int maxWidth = clientRect.right - 100;
    
    for (size_t i = 0; i < targetText.length(); i++) {
        wchar_t ch = targetText[i];
        wchar_t displayCh = (ch == L' ') ? L'_' : ch;
        
        wchar_t str[2] = {displayCh, 0};
        
        SIZE size;
        GetTextExtentPoint32(hdc, str, 1, &size);
        
        // Перенос строки если не помещается
        if (x + size.cx > maxWidth) {
            x = 50;
            y += size.cy + 10;
        }
        
        if (i < typedText.length()) {
            // Введенный символ - зеленый
            SetTextColor(hdc, RGB(0, 200, 0));
            SelectObject(hdc, textFont);
        } else if (i == typedText.length()) {
            // Текущий символ - жирный и крупнее
            HFONT boldFont = CreateFont(40, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Consolas");
            SelectObject(hdc, boldFont);
            SetTextColor(hdc, RGB(255, 0, 0)); // Красный для текущего
            TextOut(hdc, x, y - 2, str, 1);
            DeleteObject(boldFont);
            SelectObject(hdc, textFont);
            x += size.cx;
            continue;
        } else {
            // Не введенный символ
            SetTextColor(hdc, GetTextColor());
            SelectObject(hdc, textFont);
        }
        
        TextOut(hdc, x, y, str, 1);
        x += size.cx;
    }
    
    // Проверка завершения
    if (typedText.length() == targetText.length() && trainingActive) {
        trainingActive = false;
        DWORD endTime = GetTickCount();
        int timeSeconds = (endTime - startTime) / 1000;
        if (timeSeconds == 0) timeSeconds = 1;
        int speed = (static_cast<int>(targetText.length()) * 60) / timeSeconds;
        UpdateStatistics(static_cast<int>(targetText.length()), speed, timeSeconds);
        
        // Сообщение о завершении
        wchar_t msg[256];
        wsprintf(msg, L"%s\n\n%s: %d CPM\n%s: %d %s", 
            currentLocale->trainerComplete,
            isRussianLanguage ? L"Скорость" : L"Speed",
            speed,
            isRussianLanguage ? L"Время" : L"Time",
            timeSeconds,
            isRussianLanguage ? L"сек" : L"sec");
        MessageBox(hwndMain, msg, currentLocale->appTitle, MB_OK | MB_ICONINFORMATION);
        GenerateRandomText();
    }
    
    // Подсказка
    y += 80;
    HFONT hintFont = CreateFont(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    SelectObject(hdc, hintFont);
    SetTextColor(hdc, GetTextColor());
    RECT hintRect = {50, y, clientRect.right - 50, y + 60};
    DrawText(hdc, currentLocale->trainerHint, -1, &hintRect, DT_CENTER | DT_WORDBREAK);
    
    // Кнопки
    RECT backBtn = {20, clientRect.bottom - 70, 220, clientRect.bottom - 20};
    DrawButton(hdc, backBtn, currentLocale->buttonBack);
    
    RECT newTextBtn = {clientRect.right - 220, clientRect.bottom - 70, clientRect.right - 20, clientRect.bottom - 20};
    DrawButton(hdc, newTextBtn, currentLocale->buttonNewText);
    
    DeleteObject(titleFont);
    DeleteObject(textFont);
    DeleteObject(hintFont);
}

// Рисование экрана добавления текста
void DrawAddText(HDC hdc, RECT clientRect) {
    COLORREF bgStart = isDarkTheme ? DARK_BG_START : LIGHT_BG_START;
    COLORREF bgEnd = isDarkTheme ? DARK_BG_END : LIGHT_BG_END;
    DrawGradient(hdc, clientRect, bgStart, bgEnd);
    
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, GetTextColor());
    
    HFONT titleFont = CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    
    HFONT textFont = CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    
    int centerX = clientRect.right / 2;
    int startY = 80;
    
    // Заголовок
    RECT titleRect = {0, startY, clientRect.right, startY + 40};
    SelectObject(hdc, titleFont);
    DrawText(hdc, currentLocale->addTextTitle, -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    startY += 80;
    
    // Подсказка
    SelectObject(hdc, textFont);
    RECT hintRect = {50, startY, clientRect.right - 50, startY + 30};
    DrawText(hdc, currentLocale->addTextHint, -1, &hintRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    startY += 60;
    
    // Рамка для текста
    RECT inputRect = {50, startY, clientRect.right - 50, startY + 200};
    HBRUSH inputBrush = CreateSolidBrush(GetButtonColor());
    HPEN inputPen = CreatePen(PS_SOLID, 2, GetBorderColor());
    SelectObject(hdc, inputBrush);
    SelectObject(hdc, inputPen);
    RoundRect(hdc, inputRect.left, inputRect.top, inputRect.right, inputRect.bottom, 10, 10);
    
    // Отображение введенного текста
    RECT textRect = {inputRect.left + 10, inputRect.top + 10, inputRect.right - 10, inputRect.bottom - 10};
    HFONT inputFont = CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Consolas");
    SelectObject(hdc, inputFont);
    DrawText(hdc, inputBuffer.c_str(), -1, &textRect, DT_LEFT | DT_TOP | DT_WORDBREAK);
    
    // Курсор
    if (GetTickCount() % 1000 < 500) {
        SIZE textSize;
        GetTextExtentPoint32(hdc, inputBuffer.c_str(), static_cast<int>(inputBuffer.length()), &textSize);
        HPEN cursorPen = CreatePen(PS_SOLID, 2, GetTextColor());
        SelectObject(hdc, cursorPen);
        MoveToEx(hdc, textRect.left + textSize.cx, textRect.top, NULL);
        LineTo(hdc, textRect.left + textSize.cx, textRect.top + 25);
        DeleteObject(cursorPen);
    }
    
    // Кнопки
    RECT saveBtn = {centerX - 100, clientRect.bottom - 140, centerX + 100, clientRect.bottom - 90};
    DrawButton(hdc, saveBtn, currentLocale->buttonSave);
    
    RECT backBtn = {centerX - 100, clientRect.bottom - 70, centerX + 100, clientRect.bottom - 20};
    DrawButton(hdc, backBtn, currentLocale->buttonBack);
    
    DeleteObject(titleFont);
    DeleteObject(textFont);
    DeleteObject(inputFont);
    DeleteObject(inputBrush);
    DeleteObject(inputPen);
}

// Обработка нажатий мыши
void HandleMouseClick(int x, int y, RECT clientRect) {
    int centerX = clientRect.right / 2;
    int centerY = clientRect.bottom / 2;
    
    if (currentState == STATE_MAIN_MENU) {
        // Кнопка Start
        if (x >= centerX - 200 && x <= centerX + 200 && y >= centerY - 120 && y <= centerY - 20) {
            currentState = STATE_TRAINER;
            GenerateRandomText();
            InvalidateRect(hwndMain, NULL, TRUE);
        }
        // Кнопка Statistics
        else if (x >= centerX - 200 && x <= centerX + 200 && y >= centerY + 10 && y <= centerY + 110) {
            currentState = STATE_STATISTICS;
            InvalidateRect(hwndMain, NULL, TRUE);
        }
        // Кнопка Add Text
        else if (x >= centerX - 200 && x <= centerX + 200 && y >= centerY + 140 && y <= centerY + 240) {
            currentState = STATE_ADD_TEXT;
            inputBuffer.clear();
            InvalidateRect(hwndMain, NULL, TRUE);
        }
        // Кнопка Theme
        else if (x >= 20 && x <= 120 && y >= clientRect.bottom - 60 && y <= clientRect.bottom - 20) {
            isDarkTheme = !isDarkTheme;
            InvalidateRect(hwndMain, NULL, TRUE);
        }
        // Кнопка Language
        else if (x >= centerX - 60 && x <= centerX + 60 && y >= clientRect.bottom - 60 && y <= clientRect.bottom - 20) {
            isRussianLanguage = !isRussianLanguage;
            currentLocale = isRussianLanguage ? &russianStrings : &englishStrings;
            InvalidateRect(hwndMain, NULL, TRUE);
        }
        // Кнопка Exit
        else if (x >= clientRect.right - 120 && x <= clientRect.right - 20 && y >= clientRect.bottom - 60 && y <= clientRect.bottom - 20) {
            PostQuitMessage(0);
        }
    }
    else if (currentState == STATE_STATISTICS) {
        // Кнопка Back
        if (x >= clientRect.right - 220 && x <= clientRect.right - 20 && y >= clientRect.bottom - 70 && y <= clientRect.bottom - 20) {
            currentState = STATE_MAIN_MENU;
            InvalidateRect(hwndMain, NULL, TRUE);
        }
    }
    else if (currentState == STATE_TRAINER) {
        // Кнопка Back
        if (x >= 20 && x <= 220 && y >= clientRect.bottom - 70 && y <= clientRect.bottom - 20) {
            currentState = STATE_MAIN_MENU;
            InvalidateRect(hwndMain, NULL, TRUE);
        }
        // Кнопка New Text
        else if (x >= clientRect.right - 220 && x <= clientRect.right - 20 && y >= clientRect.bottom - 70 && y <= clientRect.bottom - 20) {
            GenerateRandomText();
            InvalidateRect(hwndMain, NULL, TRUE);
        }
    }
    else if (currentState == STATE_ADD_TEXT) {
        // Кнопка Save
        if (x >= centerX - 100 && x <= centerX + 100 && y >= clientRect.bottom - 140 && y <= clientRect.bottom - 90) {
            if (!inputBuffer.empty()) {
                customTexts.push_back(inputBuffer);
                SaveCustomTexts();
                inputBuffer.clear();
                MessageBox(hwndMain, 
                    isRussianLanguage ? L"Текст сохранен!" : L"Text saved!",
                    currentLocale->appTitle, 
                    MB_OK | MB_ICONINFORMATION);
            }
        }
        // Кнопка Back
        else if (x >= centerX - 100 && x <= centerX + 100 && y >= clientRect.bottom - 70 && y <= clientRect.bottom - 20) {
            currentState = STATE_MAIN_MENU;
            inputBuffer.clear();
            InvalidateRect(hwndMain, NULL, TRUE);
        }
    }
}

// Обработка ввода с клавиатуры
void HandleKeyPress(WPARAM wParam) {
    if (currentState == STATE_TRAINER && trainingActive) {
        if (wParam == VK_BACK) {
            if (!typedText.empty()) {
                typedText.pop_back();
                InvalidateRect(hwndMain, NULL, TRUE);
            }
        }
    }
    else if (currentState == STATE_ADD_TEXT) {
        if (wParam == VK_BACK) {
            if (!inputBuffer.empty()) {
                inputBuffer.pop_back();
                InvalidateRect(hwndMain, NULL, TRUE);
            }
        }
        else if (wParam == VK_RETURN) {
            inputBuffer += L'\n';
            InvalidateRect(hwndMain, NULL, TRUE);
        }
    }
}

void HandleCharInput(WPARAM wParam) {
    wchar_t ch = (wchar_t)wParam;
    
    if (currentState == STATE_TRAINER && trainingActive) {
        if (ch >= 32 && ch < 127) {
            if (typedText.length() < targetText.length()) {
                typedText += ch;
                InvalidateRect(hwndMain, NULL, TRUE);
            }
        }
        // Поддержка кириллицы
        else if (ch >= 0x0400 && ch <= 0x04FF) {
            if (typedText.length() < targetText.length()) {
                typedText += ch;
                InvalidateRect(hwndMain, NULL, TRUE);
            }
        }
    }
    else if (currentState == STATE_ADD_TEXT) {
        if (ch >= 32 && ch != 127) {
            inputBuffer += ch;
            InvalidateRect(hwndMain, NULL, TRUE);
        }
    }
}

// Оконная процедура
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE:
        InitializeDefaultTexts();
        LoadStatistics();
        LoadCustomTexts();
        srand((unsigned int)time(NULL));
        SetTimer(hwnd, 1, 500, NULL); // Таймер для мигания курсора
        return 0;
        
    case WM_TIMER:
        if (currentState == STATE_ADD_TEXT) {
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return 0;
        
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        
        RECT clientRect;
        GetClientRect(hwnd, &clientRect);
        
        // Двойная буферизация
        HDC hdcMem = CreateCompatibleDC(hdc);
        HBITMAP hbmMem = CreateCompatibleBitmap(hdc, clientRect.right, clientRect.bottom);
        HBITMAP hbmOld = (HBITMAP)SelectObject(hdcMem, hbmMem);
        
        switch (currentState) {
        case STATE_MAIN_MENU:
            DrawMainMenu(hdcMem, clientRect);
            break;
        case STATE_STATISTICS:
            DrawStatistics(hdcMem, clientRect);
            break;
        case STATE_TRAINER:
            DrawTrainer(hdcMem, clientRect);
            break;
        case STATE_ADD_TEXT:
            DrawAddText(hdcMem, clientRect);
            break;
        }
        
        BitBlt(hdc, 0, 0, clientRect.right, clientRect.bottom, hdcMem, 0, 0, SRCCOPY);
        
        SelectObject(hdcMem, hbmOld);
        DeleteObject(hbmMem);
        DeleteDC(hdcMem);
        
        EndPaint(hwnd, &ps);
        return 0;
    }
    
    case WM_LBUTTONDOWN: {
        int x = LOWORD(lParam);
        int y = HIWORD(lParam);
        RECT clientRect;
        GetClientRect(hwnd, &clientRect);
        HandleMouseClick(x, y, clientRect);
        return 0;
    }
    
    case WM_KEYDOWN:
        HandleKeyPress(wParam);
        return 0;
        
    case WM_CHAR:
        HandleCharInput(wParam);
        return 0;
        
    case WM_DESTROY:
        SaveStatistics();
        KillTimer(hwnd, 1);
        PostQuitMessage(0);
        return 0;
    }
    
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

// Точка входа
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow) {
    hInst = hInstance;
    
    // Регистрация класса окна
    const wchar_t CLASS_NAME[] = L"TypingTrainerWindowClass";
    
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    
    RegisterClass(&wc);
    
    // Создание окна
    hwndMain = CreateWindowEx(
        0,
        CLASS_NAME,
        L"Typing Trainer",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 900, 800,
        NULL,
        NULL,
        hInstance,
        NULL
    );
    
    if (hwndMain == NULL) {
        return 0;
    }
    
    ShowWindow(hwndMain, nCmdShow);
    UpdateWindow(hwndMain);
    
    // Цикл сообщений
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    return 0;
}
