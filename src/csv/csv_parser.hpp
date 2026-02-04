#pragma once

#include <filesystem>
#include <vector>
#include <string>

#include "csv_record.hpp"

namespace csv
{
    // Читает CSV файл, валидирует формат и возвращает записи
    // Все ошибки включают имя файла и номер строки
    std::vector<Record> parse_file(const std::filesystem::path& file);
}