// Models.cpp — реализация предметной модели и проверки данных.
#include "Models.h"

#include <cstdio>
#include <ctime>
#include <cwctype>

std::wstring Train::route() const {
    return from + L" – " + to;
}

std::wstring Train::sortKey() const {
    return arrivesHere() ? arrival : departure;
}

std::wstring Validator::trim(const std::wstring& text) {
    size_t b = 0, e = text.size();
    while (b < e && iswspace(text[b])) ++b;
    while (e > b && iswspace(text[e - 1])) --e;
    return text.substr(b, e - b);
}

bool Validator::isValidTime(const std::wstring& text) {
    std::wstring t = trim(text);
    if (t.size() != 5 || t[2] != L':') return false;
    for (int i : {0, 1, 3, 4}) {
        if (!iswdigit(t[i])) return false;
    }
    int h = (t[0] - L'0') * 10 + (t[1] - L'0');
    int m = (t[3] - L'0') * 10 + (t[4] - L'0');
    return h < 24 && m < 60;
}

bool Validator::isValidNumber(const std::wstring& text) {
    std::wstring t = trim(text);
    if (t.empty() || t.size() > 5) return false;
    size_t digits = 0;
    while (digits < t.size() && iswdigit(t[digits])) ++digits;
    if (digits == 0 || digits > 4) return false;
    if (digits == t.size()) return true;
    return digits + 1 == t.size() && iswalpha(t[digits]);
}

bool Validator::isValidStation(const std::wstring& text) {
    std::wstring t = trim(text);
    if (t.size() < 2 || t.size() > 40) return false;
    for (wchar_t c : t) {
        if (!(iswalpha(c) || c == L'-' || c == L' ' || c == L'.')) return false;
    }
    return true;
}

int Validator::minutes(const std::wstring& time) {
    if (!isValidTime(time)) return -1;
    return ((time[0] - L'0') * 10 + (time[1] - L'0')) * 60 + (time[3] - L'0') * 10 + (time[4] - L'0');
}

std::wstring Validator::addMinutes(const std::wstring& time, int delta) {
    int m = minutes(time);
    if (m < 0) return time;
    m = ((m + delta) % 1440 + 1440) % 1440;
    wchar_t buf[8];
    std::swprintf(buf, 8, L"%02d:%02d", m / 60, m % 60);
    return buf;
}

std::wstring statusName(TrainStatus s) {
    switch (s) {
        case TrainStatus::Scheduled: return L"По расписанию";
        case TrainStatus::Delayed:   return L"Задерживается";
        case TrainStatus::Arrived:   return L"Прибыл";
        case TrainStatus::Departed:  return L"Отправлен";
        case TrainStatus::Cancelled: return L"Отменён";
    }
    return L"";
}

std::wstring typeName(TrainType t) {
    switch (t) {
        case TrainType::Regional:      return L"Региональные линии";
        case TrainType::Interregional: return L"Межрегиональные линии";
        case TrainType::International: return L"Международные линии";
        case TrainType::City:          return L"Городские линии";
    }
    return L"";
}

std::wstring shortTypeName(TrainType t) {
    switch (t) {
        case TrainType::Regional:      return L"Региональный";
        case TrainType::Interregional: return L"Межрегиональный";
        case TrainType::International: return L"Международный";
        case TrainType::City:          return L"Городской";
    }
    return L"";
}

std::wstring nowTime() {
    std::time_t t = std::time(nullptr);
    std::tm* lt = std::localtime(&t);
    wchar_t buf[8];
    std::swprintf(buf, 8, L"%02d:%02d", lt->tm_hour, lt->tm_min);
    return buf;
}

std::wstring todayString() {
    std::time_t t = std::time(nullptr);
    std::tm* lt = std::localtime(&t);
    wchar_t buf[16];
    std::swprintf(buf, 16, L"%02d.%02d.%04d", lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900);
    return buf;
}
