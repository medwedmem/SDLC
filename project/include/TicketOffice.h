// TicketOffice.h — правила продажи и возврата билетов на поезд.
#pragma once

#include "Models.h"

class TicketOffice {
public:
    // Продажа возможна на поезд, который отправляется с вокзала и ещё не отправлен и не отменён.
    static bool canSell(const Train& t);
    // Можно ли продать count билетов (count > 0 и не больше свободных мест).
    static bool canSell(const Train& t, int count);
    // Можно ли вернуть count билетов (не больше проданных; после отправления — нельзя).
    static bool canRefund(const Train& t, int count);
    // Заполненность поезда, %.
    static int occupancy(const Train& t);
    // Пояснение, почему операция невозможна.
    static std::wstring reason(const Train& t, int count, bool sell);
};
