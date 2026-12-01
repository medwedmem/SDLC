// CsvStorage.cpp — формат файла: одна строка на рейс, поля через «;».
#include "CsvStorage.h"

#include <windows.h>

#include <fstream>
#include <sstream>

namespace {

std::string toUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &s[0], n, nullptr, nullptr);
    return s;
}

std::wstring fromUtf8(const std::string& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], n);
    return w;
}

// Символ «;» внутри значения заменяется на «,», перевод строки — на пробел.
std::wstring clean(std::wstring v) {
    for (auto& c : v) {
        if (c == L';') c = L',';
        if (c == L'\n' || c == L'\r') c = L' ';
    }
    return v;
}

std::vector<std::wstring> split(const std::wstring& line) {
    std::vector<std::wstring> parts;
    std::wstring cur;
    for (wchar_t c : line) {
        if (c == L';') { parts.push_back(cur); cur.clear(); }
        else cur += c;
    }
    parts.push_back(cur);
    return parts;
}

const int kFieldCount = 14;

}  // namespace

bool CsvStorage::load(std::vector<Train>& out) const {
    std::ifstream in(path_.c_str(), std::ios::binary);
    if (!in) return false;
    std::string line;
    bool header = true;
    out.clear();
    try {
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (header) { header = false; continue; }   // строка заголовков
            if (line.empty()) continue;
            auto f = split(fromUtf8(line));
            if ((int)f.size() != kFieldCount) return false;
            Train t;
            t.id = std::stoi(f[0]);
            t.number = f[1]; t.from = f[2]; t.to = f[3];
            t.type = static_cast<TrainType>(std::stoi(f[4]));
            t.arrival = f[5]; t.departure = f[6];
            t.platform = std::stoi(f[7]); t.track = std::stoi(f[8]);
            t.seats = std::stoi(f[9]); t.sold = std::stoi(f[10]); t.delay = std::stoi(f[11]);
            t.status = static_cast<TrainStatus>(std::stoi(f[12]));
            out.push_back(t);
        }
    } catch (...) {
        return false;
    }
    return true;
}

bool CsvStorage::save(const std::vector<Train>& items) const {
    std::ofstream o(path_.c_str(), std::ios::binary | std::ios::trunc);
    if (!o) return false;
    o << "\xEF\xBB\xBF";  // BOM: файл корректно открывается в Excel
    o << toUtf8(L"id;Поезд;Откуда;Куда;Категория;Прибытие;Отправление;Платформа;Путь;Мест;Продано;"
                L"Задержка;Статус;v1") << "\r\n";
    for (const auto& t : items) {
        std::wstringstream ss;
        ss << t.id << L';' << clean(t.number) << L';' << clean(t.from) << L';' << clean(t.to) << L';'
           << static_cast<int>(t.type) << L';' << t.arrival << L';' << t.departure << L';' << t.platform << L';'
           << t.track << L';' << t.seats << L';' << t.sold << L';' << t.delay << L';'
           << static_cast<int>(t.status) << L";v1";
        o << toUtf8(ss.str()) << "\r\n";
    }
    return static_cast<bool>(o);
}

std::vector<Train> CsvStorage::demoData() {
    struct Row {
        const wchar_t *num, *from, *to; TrainType type; const wchar_t *arr, *dep;
        int platform, track, seats, sold, delay; TrainStatus st;
    };
    const Row rows[] = {
        {L"701Б", L"Минск-Пассажирский", L"Гомель", TrainType::Interregional, L"", L"06:52", 2, 4, 420, 388, 0,
         TrainStatus::Departed},
        {L"6502", L"Молодечно", L"Минск-Пассажирский", TrainType::Regional, L"07:15", L"", 5, 9, 0, 0, 0,
         TrainStatus::Arrived},
        {L"023Б", L"Брест-Центральный", L"Москва-Белорусская", TrainType::International, L"09:20", L"09:42",
         1, 1, 540, 312, 0, TrainStatus::Arrived},
        {L"7111", L"Минск-Пассажирский", L"Борисов", TrainType::City, L"", L"10:05", 4, 7, 300, 145, 0,
         TrainStatus::Scheduled},
        {L"705Б", L"Минск-Пассажирский", L"Витебск", TrainType::Interregional, L"", L"11:30", 3, 5, 380, 251, 15,
         TrainStatus::Delayed},
        {L"6315", L"Барановичи", L"Минск-Пассажирский", TrainType::Regional, L"12:10", L"", 5, 10, 0, 0, 0,
         TrainStatus::Scheduled},
        {L"751Б", L"Гродно", L"Могилёв", TrainType::Interregional, L"13:02", L"13:25", 2, 3, 360, 129, 0,
         TrainStatus::Scheduled},
        {L"099Б", L"Минск-Пассажирский", L"Санкт-Петербург", TrainType::International, L"", L"17:48", 1, 2,
         600, 512, 0, TrainStatus::Scheduled},
        {L"6827", L"Минск-Пассажирский", L"Осиповичи", TrainType::Regional, L"", L"18:20", 4, 8, 280, 0, 0,
         TrainStatus::Cancelled},
    };
    std::vector<Train> v;
    int id = 1;
    for (const auto& r : rows) {
        Train t;
        t.id = id++;
        t.number = r.num; t.from = r.from; t.to = r.to; t.type = r.type;
        t.arrival = r.arr; t.departure = r.dep; t.platform = r.platform; t.track = r.track;
        t.seats = r.seats; t.sold = r.sold; t.delay = r.delay; t.status = r.st;
        v.push_back(t);
    }
    return v;
}
