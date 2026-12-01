// Timetable.cpp — реализация расписания и переходов состояний рейса.
#include "Timetable.h"
#include "TicketOffice.h"
#include "TrainRules.h"

#include <algorithm>
#include <cwctype>

namespace {
std::wstring lower(std::wstring s) {
    // towlower в локали «C» не обрабатывает кириллицу, поэтому она приводится вручную.
    for (auto& c : s) {
        if (c >= 0x0410 && c <= 0x042F) c = static_cast<wchar_t>(c + 0x20);
        else if (c == 0x0401) c = 0x0451;
        else c = static_cast<wchar_t>(towlower(c));
    }
    return s;
}

bool byTime(const Train* a, const Train* b) {
    return a->sortKey() < b->sortKey();
}
}  // namespace

void Timetable::addListener(ITimetableListener* l) {
    listeners_.push_back(l);
}

void Timetable::notify() {
    for (auto* l : listeners_) l->onTimetableChanged();
}

int Timetable::add(Train t) {
    t.id = nextId_++;
    t.status = TrainStatus::Scheduled;
    t.sold = 0;
    t.delay = 0;
    items_.push_back(t);
    notify();
    return t.id;
}

bool Timetable::update(const Train& t) {
    Train* p = findById(t.id);
    if (!p || t.seats < p->sold) return false;   // нельзя уменьшить места ниже проданных
    *p = t;
    notify();
    return true;
}

bool Timetable::remove(int id) {
    auto it = std::find_if(items_.begin(), items_.end(), [id](const Train& t) { return t.id == id; });
    if (it == items_.end()) return false;
    items_.erase(it);
    notify();
    return true;
}

Train* Timetable::findById(int id) {
    for (auto& t : items_) {
        if (t.id == id) return &t;
    }
    return nullptr;
}

bool Timetable::markArrived(int id) {
    Train* p = findById(id);
    if (!p || !TrainRules::canArrive(*p)) return false;
    p->status = TrainStatus::Arrived;
    notify();
    return true;
}

bool Timetable::markDeparted(int id) {
    Train* p = findById(id);
    if (!p || !TrainRules::canDepart(*p)) return false;
    p->status = TrainStatus::Departed;
    notify();
    return true;
}

bool Timetable::setDelay(int id, int minutes) {
    Train* p = findById(id);
    if (!p || !TrainRules::canDelay(*p) || minutes < 0 || minutes > 1440) return false;
    p->delay = minutes;
    if (p->status != TrainStatus::Arrived) {
        p->status = minutes > 0 ? TrainStatus::Delayed : TrainStatus::Scheduled;
    }
    notify();
    return true;
}

bool Timetable::cancel(int id) {
    Train* p = findById(id);
    if (!p || !TrainRules::canCancel(*p)) return false;
    p->status = TrainStatus::Cancelled;
    notify();
    return true;
}

bool Timetable::sellTickets(int id, int count) {
    Train* p = findById(id);
    if (!p || !TicketOffice::canSell(*p, count)) return false;
    p->sold += count;
    notify();
    return true;
}

bool Timetable::refundTickets(int id, int count) {
    Train* p = findById(id);
    if (!p || !TicketOffice::canRefund(*p, count)) return false;
    p->sold -= count;
    notify();
    return true;
}

std::vector<const Train*> Timetable::query(const Filter& f) const {
    std::vector<const Train*> out;
    std::wstring needle = lower(f.text);
    for (const auto& t : items_) {
        if (!needle.empty() && lower(t.number + L" " + t.route()).find(needle) == std::wstring::npos) continue;
        if (f.status >= 0 && static_cast<int>(t.status) != f.status) continue;
        if (f.type >= 0 && static_cast<int>(t.type) != f.type) continue;
        out.push_back(&t);
    }
    std::sort(out.begin(), out.end(), byTime);
    return out;
}

std::vector<const Train*> Timetable::board() const {
    std::vector<const Train*> out;
    for (const auto& t : items_) {
        if (t.status != TrainStatus::Departed) out.push_back(&t);
    }
    std::sort(out.begin(), out.end(), byTime);
    return out;
}

void Timetable::replaceAll(std::vector<Train> items) {
    items_ = std::move(items);
    nextId_ = 1;
    for (const auto& t : items_) nextId_ = std::max(nextId_, t.id + 1);
    notify();
}

std::map<TrainStatus, int> Timetable::countByStatus() const {
    std::map<TrainStatus, int> m;
    for (const auto& t : items_) ++m[t.status];
    return m;
}

int Timetable::totalSold() const {
    int s = 0;
    for (const auto& t : items_) s += t.sold;
    return s;
}

int Timetable::totalSeats() const {
    int s = 0;
    for (const auto& t : items_) {
        if (t.departsHere()) s += t.seats;
    }
    return s;
}
