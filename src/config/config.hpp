#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace config
{
    struct AppConfig
    {
        std::filesystem::path input_dir;
        std::filesystem::path output_dir;
        std::vector<std::string> filename_masks;
    };

    // Загружает и валидирует config.toml
    // Все ошибки кидает как исключения с читаемым текстом
    AppConfig load(const std::filesystem::path& path);
}