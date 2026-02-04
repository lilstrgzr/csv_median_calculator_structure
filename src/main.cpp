#include <boost/program_options.hpp>
#include <filesystem>
#include <fstream>
#include <ranges>
#include <algorithm>

#include "logging/logger.hpp"
#include "config/config.hpp"
#include "fs/file_scanner.hpp"
#include "csv/csv_parser.hpp"
#include "median/median_calculator.hpp"

namespace fs = std::filesystem;
namespace po = boost::program_options;

int main(int argc, char** argv)
{
    logging::init();

    try
    {
        logging::info("Starting csv_median_calculator");

        // ---------------- CLI ----------------
        po::options_description desc("Allowed options");
        desc.add_options()
            ("config,cfg", po::value<std::string>(), "Path to config.toml");

        po::variables_map vm;
        po::store(po::parse_command_line(argc, argv, desc), vm);
        po::notify(vm);

        fs::path config_path = "config.toml";
        if (vm.count("config"))
            config_path = vm["config"].as<std::string>();
        else if (vm.count("cfg"))
            config_path = vm["cfg"].as<std::string>();

        logging::info("Using config file: {}", config_path.string());

        // ---------------- CONFIG ----------------
        auto cfg = config::load(config_path);

        logging::info("Input dir: {}", cfg.input_dir.string());
        logging::info("Output dir: {}", cfg.output_dir.string());

        fs::create_directories(cfg.output_dir);

        // ---------------- SCAN ----------------
        auto files = fs_scan::scan(cfg.input_dir, cfg.filename_masks);

        logging::info("Found {} CSV files", files.size());
        for (auto& f : files)
            logging::info("  {}", f.filename().string());

        // ---------------- READ CSV ----------------
        std::vector<csv::Record> all;

        for (const auto& f : files)
        {
            auto recs = csv::parse_file(f);
            all.insert(all.end(), recs.begin(), recs.end());
        }

        logging::info("Loaded {} records", all.size());

        // ---------------- SORT ----------------
        std::ranges::sort(all, {}, &csv::Record::receive_ts);

        // ---------------- MEDIAN ----------------
        auto medians = median::calculate(all);

        logging::info("Median changes: {}", medians.size());

        // ---------------- WRITE ----------------
        fs::path out_file = cfg.output_dir / "median_result.csv";
        std::ofstream out(out_file);

        out << "receive_ts;price_median\n";
        for (auto& m : medians)
            out << m.receive_ts << ";" << m.median << "\n";

        logging::info("Result saved to {}", out_file.string());
        logging::info("Done");
    }
    catch (const std::exception& e)
    {
        logging::error("Fatal error: {}", e.what());
        return 1;
    }

    return 0;
}