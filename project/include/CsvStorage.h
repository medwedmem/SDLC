// CsvStorage.h — сохранение и загрузка расписания в файл CSV (UTF-8).
#pragma once

#include "Models.h"

#include <vector>

class CsvStorage {
public:
    explicit CsvStorage(std::wstring path) : path_(std::move(path)) {}

    bool load(std::vector<Train>& out) const;   // false — файл отсутствует или повреждён
    bool save(const std::vector<Train>& items) const;
    const std::wstring& path() const { return path_; }

    // Демонстрационное расписание для первого запуска.
    static std::vector<Train> demoData();

private:
    std::wstring path_;
};
