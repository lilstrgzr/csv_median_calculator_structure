#include "csv_parser.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace csv
{
    static std::vector<std::string> split(const std::string& line)
    {
        std::vector<std::string> tokens;
        std::string token;
        std::stringstream ss(line);

        while (std::getline(ss, token, ';'))
            tokens.push_back(token);

        return tokens;
    }

    std::vector<Record> parse_file(const std::filesystem::path& file)
    {
        std::ifstream in(file);
        if (!in)
            throw std::runtime_error("Cannot open file: " + file.string());

        std::string header;
        if (!std::getline(in, header))
            throw std::runtime_error("Empty CSV file: " + file.string());

        auto columns = split(header);

        const bool is_level = columns.size() == 6;
        const bool is_trade = columns.size() == 5;

        if (!is_level && !is_trade)
            throw std::runtime_error("Invalid CSV header in file: " + file.string());

        std::vector<Record> records;
        std::string line;
        std::size_t line_no = 1;

        while (std::getline(in, line))
        {
            ++line_no;
            if (line.empty())
                continue;

            auto cols = split(line);

            if ((is_trade && cols.size() != 5) || (is_level && cols.size() != 6))
                throw std::runtime_error(
                    file.string() + ":" + std::to_string(line_no) + " invalid column count");

            try
            {
                Record r;
                r.receive_ts = std::stoll(cols[0]);
                r.exchange_ts = std::stoll(cols[1]);
                r.price = std::stod(cols[2]);
                r.quantity = std::stod(cols[3]);
                r.side = cols[4];

                records.push_back(r);
            }
            catch (const std::exception&)
            {
                throw std::runtime_error(
                    file.string() + ":" + std::to_string(line_no) + " invalid numeric value");
            }
        }

        return records;
    }
}