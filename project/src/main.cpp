// main.cpp — точка входа приложения «Вокзал: учёт прибытия и отправления поездов».
#include "CsvStorage.h"
#include "MainWindow.h"
#include "Theme.h"
#include "Timetable.h"

#include <windows.h>
#include <commctrl.h>

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int show) {
    INITCOMMONCONTROLSEX icc = {sizeof(icc), ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&icc);
    Theme::init();

    // Файл расписания хранится рядом с исполняемым файлом.
    wchar_t exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::wstring dir(exe);
    dir = dir.substr(0, dir.find_last_of(L"\\/") + 1);
    CsvStorage storage(dir + L"timetable.csv");

    Timetable model;
    std::vector<Train> items;
    if (!storage.load(items)) {
        if (GetFileAttributesW(storage.path().c_str()) != INVALID_FILE_ATTRIBUTES) {
            MessageBoxW(nullptr, L"Файл расписания повреждён. Будет создано новое расписание.", L"Вокзал",
                        MB_OK | MB_ICONWARNING);
        }
        items = CsvStorage::demoData();
    }

    MainWindow window(model, storage);
    if (!window.create(inst, show)) return 1;
    model.replaceAll(items);   // Оповещение модели заполнит таблицу и сохранит файл

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    Theme::release();
    return 0;
}
