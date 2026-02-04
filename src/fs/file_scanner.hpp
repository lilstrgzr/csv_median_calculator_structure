#pragma once

#include <filesystem>
#include <vector>
#include <string>

namespace fs_scan
{
    // Возвращает список CSV файлов, подходящих под маски
    std::vector<std::filesystem::path> scan(
        const std::filesystem::path& input_dir,
        const std::vector<std::string>& filename_masks
    );
}