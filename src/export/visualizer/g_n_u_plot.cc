#include "export/visualizer/g_n_u_plot.hh"
#include "streamable/temporary_directory.hh"
#include <cerrno>
#include <algorithm>
#include <vector>
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <system_error>
#ifdef _WIN32
#include <process.h>
#else
#include <spawn.h>
#include <sys/wait.h>
/// Process environment inherited by the spawned Gnuplot process.
extern char **environ;
#endif

namespace
{
    void render(const std::filesystem::path &script, const std::filesystem::path &svg)
    {
#ifdef _WIN32
        const auto status = _wspawnlp(_P_WAIT, L"gnuplot", L"gnuplot", L"-c",
                                      script.c_str(), svg.c_str(), static_cast<const wchar_t *>(nullptr));
        if (status == -1)
            throw std::system_error(errno, std::generic_category(), "Start gnuplot");
        if (status == 0)
            return;
#else
        std::string program = "gnuplot", option = "-c", source = script.string(), result = svg.string();
        char *args[] = {program.data(), option.data(), source.data(), result.data(), nullptr};
        pid_t child;
        int error = posix_spawnp(&child, program.c_str(), nullptr, nullptr, args, environ);
        if (error)
            throw std::system_error(error, std::generic_category(), "Start gnuplot");
        int status;
        while (waitpid(child, &status, 0) == -1)
            if (errno != EINTR)
                throw std::system_error(errno, std::generic_category(), "Wait for gnuplot");
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
            return;
#endif
        throw std::runtime_error("Gnuplot could not render the SVG");
    }
}

void GNUPlot::write(std::ostream &output) const
{
    auto work = scratch_files::create_directory(std::filesystem::temp_directory_path());
    const auto script = *work / "plot.gp";
    const auto svg = *work / "plot.svg";
    std::ofstream commands;
    commands.exceptions(std::ios::failbit | std::ios::badbit);
    commands.open(script);
    commands.imbue(std::locale::classic());
    commands << std::setprecision(std::numeric_limits<double>::max_digits10)
            << "set terminal svg size 960,540 background rgb '#ffffff'\n"
                "set output ARG1\n"
                "set border lc rgb '#000000'\n"
                "set tics textcolor rgb '#000000'\n"
                "set xlabel 'x' textcolor rgb '#000000'\n"
                "set ylabel 'y' textcolor rgb '#000000'\n"
                "set grid lc rgb '#cccccc'\n"
                "set key outside top center horizontal textcolor rgb '#000000'\n";    auto point = [&](ScalarDataPoint p)
    { commands << p.x() << ' ' << p.y() << '\n'; };
    const auto fitted = knots.get_bounds();
    const double lo = domain.leftBound().x(), hi = domain.rightBound().x();
    const double first = fitted.leftBound().x(), last = fitted.rightBound().x();
    std::vector<bool> extrapolated;
    auto segment = [&](double left, double right, bool outside) {
        commands << "$curve" << extrapolated.size() << " << EOD\n";
        for_each_plot_point(false, point, Interval{{left, 0}, {right, 0}});
        commands << "EOD\n";
        extrapolated.push_back(outside);
    };
    if (lo < first) segment(lo, std::min(hi, first), true);
    if (hi >= first && lo <= last) segment(std::max(lo, first), std::min(hi, last), false);
    if (hi > last) segment(std::max(lo, last), hi, true);
    commands << "$knots << EOD\n";
    bool hasKnots = false;
    for_each_plot_point(true, [&](ScalarDataPoint p)
                        { point(p); hasKnots = true; });
    commands << "EOD\nplot ";
    bool labelledExtrapolation = false;
    for (std::size_t i = 0; i < extrapolated.size(); ++i) {
        if (i) commands << ", ";
        commands << "$curve" << i << " using 1:2 with linespoints lw 2 pt 7 ps 0.35 lc rgb '"
                 << (extrapolated[i] ? "#e67e22" : "#186293") << "' ";
        if (!extrapolated[i]) commands << "title 'Interpolation'";
        else if (!labelledExtrapolation) {
            commands << "title 'Extrapolation'";
            labelledExtrapolation = true;
        } else commands << "notitle";
    }
    if (hasKnots)
        commands << ", $knots using 1:2 with points pt 6 ps 1.2 lw 2 lc rgb '#aa5030' title 'Samples'";
    commands << "\nunset output\n";
    commands.close();
    render(script, svg);
    std::ifstream result(svg, std::ios::binary);
    if (!result || !(output << result.rdbuf()) || !output.flush())
        throw std::runtime_error("Could not read or write the rendered SVG");
}
