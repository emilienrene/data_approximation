#include "g_n_u_plot.hh"

#include <cstdio>
#include <cstdlib>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unistd.h>

/* -------------------------------------------------------------------------- */

void GNUPlot::plot()
{
    if (interpolatedData.size() == 0) {
        throw std::runtime_error("There are no interpolated points to plot.");
    }

    std::ostringstream script;
    script.imbue(std::locale::classic());
    script << std::setprecision(std::numeric_limits<double>::max_digits10);
    script << "set title 'Interpolated data'\n";
    script << "set xlabel 'x'\n";
    script << "set ylabel 'y'\n";
    script << "set grid\n";
    script << "plot '-' using 1:2 with linespoints title 'Interpolation'\n";

    for (std::size_t i = 0; i < interpolatedData.size(); ++i) {
        DataPoint point = interpolatedData.get_point(i);
        script << point.x << ' ' << point.y << '\n';
    }
    script << "e\n";
    std::string contents = script.str();

    char path[] = "/tmp/data-approximation-gnuplot-XXXXXX";
    int descriptor = mkstemp(path);
    if (descriptor == -1) {
        throw std::runtime_error("Cannot create the temporary Gnuplot script.");
    }

    FILE* file = fdopen(descriptor, "w");
    if (file == nullptr) {
        close(descriptor);
        std::remove(path);
        throw std::runtime_error("Cannot open the temporary Gnuplot script.");
    }

    bool written = std::fwrite(contents.data(), 1, contents.size(), file) == contents.size();
    int closed = std::fclose(file);
    if (!written || closed != 0) {
        std::remove(path);
        throw std::runtime_error("Cannot write the temporary Gnuplot script.");
    }

    try {
        std::string command = "gnuplot -persist '" + std::string(path) + "'";
        int status = std::system(command.c_str());
        if (status != 0) {
            throw std::runtime_error("Gnuplot failed. Check that it is installed and has a working display terminal.");
        }
    } catch (...) {
        std::remove(path);
        throw;
    }

    std::remove(path);
}

/* -------------------------------------------------------------------------- */
