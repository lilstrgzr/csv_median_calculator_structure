#include "config.hpp"

#include <toml++/toml.h>
#include <stdexcept>
#include <filesystem>

namespace fs = std::filesystem;

namespace config
{
    AppConfig load(const fs::path& path)
    {
        if (!fs::exists(path))
            throw std::runtime_error("Config file not found: " + path.string());

        auto tbl = toml::parse_file(path.string());

        auto main = tbl["main"];
        if (!main)
            throw std::runtime_error("Missing [main] section in config");

        auto input = main["input"].value<std::string>();
        if (!input)
            throw std::runtime_error("Missing or invalid main.input");

        AppConfig cfg;
        cfg.input_dir = *input;

        if (!fs::exists(cfg.input_dir))
            throw std::runtime_error("Input directory does not exist: " + cfg.input_dir.string());

        if (auto out = main["output"].value<std::string>())
        {
            cfg.output_dir = *out;
        }
        else
        {
            cfg.output_dir = fs::current_path() / "output";
        }

        if (auto arr = main["filename_mask"].as_array())
        {
            for (auto&& v : *arr)
            {
                if (!v.is_string())
                    throw std::runtime_error("filename_mask must be array of strings");
                cfg.filename_masks.push_back(v.value_or(""));
            }
        }

        return cfg;
    }
}