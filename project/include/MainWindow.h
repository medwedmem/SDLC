// MainWindow.h — главное окно (представление и контроллер MVC).
#pragma once

#include "CsvStorage.h"
#include "Theme.h"
#include "Timetable.h"

class MainWindow : public ITimetableListener {
public:
    MainWindow(Timetable& model, CsvStorage& storage);
    bool create(HINSTANCE inst, int show);

    void onTimetableChanged() override;   // Модель изменилась — обновить таблицу и сохранить

private:
    static LRESULT CALLBACK proc(HWND h, UINT msg, WPARAM wp, LPARAM lp);
    LRESULT handle(UINT msg, WPARAM wp, LPARAM lp);

    void createControls();
    void layout(int width, int height);
    void paintHeader(HDC dc);
    void refreshList();
    void updateButtons();
    void updateDetails();
    int selectedId() const;
    Filter currentFilter() const;

    // Обработчики команд
    void onAdd();
    void onEdit();
    void onDelete();
    void onArrived();
    void onDeparted();
    void onDelay();
    void onCancel();
    void onTickets();
    void onBoard();
    void onStatistics();

    Timetable& model_;
    CsvStorage& storage_;
    HWND hwnd_ = nullptr;
    HWND list_ = nullptr;
    HWND search_ = nullptr;
    HWND statusFilter_ = nullptr;
    HWND typeFilter_ = nullptr;
    HWND details_ = nullptr;
    HWND counter_ = nullptr;
    HWND labels_[3] = {};
    HWND buttons_[10] = {};
};
