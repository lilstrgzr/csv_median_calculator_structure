#pragma once

#include <vector>
#include <cstdint>

#include "../csv/csv_record.hpp"

namespace median
{
    struct MedianPoint
    {
        std::int64_t receive_ts{};
        double median{};
    };

    // »нкрементально считает медиану
    // ¬озвращает точки, где медиана изменилась
    std::vector<MedianPoint> calculate(const std::vector<csv::Record>& records);
}