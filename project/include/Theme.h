// Theme.h — оформление интерфейса в стиле белорусского железнодорожного вокзала.
#pragma once

#include <windows.h>

#include <string>

namespace Theme {

const COLORREF kBack      = RGB(232, 237, 244);  // Основной фон
const COLORREF kField     = RGB(250, 251, 253);  // Поля ввода и таблица
const COLORREF kNavy      = RGB(16, 46, 92);     // Шапка и кнопки
const COLORREF kNavyDark  = RGB(9, 28, 58);      // Нажатая кнопка, рамки
const COLORREF kWhite     = RGB(255, 255, 255);  // Текст на тёмном фоне
const COLORREF kText      = RGB(20, 28, 40);     // Основной текст
const COLORREF kRed       = RGB(200, 16, 46);    // Красная полоса (цвет флага)
const COLORREF kGreen     = RGB(0, 122, 51);     // Зелёная полоса (цвет флага)
const COLORREF kRowDelay  = RGB(255, 236, 179);  // Строка «задерживается»
const COLORREF kRowCancel = RGB(244, 199, 199);  // Строка «отменён»
const COLORREF kRowDone   = RGB(214, 219, 227);  // Строка «отправлен»
const COLORREF kRowArrive = RGB(212, 237, 218);  // Строка «прибыл»
const COLORREF kBoardBack = RGB(8, 20, 40);      // Фон табло
const COLORREF kBoardText = RGB(255, 191, 0);    // Текст табло

void init();                    // Создаёт кисти и шрифты
void release();

HBRUSH backBrush();
HBRUSH fieldBrush();
HBRUSH navyBrush();
HFONT uiFont();
HFONT boldFont();
HFONT titleFont();
HFONT boardFont();

// Полоса национального орнамента (красные ромбы на белом) под шапкой.
void drawOrnament(HDC dc, int x, int y, int width);

// Рисует кнопку со стилем BS_OWNERDRAW в тёмно-синем цвете.
void drawButton(const DRAWITEMSTRUCT* dis);

// Обработка WM_CTLCOLOR* — общие цвета подписей и полей ввода.
LRESULT handleCtlColor(UINT msg, WPARAM wParam);

// Создание элементов управления со шрифтом темы.
HWND label(HWND parent, const wchar_t* text, int x, int y, int w, int h, int id = 0);
HWND edit(HWND parent, int id, int x, int y, int w, int h, DWORD extraStyle = 0);
HWND button(HWND parent, const wchar_t* text, int id, int x, int y, int w, int h);
HWND combo(HWND parent, int id, int x, int y, int w, int h);

std::wstring getText(HWND h);

}  // namespace Theme

// Базовый класс модального окна (диалога), создаваемого без файла ресурсов.
class ModalDialog {
public:
    virtual ~ModalDialog() = default;
    // Возвращает true, если пользователь подтвердил ввод.
    bool run(HWND owner, const wchar_t* title, int width, int height);

protected:
    virtual void onCreate() = 0;
    virtual void onCommand(int id, int code) = 0;
    // Цвета элементов управления; табло переопределяет для тёмного фона.
    virtual LRESULT onCtlColor(UINT msg, WPARAM wp, LPARAM lp) {
        (void)lp;
        return Theme::handleCtlColor(msg, wp);
    }
    void close(bool accepted);

    HWND hwnd_ = nullptr;

private:
    static LRESULT CALLBACK proc(HWND h, UINT msg, WPARAM wp, LPARAM lp);
    bool done_ = false;
    bool accepted_ = false;
};
