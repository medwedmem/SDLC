// TrainRules.h — правила движения поездов на вокзале (допустимые смены состояния).
#pragma once

#include "Models.h"

class TrainRules {
public:
    // Прибытие отмечается для поездов, которые прибывают на вокзал и ещё не прибыли.
    static bool canArrive(const Train& t);
    // Отправление: поезд отправляется с вокзала; транзитный поезд должен сначала прибыть.
    static bool canDepart(const Train& t);
    // Задержка допускается до прибытия (или до отправления у формируемого поезда).
    static bool canDelay(const Train& t);
    // Отмена — только до прибытия и отправления.
    static bool canCancel(const Train& t);
    // Ожидаемое время с учётом задержки.
    static std::wstring expectedArrival(const Train& t);
    static std::wstring expectedDeparture(const Train& t);
    // Время стоянки транзитного поезда, мин (-1 — не транзитный).
    static int stopMinutes(const Train& t);
};
