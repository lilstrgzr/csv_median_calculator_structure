#pragma once

#include <cstdint>
#include <string>

namespace csv
{
    struct Record
    {
        std::int64_t receive_ts{};
        std::int64_t exchange_ts{};
        double price{};
        double quantity{};
        std::string side;
    };
}