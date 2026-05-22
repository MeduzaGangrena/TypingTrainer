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

enum TextSource {
    TEXT_SOURCE_DEFAULT,  // Стандартные тексты (русские/английские)
    TEXT_SOURCE_CUSTOM    // Пользовательские тексты
};

AppState currentState = STATE_MAIN_MENU;
TextSource currentTextSource = TEXT_SOURCE_DEFAULT;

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
std::wstring nextText; // Предиктивно сгенерированный следующий текст
std::vector<bool> charHadError; // Отслеживание ошибок для каждого символа
int lastUsedTextIndex = -1; // Индекс последнего использованного текста
DWORD startTime = 0;
bool trainingActive = false;
bool lastCharWasCorrect = true;
bool currentCharBold = true; // Для мигания текущего символа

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

// Цвета для темной темы (нормальные)
COLORREF DARK_BG_START = RGB(26, 26, 46);
COLORREF DARK_BG_END = RGB(18, 18, 32);
COLORREF DARK_RECT_COLOR = RGB(35, 35, 55);
COLORREF DARK_TEXT_COLOR = RGB(220, 220, 230);
COLORREF DARK_BUTTON_COLOR = RGB(45, 45, 65);
COLORREF DARK_BORDER_COLOR = RGB(100, 100, 120);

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
    const wchar_t* themeDark;
    const wchar_t* themeLight;
    const wchar_t* customTextsTitle;
    const wchar_t* noCustomTexts;
    const wchar_t* buttonDelete;
};

LocaleStrings russianStrings = {
    L"Typing Trainer",
    L"Начать тренировку",
    L"Статистика",
    L"Выход",
    L"Назад",
    L"Новый текст",
    L"Мои тексты",
    L"Статистика",
    L"Средняя скорость:",
    L"Лучшая скорость:",
    L"Запусков приложения:",
    L"Завершено тренировок:",
    L"Данные сохраняются автоматически",
    L"Начнем тренировку",
    L"Зеленый: правильно | Оранжевый: с ошибкой | Красный: текущий | Серый: не введено",
    L"Отлично! Завершено!",
    L"English",
    L"Добавить свой текст",
    L"Введите текст для тренировки:",
    L"Сохранить",
    L"Темная",
    L"Светлая",
    L"Мои тексты:",
    L"Нет сохраненных текстов",
    L"Удалить"
};

LocaleStrings englishStrings = {
    L"Typing Trainer",
    L"Start Training",
    L"Statistics",
    L"Exit",
    L"Back",
    L"New Text",
    L"My Texts",
    L"Statistics",
    L"Average Speed:",
    L"Best Speed:",
    L"App Launches:",
    L"Completed Trainings:",
    L"Data is automatically saved",
    L"Let's start training",
    L"Green: correct | Orange: with error | Red: current | Gray: not typed",
    L"Great job! Complete!",
    L"Russian",
    L"Add Custom Text",
    L"Enter text for training:",
    L"Save",
    L"Dark",
    L"Light",
    L"My Texts:",
    L"No saved texts",
    L"Delete"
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

// Функция для рисования компактного триггера
void DrawToggle(HDC hdc, RECT rect, bool isOn, const wchar_t* label) {
    // Фон триггера
    COLORREF toggleColor = isOn ? RGB(100, 200, 100) : RGB(200, 100, 100);
    HBRUSH toggleBrush = CreateSolidBrush(toggleColor);
    HPEN togglePen = CreatePen(PS_SOLID, 2, GetBorderColor());
    
    SelectObject(hdc, toggleBrush);
    SelectObject(hdc, togglePen);
    
    int toggleWidth = 60;
    int toggleHeight = 30;
    RECT toggleRect = {rect.left, rect.top, rect.left + toggleWidth, rect.top + toggleHeight};
    RoundRect(hdc, toggleRect.left, toggleRect.top, toggleRect.right, toggleRect.bottom, 15, 15);
    
    // Кружок переключателя
    int circleX = isOn ? toggleRect.right - 15 : toggleRect.left + 15;
    int circleY = (toggleRect.top + toggleRect.bottom) / 2;
    HBRUSH circleBrush = CreateSolidBrush(RGB(255, 255, 255));
    SelectObject(hdc, circleBrush);
    Ellipse(hdc, circleX - 12, circleY - 12, circleX + 12, circleY + 12);
    
    // Текст метки
    HFONT smallFont = CreateFont(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    SelectObject(hdc, smallFont);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, GetTextColor());
    
    RECT labelRect = {toggleRect.left, toggleRect.bottom + 5, toggleRect.right, toggleRect.bottom + 25};
    DrawText(hdc, label, -1, &labelRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    DeleteObject(toggleBrush);
    DeleteObject(togglePen);
    DeleteObject(circleBrush);
    DeleteObject(smallFont);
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
    
    if (currentTextSource == TEXT_SOURCE_CUSTOM && !customTexts.empty()) {
        texts = &customTexts;
    } else if (isRussianLanguage) {
        texts = &russianTexts;
    } else {
        texts = &englishTexts;
    }
    
    if (texts && !texts->empty()) {
        int index;
        // Если текстов больше одного, выбираем другой текст (не последний использованный)
        if (texts->size() > 1) {
            do {
                index = rand() % texts->size();
            } while (index == lastUsedTextIndex);
        } else {
            index = 0;
        }
        
        lastUsedTextIndex = index;
        targetText = (*texts)[index];
        typedText.clear();
        charHadError.clear();
        charHadError.resize(targetText.length(), false);
        lastCharWasCorrect = true;
        trainingActive = true;
        startTime = GetTickCount();
        
        // Предиктивно генерируем следующий текст
        int nextIndex;
        if (texts->size() > 1) {
            do {
                nextIndex = rand() % texts->size();
            } while (nextIndex == index);
        } else {
            nextIndex = 0;
        }
        nextText = (*texts)[nextIndex];
    }
}

// Применить предиктивно сгенерированный текст
void ApplyNextText() {
    if (!nextText.empty()) {
        targetText = nextText;
        typedText.clear();
        charHadError.clear();
        charHadError.resize(targetText.length(), false);
        lastCharWasCorrect = true;
        trainingActive = true;
        startTime = GetTickCount();
        
        // Генерируем следующий текст для следующего раза
        std::vector<std::wstring>* texts = nullptr;
        if (currentTextSource == TEXT_SOURCE_CUSTOM && !customTexts.empty()) {
            texts = &customTexts;
        } else if (isRussianLanguage) {
            texts = &russianTexts;
        } else {
            texts = &englishTexts;
        }
        
        if (texts && !texts->empty()) {
            int nextIndex;
            if (texts->size() > 1) {
                do {
                    nextIndex = rand() % texts->size();
                } while (nextIndex == lastUsedTextIndex);
            } else {
                nextIndex = 0;
            }
            nextText = (*texts)[nextIndex];
        }
    } else {
        GenerateRandomText();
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
    
    // Заголовок (без рамки, просто текст)
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, GetTextColor());
    HFONT titleFont = CreateFont(40, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    SelectObject(hdc, titleFont);
    
    RECT titleRect = {0, 60, clientRect.right, 120};
    DrawText(hdc, L"Kostik Trainer", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    // Кнопки (отцентрированы по X и Y)
    int centerX = clientRect.right / 2;
    int centerY = clientRect.bottom / 2;
    int btnWidth = 300;
    int btnHeight = 60;
    int spacing = 20;
    int totalHeight = btnHeight * 3 + spacing * 2;
    int startY = centerY - totalHeight / 2;
    
    RECT startBtn = {centerX - btnWidth/2, startY, centerX + btnWidth/2, startY + btnHeight};
    DrawButton(hdc, startBtn, currentLocale->buttonStart);
    
    RECT statsBtn = {centerX - btnWidth/2, startY + btnHeight + spacing, centerX + btnWidth/2, startY + btnHeight*2 + spacing};
    DrawButton(hdc, statsBtn, currentLocale->buttonStatistics);
    
    RECT addTextBtn = {centerX - btnWidth/2, startY + btnHeight*2 + spacing*2, centerX + btnWidth/2, startY + btnHeight*3 + spacing*2};
    DrawButton(hdc, addTextBtn, currentLocale->buttonAddText);
    
    // Нижние элементы управления (компактно в одну линию)
    int bottomY = clientRect.bottom - 50;
    
    // Триггер темы
    RECT themeToggleRect = {20, bottomY - 15, 80, bottomY + 15};
    DrawToggle(hdc, themeToggleRect, isDarkTheme, isDarkTheme ? currentLocale->themeDark : currentLocale->themeLight);
    
    // Кнопка языка
    RECT langBtn = {100, bottomY - 20, 200, bottomY + 20};
    DrawButton(hdc, langBtn, currentLocale->languageSwitch);
    
    // Кнопка выхода
    RECT exitBtn = {clientRect.right - 120, bottomY - 20, clientRect.right - 20, bottomY + 20};
    DrawButton(hdc, exitBtn, currentLocale->buttonExit);
    
    DeleteObject(titleFont);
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
        wchar_t displayCh = ch; // Пробел остается пробелом
        
        wchar_t str[2] = {displayCh, 0};
        
        SIZE size;
        GetTextExtentPoint32(hdc, str, 1, &size);
        
        // Перенос строки если не помещается
        if (x + size.cx > maxWidth) {
            x = 50;
            y += size.cy + 10;
        }
        
        if (i < typedText.length()) {
            // Введенный символ - зеленый если без ошибок, оранжевый если была ошибка
            if (charHadError[i]) {
                SetTextColor(hdc, RGB(255, 165, 0)); // Оранжевый
            } else {
                SetTextColor(hdc, RGB(0, 200, 0)); // Зеленый
            }
            SelectObject(hdc, textFont);
        } else if (i == typedText.length()) {
            // Текущий символ - мигающий жирный красный
            HFONT currentFont;
            if (currentCharBold) {
                currentFont = CreateFont(40, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                    CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Consolas");
            } else {
                currentFont = CreateFont(36, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                    CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Consolas");
            }
            SelectObject(hdc, currentFont);
            SetTextColor(hdc, RGB(255, 0, 0)); // Красный
            TextOut(hdc, x, y - 2, str, 1);
            DeleteObject(currentFont);
            SelectObject(hdc, textFont);
            x += size.cx;
            continue;
        } else {
            // Не введенный символ - серый
            SetTextColor(hdc, isDarkTheme ? RGB(120, 120, 140) : RGB(150, 150, 150));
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
        
        // Мгновенно применяем предиктивно сгенерированный текст
        ApplyNextText();
        InvalidateRect(hwndMain, NULL, TRUE);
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
    
    // Триггер выбора источника текстов (если есть пользовательские)
    if (!customTexts.empty()) {
        RECT sourceToggleRect = {clientRect.right - 180, 20, clientRect.right - 120, 50};
        DrawToggle(hdc, sourceToggleRect, currentTextSource == TEXT_SOURCE_CUSTOM,
            (currentTextSource == TEXT_SOURCE_CUSTOM) 
                ? (isRussianLanguage ? L"Мои" : L"Custom")
                : (isRussianLanguage ? L"Станд." : L"Default"));
    }
    
    // Кнопка назад
    RECT backBtn = {20, clientRect.bottom - 70, 220, clientRect.bottom - 20};
    DrawButton(hdc, backBtn, currentLocale->buttonBack);
    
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
    
    HFONT textFont = CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    
    int centerX = clientRect.right / 2;
    int startY = 30;
    
    // Заголовок
    RECT titleRect = {0, startY, clientRect.right, startY + 40};
    SelectObject(hdc, titleFont);
    DrawText(hdc, currentLocale->addTextTitle, -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    startY += 60;
    
    // Левая часть - ввод нового текста
    int leftWidth = clientRect.right / 2 - 30;
    
    SelectObject(hdc, textFont);
    RECT hintRect = {20, startY, leftWidth, startY + 25};
    DrawText(hdc, currentLocale->addTextHint, -1, &hintRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    
    startY += 35;
    
    // Рамка для ввода текста
    RECT inputRect = {20, startY, leftWidth, startY + 150};
    HBRUSH inputBrush = CreateSolidBrush(GetButtonColor());
    HPEN inputPen = CreatePen(PS_SOLID, 2, GetBorderColor());
    SelectObject(hdc, inputBrush);
    SelectObject(hdc, inputPen);
    RoundRect(hdc, inputRect.left, inputRect.top, inputRect.right, inputRect.bottom, 10, 10);
    
    // Отображение введенного текста
    RECT textRect = {inputRect.left + 10, inputRect.top + 10, inputRect.right - 10, inputRect.bottom - 10};
    HFONT inputFont = CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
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
        LineTo(hdc, textRect.left + textSize.cx, textRect.top + 22);
        DeleteObject(cursorPen);
    }
    
    // Кнопка сохранить
    RECT saveBtn = {20, inputRect.bottom + 20, leftWidth, inputRect.bottom + 60};
    DrawButton(hdc, saveBtn, currentLocale->buttonSave);
    
    // Правая часть - список сохраненных текстов
    int rightX = clientRect.right / 2 + 10;
    int rightWidth = clientRect.right - rightX - 20;
    
    SelectObject(hdc, textFont);
    RECT listTitleRect = {rightX, 90, clientRect.right - 20, 115};
    DrawText(hdc, currentLocale->customTextsTitle, -1, &listTitleRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    
    // Список текстов (меньше высота элементов, больше шрифт)
    int listY = 125;
    int itemHeight = 60; // Уменьшено с 80
    int maxItems = (clientRect.bottom - listY - 80) / itemHeight;
    
    if (customTexts.empty()) {
        SelectObject(hdc, textFont);
        SetTextColor(hdc, isDarkTheme ? RGB(150, 150, 160) : RGB(120, 120, 120));
        RECT emptyRect = {rightX, listY + 50, clientRect.right - 20, listY + 80};
        DrawText(hdc, currentLocale->noCustomTexts, -1, &emptyRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        SetTextColor(hdc, GetTextColor());
    } else {
        HFONT listFont = CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        
        for (size_t i = 0; i < customTexts.size() && i < (size_t)maxItems; i++) {
            int itemY = listY + i * itemHeight;
            
            // Рамка элемента
            RECT itemRect = {rightX, itemY, clientRect.right - 20, itemY + itemHeight - 10};
            HBRUSH itemBrush = CreateSolidBrush(GetButtonColor());
            HPEN itemPen = CreatePen(PS_SOLID, 1, GetBorderColor());
            SelectObject(hdc, itemBrush);
            SelectObject(hdc, itemPen);
            RoundRect(hdc, itemRect.left, itemRect.top, itemRect.right, itemRect.bottom, 8, 8);
            
            // Текст (обрезанный, больший шрифт)
            RECT textDisplayRect = {itemRect.left + 10, itemRect.top + 5, itemRect.right - 80, itemRect.bottom - 5};
            SelectObject(hdc, listFont);
            SetTextColor(hdc, GetTextColor());
            
            std::wstring displayText = customTexts[i];
            if (displayText.length() > 40) {
                displayText = displayText.substr(0, 40) + L"...";
            }
            DrawText(hdc, displayText.c_str(), -1, &textDisplayRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            
            // Кнопка удалить
            RECT deleteBtn = {itemRect.right - 70, itemRect.top + 8, itemRect.right - 10, itemRect.bottom - 8};
            HBRUSH deleteBrush = CreateSolidBrush(RGB(200, 50, 50));
            SelectObject(hdc, deleteBrush);
            RoundRect(hdc, deleteBtn.left, deleteBtn.top, deleteBtn.right, deleteBtn.bottom, 5, 5);
            
            HFONT smallFont = CreateFont(13, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
            SelectObject(hdc, smallFont);
            SetTextColor(hdc, RGB(255, 255, 255));
            DrawText(hdc, currentLocale->buttonDelete, -1, &deleteBtn, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            
            DeleteObject(itemBrush);
            DeleteObject(itemPen);
            DeleteObject(deleteBrush);
            DeleteObject(smallFont);
        }
        
        DeleteObject(listFont);
    }
    
    // Кнопка назад
    RECT backBtn = {centerX - 100, clientRect.bottom - 60, centerX + 100, clientRect.bottom - 20};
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
    int btnWidth = 300;
    int btnHeight = 60;
    int spacing = 20;
    int totalHeight = btnHeight * 3 + spacing * 2;
    int startY = centerY - totalHeight / 2;
    
    if (currentState == STATE_MAIN_MENU) {
        // Кнопка Start
        if (x >= centerX - btnWidth/2 && x <= centerX + btnWidth/2 && y >= startY && y <= startY + btnHeight) {
            currentState = STATE_TRAINER;
            GenerateRandomText();
            InvalidateRect(hwndMain, NULL, TRUE);
        }
        // Кнопка Statistics
        else if (x >= centerX - btnWidth/2 && x <= centerX + btnWidth/2 && y >= startY + btnHeight + spacing && y <= startY + btnHeight*2 + spacing) {
            currentState = STATE_STATISTICS;
            InvalidateRect(hwndMain, NULL, TRUE);
        }
        // Кнопка Add Text
        else if (x >= centerX - btnWidth/2 && x <= centerX + btnWidth/2 && y >= startY + btnHeight*2 + spacing*2 && y <= startY + btnHeight*3 + spacing*2) {
            currentState = STATE_ADD_TEXT;
            inputBuffer.clear();
            InvalidateRect(hwndMain, NULL, TRUE);
        }
        // Триггер темы
        else if (x >= 20 && x <= 80 && y >= clientRect.bottom - 65 && y <= clientRect.bottom - 35) {
            isDarkTheme = !isDarkTheme;
            InvalidateRect(hwndMain, NULL, TRUE);
        }
        // Кнопка языка
        else if (x >= 100 && x <= 200 && y >= clientRect.bottom - 70 && y <= clientRect.bottom - 30) {
            isRussianLanguage = !isRussianLanguage;
            currentLocale = isRussianLanguage ? &russianStrings : &englishStrings;
            InvalidateRect(hwndMain, NULL, TRUE);
        }
        // Кнопка Exit
        else if (x >= clientRect.right - 120 && x <= clientRect.right - 20 && y >= clientRect.bottom - 70 && y <= clientRect.bottom - 30) {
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
        // Триггер выбора источника текстов
        if (!customTexts.empty() && x >= clientRect.right - 180 && x <= clientRect.right - 120 && y >= 20 && y <= 50) {
            currentTextSource = (currentTextSource == TEXT_SOURCE_DEFAULT) ? TEXT_SOURCE_CUSTOM : TEXT_SOURCE_DEFAULT;
            GenerateRandomText();
            InvalidateRect(hwndMain, NULL, TRUE);
        }
        // Кнопка Back
        else if (x >= 20 && x <= 220 && y >= clientRect.bottom - 70 && y <= clientRect.bottom - 20) {
            currentState = STATE_MAIN_MENU;
            InvalidateRect(hwndMain, NULL, TRUE);
        }
    }
    else if (currentState == STATE_ADD_TEXT) {
        int leftWidth = clientRect.right / 2 - 30;
        int rightX = clientRect.right / 2 + 10;
        
        // Кнопка Save (inputRect.bottom = 125 + 150 = 275, кнопка на 295-335)
        if (x >= 20 && x <= leftWidth && y >= 295 && y <= 335) {
            if (!inputBuffer.empty()) {
                customTexts.push_back(inputBuffer);
                SaveCustomTexts();
                inputBuffer.clear();
                MessageBox(hwndMain, 
                    isRussianLanguage ? L"Текст сохранен!" : L"Text saved!",
                    L"Kostik Trainer", 
                    MB_OK | MB_ICONINFORMATION);
                InvalidateRect(hwndMain, NULL, TRUE);
            }
        }
        // Кнопка Back
        else if (x >= centerX - 100 && x <= centerX + 100 && y >= clientRect.bottom - 60 && y <= clientRect.bottom - 20) {
            currentState = STATE_MAIN_MENU;
            inputBuffer.clear();
            InvalidateRect(hwndMain, NULL, TRUE);
        }
        // Кнопки удаления текстов
        else {
            int listY = 125;
            int itemHeight = 60; // Обновлено
            int maxItems = (clientRect.bottom - listY - 80) / itemHeight;
            
            for (size_t i = 0; i < customTexts.size() && i < (size_t)maxItems; i++) {
                int itemY = listY + i * itemHeight;
                RECT deleteBtn = {clientRect.right - 90, itemY + 8, clientRect.right - 30, itemY + itemHeight - 18};
                
                if (x >= deleteBtn.left && x <= deleteBtn.right && y >= deleteBtn.top && y <= deleteBtn.bottom) {
                    // Удаляем текст
                    customTexts.erase(customTexts.begin() + i);
                    SaveCustomTexts();
                    InvalidateRect(hwndMain, NULL, TRUE);
                    break;
                }
            }
        }
    }
}

// Обработка ввода с клавиатуры
void HandleKeyPress(WPARAM wParam) {
    if (currentState == STATE_TRAINER && trainingActive) {
        if (wParam == VK_BACK) {
            if (!typedText.empty()) {
                typedText.pop_back();
                lastCharWasCorrect = true; // Сбрасываем флаг ошибки при удалении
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
                // Проверяем, правильный ли символ
                wchar_t expectedChar = targetText[typedText.length()];
                if (ch == expectedChar) {
                    // Правильный символ - добавляем
                    typedText += ch;
                    lastCharWasCorrect = true;
                    InvalidateRect(hwndMain, NULL, TRUE);
                } else {
                    // Неправильный символ - помечаем что была ошибка на этой позиции
                    if (typedText.length() < charHadError.size()) {
                        charHadError[typedText.length()] = true;
                    }
                    lastCharWasCorrect = false;
                    InvalidateRect(hwndMain, NULL, TRUE);
                }
            }
        }
        // Поддержка кириллицы
        else if (ch >= 0x0400 && ch <= 0x04FF) {
            if (typedText.length() < targetText.length()) {
                // Проверяем, правильный ли символ
                wchar_t expectedChar = targetText[typedText.length()];
                if (ch == expectedChar) {
                    // Правильный символ - добавляем
                    typedText += ch;
                    lastCharWasCorrect = true;
                    InvalidateRect(hwndMain, NULL, TRUE);
                } else {
                    // Неправильный символ - помечаем что была ошибка на этой позиции
                    if (typedText.length() < charHadError.size()) {
                        charHadError[typedText.length()] = true;
                    }
                    lastCharWasCorrect = false;
                    InvalidateRect(hwndMain, NULL, TRUE);
                }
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
        SetTimer(hwnd, 1, 400, NULL); // Таймер для мигания текущего символа (400ms)
        return 0;
        
    case WM_TIMER:
        if (currentState == STATE_TRAINER && trainingActive) {
            // Переключаем состояние мигания
            currentCharBold = !currentCharBold;
            InvalidateRect(hwnd, NULL, FALSE); // FALSE чтобы не стирать фон
        }
        else if (currentState == STATE_ADD_TEXT) {
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return 0;
        
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        
        RECT clientRect;
        GetClientRect(hwnd, &clientRect);
        
        // Двойная буферизация для устранения мигания
        HDC hdcMem = CreateCompatibleDC(hdc);
        HBITMAP hbmMem = CreateCompatibleBitmap(hdc, clientRect.right, clientRect.bottom);
        HBITMAP hbmOld = (HBITMAP)SelectObject(hdcMem, hbmMem);
        
        // Рисуем в буфер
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
        
        // Копируем буфер на экран одной операцией
        BitBlt(hdc, 0, 0, clientRect.right, clientRect.bottom, hdcMem, 0, 0, SRCCOPY);
        
        // Очистка
        SelectObject(hdcMem, hbmOld);
        DeleteObject(hbmMem);
        DeleteDC(hdcMem);
        
        EndPaint(hwnd, &ps);
        return 0;
    }
    
    case WM_ERASEBKGND:
        // Не стираем фон, чтобы избежать мигания
        return 1;
    
    case WM_SIZE:
        // Перерисовка при изменении размера окна (FALSE чтобы не стирать фон - двойная буферизация)
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    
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
