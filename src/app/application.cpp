#include "application.hpp"

#include "config/config.hpp"
#include "csv/csv_parser.hpp"
#include "fs/file_scanner.hpp"
#include "median/median_calculator.hpp"

#include <spdlog/spdlog.h>
#include <fstream>
#include <algorithm>

namespace app {

    int run(const std::filesystem::path& config_path)
    {
        auto cfg = config::load(config_path);

        std::filesystem::create_directories(cfg.output_dir);
        auto files = fs::scan(cfg.input_dir, cfg.filename_masks);

        std::vector<CsvRecord> records;

        for (auto& f : files) {
            auto part = csv::parse_file(f);
            records.insert(records.end(), part.begin(), part.end());
        }

        std::sort(records.begin(), records.end(),
            [](auto& a, auto& b) { return a.receive_ts < b.receive_ts; });

        std::ofstream out(cfg.output_dir / "median_result.csv");
        out << "receive_ts;price_median\n";

        median::MedianCalculator calc;
        double last = std::numeric_limits<double>::quiet_NaN();

        for (auto& r : records) {
            double m = calc.add(r.price);
            if (m != last) {
                out << r.receive_ts << ";" << m << "\n";
                last = m;
            }
        }

        return 0;
    }

}