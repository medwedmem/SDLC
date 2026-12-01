// test_core.cpp — модульные тесты логики (без графического интерфейса).
// Сборка: g++ -std=c++17 -Iinclude tests/test_core.cpp src/Models.cpp src/TrainRules.cpp
//         src/TicketOffice.cpp src/Timetable.cpp src/CsvStorage.cpp -o build/tests.exe
#include "CsvStorage.h"
#include "TicketOffice.h"
#include "Timetable.h"
#include "TrainRules.h"

#include <cstdio>

static int failed = 0, passed = 0;
#define CHECK(cond) do { if (cond) ++passed; else { ++failed; std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); } } while (0)

static Train make(const wchar_t* arr, const wchar_t* dep, int seats) {
    Train t;
    t.number = L"701Б"; t.from = L"Брест"; t.to = L"Гомель";
    t.arrival = arr; t.departure = dep; t.seats = seats;
    return t;
}

int main() {
    // TC-01: проверка времени и номера поезда
    CHECK(Validator::isValidTime(L"09:05"));
    CHECK(Validator::isValidTime(L"23:59"));
    CHECK(!Validator::isValidTime(L"24:00"));
    CHECK(!Validator::isValidTime(L"9:05"));
    CHECK(Validator::isValidNumber(L"701Б"));
    CHECK(Validator::isValidNumber(L"6502"));
    CHECK(!Validator::isValidNumber(L"Б701"));
    CHECK(!Validator::isValidNumber(L"12345"));
    // TC-02: арифметика времени
    CHECK(Validator::addMinutes(L"23:50", 15) == L"00:05");
    CHECK(Validator::minutes(L"01:30") == 90);
    // TC-03: правила движения транзитного поезда
    Timetable tt;
    int id = tt.add(make(L"09:20", L"09:42", 100));
    CHECK(TrainRules::stopMinutes(*tt.findById(id)) == 22);
    CHECK(!tt.markDeparted(id));                 // транзитный: сначала прибытие
    CHECK(tt.setDelay(id, 10));
    CHECK(tt.findById(id)->status == TrainStatus::Delayed);
    CHECK(TrainRules::expectedArrival(*tt.findById(id)) == L"09:30");
    CHECK(tt.markArrived(id));
    CHECK(!tt.cancel(id));                       // после прибытия отмена невозможна
    CHECK(tt.markDeparted(id));
    CHECK(tt.findById(id)->status == TrainStatus::Departed);
    // TC-04: формируемый на вокзале поезд и касса
    int d = tt.add(make(L"", L"17:48", 10));
    CHECK(!tt.markArrived(d));
    CHECK(tt.sellTickets(d, 8));
    CHECK(!tt.sellTickets(d, 3));                // мест не хватает
    CHECK(tt.refundTickets(d, 2));
    CHECK(tt.findById(d)->freeSeats() == 4);
    CHECK(TicketOffice::occupancy(*tt.findById(d)) == 60);
    CHECK(tt.cancel(d));
    CHECK(!tt.sellTickets(d, 1));                // рейс отменён
    // TC-05: прибывающий (конечный) поезд — продажи нет
    int a = tt.add(make(L"07:15", L"", 0));
    CHECK(!TicketOffice::canSell(*tt.findById(a)));
    CHECK(!tt.markDeparted(a));
    CHECK(tt.markArrived(a));
    // TC-06: поиск без учёта регистра и сортировка по времени
    Filter f; f.text = L"гомель";
    CHECK(tt.query(f).size() == 3);
    CHECK(tt.query(Filter{}).front()->sortKey() == L"07:15");
    // TC-07: табло не показывает отправленные
    CHECK(tt.board().size() == 2);
    // TC-08: сохранение и загрузка CSV
    CsvStorage st(L"build/test_timetable.csv");
    auto demo = CsvStorage::demoData();
    CHECK(st.save(demo));
    std::vector<Train> loaded;
    CHECK(st.load(loaded));
    CHECK(loaded.size() == demo.size());
    CHECK(loaded[2].number == demo[2].number && loaded[2].to == demo[2].to);
    CHECK(loaded[4].status == TrainStatus::Delayed && loaded[4].delay == 15);

    std::printf("passed: %d, failed: %d\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
