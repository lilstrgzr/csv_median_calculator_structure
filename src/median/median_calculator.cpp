#include "median_calculator.hpp"

#include <boost/accumulators/accumulators.hpp>
#include <boost/accumulators/statistics/median.hpp>
#include <boost/accumulators/statistics/p_square_quantile.hpp>

#include <algorithm>

namespace acc = boost::accumulators;

namespace median
{
    std::vector<MedianPoint> calculate(const std::vector<csv::Record>& records)
    {
        std::vector<MedianPoint> result;

        if (records.empty())
            return result;

        acc::accumulator_set<
            double,
            acc::features<acc::tag::median>
        > acc_median;

        double last_median = std::numeric_limits<double>::quiet_NaN();

        for (const auto& rec : records)
        {
            acc_median(rec.price);
            double current = acc::median(acc_median);

            if (result.empty() || current != last_median)
            {
                result.push_back({ rec.receive_ts, current });
                last_median = current;
            }
        }

        return result;
    }
}