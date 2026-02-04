#pragma once

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <format>
#include <memory>

namespace logging
{
    inline void init()
    {
        static bool initialized = false;
        if (initialized)
            return;

        auto logger = spdlog::stdout_color_mt("csv_median");
        logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] %v");
        spdlog::set_default_logger(logger);
        spdlog::set_level(spdlog::level::info);

        initialized = true;
    }

    template<typename... Args>
    inline void info(const std::format_string<Args...> fmt, Args&&... args)
    {
        spdlog::info(std::format(fmt, std::forward<Args>(args)...));
    }

    template<typename... Args>
    inline void warn(const std::format_string<Args...> fmt, Args&&... args)
    {
        spdlog::warn(std::format(fmt, std::forward<Args>(args)...));
    }

    template<typename... Args>
    inline void error(const std::format_string<Args...> fmt, Args&&... args)
    {
        spdlog::error(std::format(fmt, std::forward<Args>(args)...));
    }
}