#include "c_s_v_dump.hh"

#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <stdexcept>

/* -------------------------------------------------------------------------- */

void CSVDump::write(const std::string& filePath)
{
    std::ofstream output;
    output.imbue(std::locale::classic());
    output.open(filePath, std::ios::out | std::ios::trunc);
    if (!output.is_open()) {
        throw std::runtime_error("Cannot open CSV output file: " + filePath);
    }

    output << std::setprecision(std::numeric_limits<double>::max_digits10);
    output << "x,y\n";

    for (std::size_t i = 0; i < interpolatedData.size(); ++i) {
        DataPoint point = interpolatedData.get_point(i);
        output << point.x << ',' << point.y << '\n';
        if (!output) {
            throw std::runtime_error("Cannot write CSV output file: " + filePath);
        }
    }

    output.close();
    if (!output) {
        throw std::runtime_error("Cannot finish writing CSV output file: " + filePath);
    }
}

/* -------------------------------------------------------------------------- */
