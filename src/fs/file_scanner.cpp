#include "file_scanner.hpp"

#include <algorithm>

namespace fs = std::filesystem;

namespace fs_scan
{
    std::vector<fs::path> scan(
        const fs::path& input_dir,
        const std::vector<std::string>& filename_masks)
    {
        std::vector<fs::path> result;

        if (!fs::exists(input_dir) || !fs::is_directory(input_dir))
            return result;

        for (const auto& entry : fs::directory_iterator(input_dir))
        {
            if (!entry.is_regular_file())
                continue;

            const fs::path& path = entry.path();

            if (path.extension() != ".csv")
                continue;

            const std::string filename = path.filename().string();

            if (!filename_masks.empty())
            {
                bool matched = false;
                for (const auto& mask : filename_masks)
                {
                    if (filename.find(mask) != std::string::npos)
                    {
                        matched = true;
                        break;
                    }
                }
                if (!matched)
                    continue;
            }

            result.push_back(path);
        }

        return result;
    }
}