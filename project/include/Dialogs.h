// Dialogs.h — диалоговые окна: рейс, задержка, касса, табло.
#pragma once

#include "Models.h"
#include "Theme.h"

#include <vector>

// Добавление и редактирование рейса.
class TrainDialog : public ModalDialog {
public:
    explicit TrainDialog(Train& t) : t_(t) {}
    bool show(HWND owner, bool isNew);

protected:
    void onCreate() override;
    void onCommand(int id, int code) override;

private:
    bool validateAndSave();
    Train& t_;
    HWND fields_[8] = {};
    HWND type_ = nullptr;
};

// Ввод задержки рейса в минутах.
class DelayDialog : public ModalDialog {
public:
    explicit DelayDialog(const Train& t) : t_(t) {}
    bool show(HWND owner);
    int minutes() const { return minutes_; }

protected:
    void onCreate() override;
    void onCommand(int id, int code) override;

private:
    const Train& t_;
    HWND edit_ = nullptr;
    int minutes_ = 0;
};

// Продажа и возврат билетов.
class TicketDialog : public ModalDialog {
public:
    explicit TicketDialog(const Train& t) : t_(t) {}
    bool show(HWND owner);
    int count() const { return count_; }
    bool isSale() const { return sale_; }

protected:
    void onCreate() override;
    void onCommand(int id, int code) override;

private:
    void updateInfo();
    const Train& t_;
    HWND edit_ = nullptr;
    HWND info_ = nullptr;
    int count_ = 0;
    bool sale_ = true;
};

// Табло прибытия и отправления поездов.
class BoardDialog : public ModalDialog {
public:
    explicit BoardDialog(std::vector<const Train*> trains) : trains_(std::move(trains)) {}
    ~BoardDialog() override;
    void show(HWND owner);

protected:
    void onCreate() override;
    void onCommand(int id, int code) override;
    LRESULT onCtlColor(UINT msg, WPARAM wp, LPARAM lp) override;

private:
    std::vector<const Train*> trains_;
    HWND text_ = nullptr;
    HBRUSH brush_ = nullptr;
};
