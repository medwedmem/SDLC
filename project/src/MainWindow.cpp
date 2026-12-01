// MainWindow.cpp — главное окно приложения «Вокзал: учёт поездов».
#include "MainWindow.h"
#include "Dialogs.h"
#include "TicketOffice.h"
#include "TrainRules.h"

#include <commctrl.h>

#include <sstream>

namespace {
enum {
    IDC_LIST = 1000, IDC_SEARCH, IDC_STATUS_FILTER, IDC_TYPE_FILTER,
    IDC_ADD = 1100, IDC_EDIT, IDC_DELETE, IDC_ARRIVED, IDC_DEPARTED, IDC_DELAY, IDC_CANCEL, IDC_TICKETS,
    IDC_BOARD, IDC_STATS
};
const int kHeader = 84;     // шапка с орнаментом
const int kSide = 222;

const wchar_t* kButtonText[10] = {
    L"Добавить рейс", L"Изменить", L"Удалить", L"Прибыл", L"Отправлен",
    L"Задержка", L"Отменить рейс", L"Касса", L"Табло", L"Статистика"
};

void addColumn(HWND list, int index, const wchar_t* text, int width, int fmt = LVCFMT_LEFT) {
    LVCOLUMNW col = {};
    col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM | LVCF_FMT;
    col.fmt = fmt;
    col.pszText = const_cast<wchar_t*>(text);
    col.cx = width;
    col.iSubItem = index;
    ListView_InsertColumn(list, index, &col);
}

void setCell(HWND list, int row, int col, const std::wstring& text) {
    ListView_SetItemText(list, row, col, const_cast<wchar_t*>(text.c_str()));
}
}  // namespace

MainWindow::MainWindow(Timetable& model, CsvStorage& storage) : model_(model), storage_(storage) {
    model_.addListener(this);
}

bool MainWindow::create(HINSTANCE inst, int show) {
    WNDCLASSW wc = {};
    wc.lpfnWndProc = proc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wc.hbrBackground = Theme::backBrush();
    wc.lpszClassName = L"StationMainWindow";
    RegisterClassW(&wc);
    hwnd_ = CreateWindowExW(0, wc.lpszClassName, L"Вокзал — учёт прибытия и отправления поездов",
                            WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT, 1400, 740,
                            nullptr, nullptr, inst, this);
    if (!hwnd_) return false;
    ShowWindow(hwnd_, show);
    UpdateWindow(hwnd_);
    return true;
}

LRESULT CALLBACK MainWindow::proc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    MainWindow* self = reinterpret_cast<MainWindow*>(GetWindowLongPtrW(h, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        self = static_cast<MainWindow*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        self->hwnd_ = h;
        SetWindowLongPtrW(h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    if (self) return self->handle(msg, wp, lp);
    return DefWindowProcW(h, msg, wp, lp);
}

LRESULT MainWindow::handle(UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_CREATE:
            createControls();
            refreshList();
            return 0;
        case WM_SIZE:
            layout(LOWORD(lp), HIWORD(lp));
            return 0;
        case WM_GETMINMAXINFO: {
            auto* mmi = reinterpret_cast<MINMAXINFO*>(lp);
            mmi->ptMinTrackSize = {1100, 700};
            return 0;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd_, &ps);
            paintHeader(dc);
            EndPaint(hwnd_, &ps);
            return 0;
        }
        case WM_DRAWITEM:
            Theme::drawButton(reinterpret_cast<DRAWITEMSTRUCT*>(lp));
            return TRUE;
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX:
            return Theme::handleCtlColor(msg, wp);
        case WM_NOTIFY: {
            auto* hdr = reinterpret_cast<NMHDR*>(lp);
            if (hdr->idFrom != IDC_LIST) break;
            if (hdr->code == LVN_ITEMCHANGED) {
                updateButtons();
                updateDetails();
            } else if (hdr->code == NM_DBLCLK) {
                onEdit();
            } else if (hdr->code == NM_CUSTOMDRAW) {
                auto* cd = reinterpret_cast<NMLVCUSTOMDRAW*>(lp);
                if (cd->nmcd.dwDrawStage == CDDS_PREPAINT) return CDRF_NOTIFYITEMDRAW;
                if (cd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
                    const Train* t = model_.findById(static_cast<int>(cd->nmcd.lItemlParam));
                    cd->clrText = Theme::kText;
                    cd->clrTextBk = Theme::kField;
                    int idx = static_cast<int>(cd->nmcd.dwItemSpec);
                    if (ListView_GetItemState(list_, idx, LVIS_SELECTED)) {
                        cd->nmcd.uItemState &= ~CDIS_SELECTED;   // выделение рисуется цветами темы
                        cd->clrText = Theme::kWhite;
                        cd->clrTextBk = Theme::kNavy;
                    } else if (t) {
                        switch (t->status) {
                            case TrainStatus::Delayed:   cd->clrTextBk = Theme::kRowDelay; break;
                            case TrainStatus::Cancelled: cd->clrTextBk = Theme::kRowCancel; break;
                            case TrainStatus::Departed:  cd->clrTextBk = Theme::kRowDone; break;
                            case TrainStatus::Arrived:   cd->clrTextBk = Theme::kRowArrive; break;
                            default: break;
                        }
                    }
                    return CDRF_DODEFAULT;
                }
            }
            break;
        }
        case WM_COMMAND: {
            int id = LOWORD(wp), code = HIWORD(wp);
            if (id == IDC_SEARCH && code == EN_CHANGE) refreshList();
            else if ((id == IDC_STATUS_FILTER || id == IDC_TYPE_FILTER) && code == CBN_SELCHANGE) refreshList();
            else if (id == IDC_ADD) onAdd();
            else if (id == IDC_EDIT) onEdit();
            else if (id == IDC_DELETE) onDelete();
            else if (id == IDC_ARRIVED) onArrived();
            else if (id == IDC_DEPARTED) onDeparted();
            else if (id == IDC_DELAY) onDelay();
            else if (id == IDC_CANCEL) onCancel();
            else if (id == IDC_TICKETS) onTickets();
            else if (id == IDC_BOARD) onBoard();
            else if (id == IDC_STATS) onStatistics();
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd_, msg, wp, lp);
}

void MainWindow::createControls() {
    for (int i = 0; i < 10; ++i) {
        buttons_[i] = Theme::button(hwnd_, kButtonText[i], IDC_ADD + i, 0, 0, 10, 10);
    }
    labels_[0] = Theme::label(hwnd_, L"Поезд, станция:", 0, 0, 10, 10);
    labels_[1] = Theme::label(hwnd_, L"Состояние:", 0, 0, 10, 10);
    labels_[2] = Theme::label(hwnd_, L"Категория:", 0, 0, 10, 10);
    search_ = Theme::edit(hwnd_, IDC_SEARCH, 0, 0, 10, 10);
    statusFilter_ = Theme::combo(hwnd_, IDC_STATUS_FILTER, 0, 0, 10, 300);
    typeFilter_ = Theme::combo(hwnd_, IDC_TYPE_FILTER, 0, 0, 10, 300);
    SendMessageW(statusFilter_, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Все"));
    for (int s = 0; s <= 4; ++s) {
        std::wstring t = statusName(static_cast<TrainStatus>(s));
        SendMessageW(statusFilter_, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(t.c_str()));
    }
    SendMessageW(statusFilter_, CB_SETCURSEL, 0, 0);
    SendMessageW(typeFilter_, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Все"));
    for (int k = 0; k <= 3; ++k) {
        std::wstring t = typeName(static_cast<TrainType>(k));
        SendMessageW(typeFilter_, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(t.c_str()));
    }
    SendMessageW(typeFilter_, CB_SETCURSEL, 0, 0);

    list_ = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
                            WS_CHILD | WS_VISIBLE | WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                            0, 0, 10, 10, hwnd_, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_LIST)),
                            nullptr, nullptr);
    ListView_SetExtendedListViewStyle(list_, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
    SendMessageW(list_, WM_SETFONT, reinterpret_cast<WPARAM>(Theme::uiFont()), TRUE);
    ListView_SetBkColor(list_, Theme::kField);
    ListView_SetTextBkColor(list_, Theme::kField);
    ListView_SetTextColor(list_, Theme::kText);
    addColumn(list_, 0, L"Поезд", 62);
    addColumn(list_, 1, L"Маршрут", 255);
    addColumn(list_, 2, L"Категория", 140);
    addColumn(list_, 3, L"Прибытие", 84, LVCFMT_CENTER);
    addColumn(list_, 4, L"Отправление", 104, LVCFMT_CENTER);
    addColumn(list_, 5, L"Пл./путь", 72, LVCFMT_CENTER);
    addColumn(list_, 6, L"Состояние", 178);
    addColumn(list_, 7, L"Мест", 56, LVCFMT_RIGHT);
    addColumn(list_, 8, L"Продано", 76, LVCFMT_RIGHT);
    addColumn(list_, 9, L"Свободно", 82, LVCFMT_RIGHT);

    details_ = Theme::label(hwnd_, L"", 0, 0, 10, 10);
    counter_ = Theme::label(hwnd_, L"", 0, 0, 10, 10);
    SendMessageW(counter_, WM_SETFONT, reinterpret_cast<WPARAM>(Theme::boldFont()), TRUE);
}

void MainWindow::layout(int width, int height) {
    int y = kHeader + 16;
    for (int i = 0; i < 10; ++i) {
        if (i == 3 || i == 7 || i == 8) y += 14;   // группы: расписание, движение, касса, сводка
        MoveWindow(buttons_[i], 16, y, kSide - 32, 36, TRUE);
        y += 43;
    }
    int x = kSide;
    int top = kHeader + 14;
    MoveWindow(labels_[0], x, top + 4, 118, 22, TRUE);
    MoveWindow(search_, x + 120, top, 220, 28, TRUE);
    MoveWindow(labels_[1], x + 360, top + 4, 90, 22, TRUE);
    MoveWindow(statusFilter_, x + 452, top, 170, 300, TRUE);
    MoveWindow(labels_[2], x + 642, top + 4, 88, 22, TRUE);
    MoveWindow(typeFilter_, x + 732, top, 210, 300, TRUE);
    int listTop = top + 42;
    int listBottom = height - 76;
    MoveWindow(list_, x, listTop, width - x - 16, listBottom - listTop, TRUE);
    MoveWindow(details_, x, listBottom + 8, width - x - 16, 44, TRUE);
    MoveWindow(counter_, 16, height - 34, kSide - 20, 24, TRUE);
    InvalidateRect(hwnd_, nullptr, TRUE);
}

void MainWindow::paintHeader(HDC dc) {
    RECT rc;
    GetClientRect(hwnd_, &rc);
    RECT head = {0, 0, rc.right, kHeader - 20};
    FillRect(dc, &head, Theme::navyBrush());
    // полосы цветов флага и орнамент
    RECT red = {0, kHeader - 20, rc.right, kHeader - 14};
    HBRUSH r = CreateSolidBrush(Theme::kRed);
    FillRect(dc, &red, r);
    DeleteObject(r);
    Theme::drawOrnament(dc, 0, kHeader - 14, rc.right);
    RECT green = {0, kHeader - 2, rc.right, kHeader + 2};
    HBRUSH g = CreateSolidBrush(Theme::kGreen);
    FillRect(dc, &green, g);
    DeleteObject(g);

    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, Theme::kWhite);
    HGDIOBJ old = SelectObject(dc, Theme::titleFont());
    RECT t = {20, 6, rc.right - 20, 38};
    DrawTextW(dc, L"ЖЕЛЕЗНОДОРОЖНЫЙ ВОКЗАЛ", -1, &t, DT_LEFT | DT_SINGLELINE);
    SelectObject(dc, Theme::uiFont());
    RECT s = {22, 38, rc.right - 20, kHeader - 22};
    DrawTextW(dc, L"Минск-Пассажирский · учёт прибытия и отправления поездов, расписание и билеты", -1, &s,
              DT_LEFT | DT_SINGLELINE);
    std::wstring clock = todayString() + L"   " + nowTime();
    RECT d = {rc.right - 260, 20, rc.right - 20, 44};
    SelectObject(dc, Theme::boldFont());
    DrawTextW(dc, clock.c_str(), -1, &d, DT_RIGHT | DT_SINGLELINE);
    SelectObject(dc, old);
}

Filter MainWindow::currentFilter() const {
    Filter f;
    f.text = Validator::trim(Theme::getText(search_));
    f.status = static_cast<int>(SendMessageW(statusFilter_, CB_GETCURSEL, 0, 0)) - 1;
    f.type = static_cast<int>(SendMessageW(typeFilter_, CB_GETCURSEL, 0, 0)) - 1;
    return f;
}

int MainWindow::selectedId() const {
    int row = ListView_GetNextItem(list_, -1, LVNI_SELECTED);
    if (row < 0) return -1;
    LVITEMW it = {};
    it.mask = LVIF_PARAM;
    it.iItem = row;
    ListView_GetItem(list_, &it);
    return static_cast<int>(it.lParam);
}

void MainWindow::refreshList() {
    int keep = selectedId();
    SendMessageW(list_, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(list_);
    auto rows = model_.query(currentFilter());
    for (size_t i = 0; i < rows.size(); ++i) {
        const Train* t = rows[i];
        LVITEMW it = {};
        it.mask = LVIF_TEXT | LVIF_PARAM;
        it.iItem = static_cast<int>(i);
        it.pszText = const_cast<wchar_t*>(t->number.c_str());
        it.lParam = t->id;
        int row = ListView_InsertItem(list_, &it);
        std::wstring status = statusName(t->status);
        if (t->delay > 0 && t->status != TrainStatus::Departed && t->status != TrainStatus::Cancelled) {
            status += L" (+" + std::to_wstring(t->delay) + L" мин)";
        }
        setCell(list_, row, 1, t->route());
        setCell(list_, row, 2, shortTypeName(t->type));
        setCell(list_, row, 3, t->arrivesHere() ? t->arrival : L"—");
        setCell(list_, row, 4, t->departsHere() ? t->departure : L"—");
        setCell(list_, row, 5, std::to_wstring(t->platform) + L" / " + std::to_wstring(t->track));
        setCell(list_, row, 6, status);
        setCell(list_, row, 7, t->departsHere() ? std::to_wstring(t->seats) : L"—");
        setCell(list_, row, 8, t->departsHere() ? std::to_wstring(t->sold) : L"—");
        setCell(list_, row, 9, t->departsHere() ? std::to_wstring(t->freeSeats()) : L"—");
        if (t->id == keep) ListView_SetItemState(list_, row, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    }
    SendMessageW(list_, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(list_, nullptr, TRUE);
    std::wstring cnt = L"Рейсов: " + std::to_wstring(rows.size()) + L" из " + std::to_wstring(model_.all().size());
    SetWindowTextW(counter_, cnt.c_str());
    updateButtons();
    updateDetails();
}

void MainWindow::updateButtons() {
    const Train* t = model_.findById(selectedId());
    bool has = t != nullptr;
    EnableWindow(buttons_[1], has);
    EnableWindow(buttons_[2], has);
    EnableWindow(buttons_[3], has && TrainRules::canArrive(*t));
    EnableWindow(buttons_[4], has && TrainRules::canDepart(*t));
    EnableWindow(buttons_[5], has && TrainRules::canDelay(*t));
    EnableWindow(buttons_[6], has && TrainRules::canCancel(*t));
    EnableWindow(buttons_[7], has && t->departsHere() && t->status != TrainStatus::Departed);
}

void MainWindow::updateDetails() {
    const Train* t = model_.findById(selectedId());
    if (!t) {
        SetWindowTextW(details_, L"Выберите рейс в таблице. Двойной щелчок — редактирование рейса.");
        return;
    }
    std::wstringstream ss;
    ss << L"Поезд № " << t->number << L" " << t->route() << L", " << typeName(t->type) << L".\n";
    int stop = TrainRules::stopMinutes(*t);
    if (stop >= 0) ss << L"Транзит, стоянка " << stop << L" мин. ";
    else if (!t->arrivesHere()) ss << L"Отправляется с вокзала. ";
    else ss << L"Прибывает на вокзал (конечная). ";
    if (t->status == TrainStatus::Delayed) {
        ss << L"Ожидается: " << (t->arrivesHere() ? TrainRules::expectedArrival(*t) : TrainRules::expectedDeparture(*t))
           << L". ";
    }
    if (t->departsHere()) ss << L"Заполненность " << TicketOffice::occupancy(*t) << L" %.";
    SetWindowTextW(details_, ss.str().c_str());
}

void MainWindow::onTimetableChanged() {
    if (!storage_.save(model_.all())) {
        MessageBoxW(hwnd_, L"Не удалось сохранить файл расписания.", L"Ошибка", MB_OK | MB_ICONERROR);
    }
    if (list_) refreshList();
}

// ---------------------------------------------------------------------------
// Обработчики команд

void MainWindow::onAdd() {
    Train t;
    TrainDialog dlg(t);
    if (dlg.show(hwnd_, true)) model_.add(t);
}

void MainWindow::onEdit() {
    Train* p = model_.findById(selectedId());
    if (!p) return;
    Train copy = *p;
    TrainDialog dlg(copy);
    if (dlg.show(hwnd_, false)) model_.update(copy);
}

void MainWindow::onDelete() {
    Train* p = model_.findById(selectedId());
    if (!p) return;
    std::wstring q = L"Удалить рейс № " + p->number + L" " + p->route() + L"?\nОперацию нельзя отменить.";
    if (MessageBoxW(hwnd_, q.c_str(), L"Удаление", MB_YESNO | MB_ICONQUESTION) == IDYES) model_.remove(p->id);
}

void MainWindow::onArrived() {
    model_.markArrived(selectedId());
}

void MainWindow::onDeparted() {
    model_.markDeparted(selectedId());
}

void MainWindow::onDelay() {
    Train* p = model_.findById(selectedId());
    if (!p) return;
    DelayDialog dlg(*p);
    if (dlg.show(hwnd_)) model_.setDelay(p->id, dlg.minutes());
}

void MainWindow::onCancel() {
    Train* p = model_.findById(selectedId());
    if (!p) return;
    std::wstring q = L"Отменить рейс № " + p->number + L" " + p->route() + L"?";
    if (MessageBoxW(hwnd_, q.c_str(), L"Отмена рейса", MB_YESNO | MB_ICONQUESTION) == IDYES) model_.cancel(p->id);
}

void MainWindow::onTickets() {
    Train* p = model_.findById(selectedId());
    if (!p) return;
    TicketDialog dlg(*p);
    if (!dlg.show(hwnd_)) return;
    int id = p->id;
    bool ok = dlg.isSale() ? model_.sellTickets(id, dlg.count()) : model_.refundTickets(id, dlg.count());
    if (ok) {
        std::wstring msg = (dlg.isSale() ? L"Продано билетов: " : L"Возвращено билетов: ") + std::to_wstring(dlg.count());
        MessageBoxW(hwnd_, msg.c_str(), L"Касса", MB_OK | MB_ICONINFORMATION);
    }
}

void MainWindow::onBoard() {
    BoardDialog dlg(model_.board());
    dlg.show(hwnd_);
}

void MainWindow::onStatistics() {
    auto byStatus = model_.countByStatus();
    std::wstringstream ss;
    ss << L"Всего рейсов: " << model_.all().size() << L"\n\nПо состоянию:\n";
    for (int s = 0; s <= 4; ++s) {
        auto st = static_cast<TrainStatus>(s);
        ss << L"   " << statusName(st) << L": " << byStatus[st] << L"\n";
    }
    int seats = model_.totalSeats(), sold = model_.totalSold();
    ss << L"\nБилеты на отправляющиеся поезда:\n   мест: " << seats << L"\n   продано: " << sold
       << L"\n   заполненность: " << (seats > 0 ? sold * 100 / seats : 0) << L" %";
    MessageBoxW(hwnd_, ss.str().c_str(), L"Статистика", MB_OK | MB_ICONINFORMATION);
}
