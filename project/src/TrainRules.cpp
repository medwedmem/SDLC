// TrainRules.cpp — реализация правил движения поездов.
#include "TrainRules.h"

namespace {
bool active(const Train& t) {
    return t.status == TrainStatus::Scheduled || t.status == TrainStatus::Delayed;
}
}  // namespace

bool TrainRules::canArrive(const Train& t) {
    return t.arrivesHere() && active(t);
}

bool TrainRules::canDepart(const Train& t) {
    if (!t.departsHere()) return false;
    if (t.arrivesHere()) return t.status == TrainStatus::Arrived;   // транзитный поезд
    return active(t);                                                 // формируется на вокзале
}

bool TrainRules::canDelay(const Train& t) {
    return active(t) || (t.status == TrainStatus::Arrived && t.departsHere());
}

bool TrainRules::canCancel(const Train& t) {
    return active(t);
}

std::wstring TrainRules::expectedArrival(const Train& t) {
    if (!t.arrivesHere()) return L"";
    return t.status == TrainStatus::Delayed ? Validator::addMinutes(t.arrival, t.delay) : t.arrival;
}

std::wstring TrainRules::expectedDeparture(const Train& t) {
    if (!t.departsHere()) return L"";
    return t.delay > 0 && t.status != TrainStatus::Departed ? Validator::addMinutes(t.departure, t.delay)
                                                            : t.departure;
}

int TrainRules::stopMinutes(const Train& t) {
    if (!t.arrivesHere() || !t.departsHere()) return -1;
    int d = Validator::minutes(t.departure) - Validator::minutes(t.arrival);
    return d < 0 ? d + 1440 : d;
}
