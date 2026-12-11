/// @file src/export/c_s_v_dump.cc
/* -------------------------------------------------------------------------- */
#include "export/c_s_v_dump.hh"
#include <fstream>
#include <locale>
#include <stdexcept>

/* -------------------------------------------------------------------------- */

void CSVDump::write(std::ostream& output) const {
    Dump::write(output);
}

/* -------------------------------------------------------------------------- */

void CSVDump::write(const std::string& filePath) const {
    std::ofstream output;
    output.imbue(std::locale::classic());
    output.open(filePath, std::ios::out | std::ios::trunc);
    if (!output) throw std::runtime_error("Cannot open CSV output file: " + filePath);
    output << "x,y\n";
    write(output);
    output.close();
    if (!output) throw std::runtime_error("Cannot finish writing CSV output file: " + filePath);
}

/* -------------------------------------------------------------------------- */
