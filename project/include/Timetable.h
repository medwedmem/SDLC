// Timetable.h — расписание поездов вокзала (активная модель MVC).
#pragma once

#include "Models.h"

#include <map>
#include <vector>

// Наблюдатель: представление подписывается на изменения модели.
class ITimetableListener {
public:
    virtual ~ITimetableListener() = default;
    virtual void onTimetableChanged() = 0;
};

// Условия отбора рейсов.
struct Filter {
    std::wstring text;   // Подстрока номера поезда или станции
    int status = -1;     // -1 — любой, иначе TrainStatus
    int type = -1;       // -1 — любая, иначе TrainType
};

class Timetable {
public:
    void addListener(ITimetableListener* l);

    int add(Train t);
    bool update(const Train& t);
    bool remove(int id);
    Train* findById(int id);

    // Смена состояния рейса.
    bool markArrived(int id);
    bool markDeparted(int id);
    bool setDelay(int id, int minutes);
    bool cancel(int id);

    // Касса.
    bool sellTickets(int id, int count);
    bool refundTickets(int id, int count);

    std::vector<const Train*> query(const Filter& f) const;   // Сортировка по времени
    std::vector<const Train*> board() const;                   // Табло: активные рейсы по времени
    const std::vector<Train>& all() const { return items_; }
    void replaceAll(std::vector<Train> items);

    std::map<TrainStatus, int> countByStatus() const;
    int totalSold() const;
    int totalSeats() const;

private:
    void notify();

    std::vector<Train> items_;
    std::vector<ITimetableListener*> listeners_;
    int nextId_ = 1;
};
