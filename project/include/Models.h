// Models.h — предметная модель приложения «Вокзал: учёт поездов».
#pragma once

#include <string>

// Категория поезда (классификация пассажирских линий).
enum class TrainType {
    Regional = 0,       // Региональные линии эконом-класса
    Interregional = 1,  // Межрегиональные линии
    International = 2,  // Международные линии
    City = 3            // Городские линии
};

// Состояние рейса на вокзале (жизненный цикл записи расписания).
enum class TrainStatus {
    Scheduled = 0,  // По расписанию
    Delayed = 1,    // Задерживается
    Arrived = 2,    // Прибыл
    Departed = 3,   // Отправлен
    Cancelled = 4   // Отменён
};

// Рейс поезда через вокзал.
class Train {
public:
    int id = 0;
    std::wstring number;        // Номер поезда, например «701Б»
    std::wstring from;          // Станция отправления маршрута
    std::wstring to;            // Станция назначения маршрута
    TrainType type = TrainType::Regional;
    std::wstring arrival;       // ЧЧ:ММ; пусто — поезд формируется на вокзале
    std::wstring departure;     // ЧЧ:ММ; пусто — вокзал конечный
    int platform = 1;
    int track = 1;
    int seats = 0;              // Всего мест
    int sold = 0;               // Продано билетов
    int delay = 0;              // Задержка, мин
    TrainStatus status = TrainStatus::Scheduled;

    std::wstring route() const;           // «Брест – Минск»
    bool arrivesHere() const { return !arrival.empty(); }
    bool departsHere() const { return !departure.empty(); }
    int freeSeats() const { return seats - sold; }
    std::wstring sortKey() const;         // Время ближайшего события
};

// Проверка вводимых данных.
class Validator {
public:
    static bool isValidTime(const std::wstring& text);          // ЧЧ:ММ
    static bool isValidNumber(const std::wstring& text);        // 1–4 цифры и необязательная буква
    static bool isValidStation(const std::wstring& text);
    static std::wstring trim(const std::wstring& text);
    static int minutes(const std::wstring& time);               // ЧЧ:ММ -> минуты от полуночи
    static std::wstring addMinutes(const std::wstring& time, int delta);
};

std::wstring statusName(TrainStatus s);
std::wstring typeName(TrainType t);
std::wstring shortTypeName(TrainType t);   // Для узких столбцов таблицы
std::wstring nowTime();   // Текущее время ЧЧ:ММ
std::wstring todayString();
