// TicketOffice.cpp — реализация правил продажи и возврата билетов.
#include "TicketOffice.h"

bool TicketOffice::canSell(const Train& t) {
    return t.departsHere() && t.status != TrainStatus::Departed && t.status != TrainStatus::Cancelled &&
           t.freeSeats() > 0;
}

bool TicketOffice::canSell(const Train& t, int count) {
    return canSell(t) && count > 0 && count <= t.freeSeats();
}

bool TicketOffice::canRefund(const Train& t, int count) {
    return t.status != TrainStatus::Departed && count > 0 && count <= t.sold;
}

int TicketOffice::occupancy(const Train& t) {
    if (t.seats <= 0) return 0;
    return t.sold * 100 / t.seats;
}

std::wstring TicketOffice::reason(const Train& t, int count, bool sell) {
    if (count <= 0) return L"Количество билетов должно быть больше нуля.";
    if (sell) {
        if (!t.departsHere()) return L"Поезд следует до этого вокзала, продажа не производится.";
        if (t.status == TrainStatus::Departed) return L"Поезд уже отправлен.";
        if (t.status == TrainStatus::Cancelled) return L"Рейс отменён.";
        if (count > t.freeSeats()) return L"Недостаточно свободных мест: " + std::to_wstring(t.freeSeats()) + L".";
    } else {
        if (t.status == TrainStatus::Departed) return L"После отправления возврат не производится.";
        if (count > t.sold) return L"Продано только " + std::to_wstring(t.sold) + L" билетов.";
    }
    return L"";
}
