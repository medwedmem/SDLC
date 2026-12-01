// Dialogs.cpp — реализация диалоговых окон.
#include "Dialogs.h"
#include "TicketOffice.h"
#include "TrainRules.h"

#include <commctrl.h>

#include <cwchar>
#include <sstream>

namespace {
enum { IDC_OK = 1, IDC_CANCEL = 2, IDC_FIELD = 100, IDC_TYPE = 200, IDC_COUNT = 300, IDC_SELL = 301,
       IDC_REFUND = 302 };

void error(HWND owner, const std::wstring& text) {
    MessageBoxW(owner, text.c_str(), L"Проверка данных", MB_OK | MB_ICONWARNING);
}

bool toInt(const std::wstring& s, int& v) {
    std::wstring t = Validator::trim(s);
    if (t.empty() || t.size() > 5) return false;
    for (wchar_t c : t) {
        if (c < L'0' || c > L'9') return false;
    }
    v = std::stoi(t);
    return true;
}
}  // namespace

// ---------------------------------------------------------------------------
// TrainDialog

bool TrainDialog::show(HWND owner, bool isNew) {
    return run(owner, isNew ? L"Новый рейс" : L"Редактирование рейса", 500, 428);
}

void TrainDialog::onCreate() {
    const wchar_t* captions[] = {L"Номер поезда *", L"Откуда *", L"Куда *", L"Прибытие (ЧЧ:ММ)",
                                 L"Отправление (ЧЧ:ММ)", L"Платформа *", L"Путь *", L"Мест в поезде *"};
    std::wstring values[] = {t_.number, t_.from, t_.to, t_.arrival, t_.departure,
                             std::to_wstring(t_.platform), std::to_wstring(t_.track), std::to_wstring(t_.seats)};
    int y = 16;
    for (int i = 0; i < 8; ++i) {
        if (i == 3) {   // категория поезда — между маршрутом и временем
            Theme::label(hwnd_, L"Категория *", 16, y + 3, 180, 22);
            type_ = Theme::combo(hwnd_, IDC_TYPE, 200, y, 280, 300);
            for (int k = 0; k < 4; ++k) {
                std::wstring n = typeName(static_cast<TrainType>(k));
                SendMessageW(type_, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(n.c_str()));
            }
            SendMessageW(type_, CB_SETCURSEL, static_cast<int>(t_.type), 0);
            y += 36;
        }
        Theme::label(hwnd_, captions[i], 16, y + 3, 180, 22);
        fields_[i] = Theme::edit(hwnd_, IDC_FIELD + i, 200, y, 280, 26);
        SetWindowTextW(fields_[i], values[i].c_str());
        y += 36;
    }
    SendMessageW(fields_[3], EM_SETCUEBANNER, TRUE, reinterpret_cast<LPARAM>(L"пусто — начальная станция"));
    SendMessageW(fields_[4], EM_SETCUEBANNER, TRUE, reinterpret_cast<LPARAM>(L"пусто — конечная станция"));
    Theme::button(hwnd_, L"Сохранить", IDC_OK, 250, y + 12, 110, 34);
    Theme::button(hwnd_, L"Отмена", IDC_CANCEL, 370, y + 12, 110, 34);
    SetFocus(fields_[0]);
}

void TrainDialog::onCommand(int id, int) {
    if (id == IDC_OK || id == IDOK) {
        if (validateAndSave()) close(true);
    } else if (id == IDC_CANCEL || id == IDCANCEL) {
        close(false);
    }
}

bool TrainDialog::validateAndSave() {
    std::wstring v[8];
    for (int i = 0; i < 8; ++i) v[i] = Validator::trim(Theme::getText(fields_[i]));
    if (!Validator::isValidNumber(v[0])) { error(hwnd_, L"Номер поезда: от 1 до 4 цифр и необязательная буква."); return false; }
    if (!Validator::isValidStation(v[1]) || !Validator::isValidStation(v[2])) {
        error(hwnd_, L"Станции: от 2 до 40 букв.");
        return false;
    }
    if (v[1] == v[2]) { error(hwnd_, L"Станции отправления и назначения совпадают."); return false; }
    if (v[3].empty() && v[4].empty()) { error(hwnd_, L"Укажите время прибытия или отправления."); return false; }
    if ((!v[3].empty() && !Validator::isValidTime(v[3])) || (!v[4].empty() && !Validator::isValidTime(v[4]))) {
        error(hwnd_, L"Время указывается в формате ЧЧ:ММ.");
        return false;
    }
    int platform, track, seats;
    if (!toInt(v[5], platform) || platform < 1 || platform > 6) { error(hwnd_, L"Платформа: от 1 до 6."); return false; }
    if (!toInt(v[6], track) || track < 1 || track > 12) { error(hwnd_, L"Путь: от 1 до 12."); return false; }
    if (!toInt(v[7], seats) || seats > 2000) { error(hwnd_, L"Мест: от 0 до 2000."); return false; }
    if (seats < t_.sold) { error(hwnd_, L"Мест не может быть меньше проданных билетов."); return false; }
    t_.number = v[0]; t_.from = v[1]; t_.to = v[2]; t_.arrival = v[3]; t_.departure = v[4];
    t_.platform = platform; t_.track = track; t_.seats = seats;
    t_.type = static_cast<TrainType>(SendMessageW(type_, CB_GETCURSEL, 0, 0));
    return true;
}

// ---------------------------------------------------------------------------
// DelayDialog

bool DelayDialog::show(HWND owner) {
    std::wstring title = L"Задержка поезда № " + t_.number;
    return run(owner, title.c_str(), 500, 170);
}

void DelayDialog::onCreate() {
    std::wstring info = t_.route();
    Theme::label(hwnd_, info.c_str(), 16, 14, 470, 22);
    Theme::label(hwnd_, L"Задержка, мин (0 — отменить задержку):", 16, 50, 350, 22);
    edit_ = Theme::edit(hwnd_, IDC_COUNT, 380, 46, 100, 26, ES_NUMBER);
    SetWindowTextW(edit_, std::to_wstring(t_.delay).c_str());
    Theme::button(hwnd_, L"Применить", IDC_OK, 250, 116, 110, 34);
    Theme::button(hwnd_, L"Отмена", IDC_CANCEL, 370, 116, 110, 34);
    SetFocus(edit_);
}

void DelayDialog::onCommand(int id, int) {
    if (id == IDC_OK || id == IDOK) {
        int m;
        if (!toInt(Theme::getText(edit_), m) || m > 1440) {
            error(hwnd_, L"Задержка: от 0 до 1440 мин.");
            return;
        }
        minutes_ = m;
        close(true);
    } else if (id == IDC_CANCEL || id == IDCANCEL) {
        close(false);
    }
}

// ---------------------------------------------------------------------------
// TicketDialog

bool TicketDialog::show(HWND owner) {
    std::wstring title = L"Касса — поезд № " + t_.number;
    return run(owner, title.c_str(), 460, 200);
}

void TicketDialog::onCreate() {
    HWND h = Theme::label(hwnd_, t_.route().c_str(), 16, 14, 430, 22);
    SendMessageW(h, WM_SETFONT, reinterpret_cast<WPARAM>(Theme::boldFont()), TRUE);
    info_ = Theme::label(hwnd_, L"", 16, 44, 430, 44);
    Theme::label(hwnd_, L"Количество билетов:", 16, 104, 200, 22);
    edit_ = Theme::edit(hwnd_, IDC_COUNT, 220, 100, 100, 26, ES_NUMBER);
    SetWindowTextW(edit_, L"1");
    Theme::button(hwnd_, L"Продать", IDC_SELL, 16, 148, 130, 34);
    Theme::button(hwnd_, L"Вернуть", IDC_REFUND, 156, 148, 130, 34);
    Theme::button(hwnd_, L"Закрыть", IDC_CANCEL, 316, 148, 130, 34);
    updateInfo();
    SetFocus(edit_);
}

void TicketDialog::updateInfo() {
    std::wstringstream ss;
    ss << L"Мест: " << t_.seats << L", продано: " << t_.sold << L", свободно: " << t_.freeSeats()
       << L"\nЗаполненность: " << TicketOffice::occupancy(t_) << L" %";
    SetWindowTextW(info_, ss.str().c_str());
}

void TicketDialog::onCommand(int id, int) {
    if (id == IDC_SELL || id == IDC_REFUND || id == IDOK) {
        int n;
        if (!toInt(Theme::getText(edit_), n)) n = 0;
        bool sell = id != IDC_REFUND;
        bool ok = sell ? TicketOffice::canSell(t_, n) : TicketOffice::canRefund(t_, n);
        if (!ok) {
            error(hwnd_, TicketOffice::reason(t_, n, sell));
            return;
        }
        count_ = n;
        sale_ = sell;
        close(true);
    } else if (id == IDC_CANCEL || id == IDCANCEL) {
        close(false);
    }
}

// ---------------------------------------------------------------------------
// BoardDialog

BoardDialog::~BoardDialog() {
    if (brush_) DeleteObject(brush_);
}

void BoardDialog::show(HWND owner) {
    run(owner, L"Табло прибытия и отправления", 1000, 380);
}

void BoardDialog::onCreate() {
    brush_ = CreateSolidBrush(Theme::kBoardBack);
    std::wstringstream ss;
    wchar_t line[200];
    std::swprintf(line, 200, L" %-6ls %-36ls %-6ls %-6ls %-4ls %-16ls\r\n", L"ПОЕЗД", L"МАРШРУТ", L"ПРИБ.",
                  L"ОТПР.", L"ПЛ.", L"СОСТОЯНИЕ");
    ss << line;
    ss << L" " << std::wstring(84, L'─') << L"\r\n";
    for (const Train* t : trains_) {
        std::wstring route = t->route();
        if (route.size() > 34) route = route.substr(0, 33) + L"…";
        std::wstring arr = t->arrivesHere() ? TrainRules::expectedArrival(*t) : L"—";
        std::wstring dep = t->departsHere() ? TrainRules::expectedDeparture(*t) : L"—";
        std::wstring st = statusName(t->status);
        if (t->status == TrainStatus::Delayed) st += L" " + std::to_wstring(t->delay) + L" мин";
        std::swprintf(line, 200, L" %-6ls %-36ls %-6ls %-6ls %-4d %-16ls\r\n", t->number.c_str(), route.c_str(),
                      arr.c_str(), dep.c_str(), t->platform, st.c_str());
        ss << line;
    }
    text_ = CreateWindowExW(0, L"EDIT", ss.str().c_str(),
                            WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_READONLY | WS_VSCROLL,
                            12, 12, 976, 310, hwnd_, nullptr, nullptr, nullptr);
    SendMessageW(text_, WM_SETFONT, reinterpret_cast<WPARAM>(Theme::boardFont()), TRUE);
    Theme::button(hwnd_, L"Закрыть", IDC_CANCEL, 878, 334, 110, 34);
}

void BoardDialog::onCommand(int id, int) {
    if (id == IDC_CANCEL || id == IDCANCEL || id == IDOK) close(false);
}

LRESULT BoardDialog::onCtlColor(UINT msg, WPARAM wp, LPARAM lp) {
    if (reinterpret_cast<HWND>(lp) == text_) {
        HDC dc = reinterpret_cast<HDC>(wp);
        SetTextColor(dc, Theme::kBoardText);
        SetBkColor(dc, Theme::kBoardBack);
        return reinterpret_cast<LRESULT>(brush_);
    }
    return Theme::handleCtlColor(msg, wp);
}
