/// @file src/export/visualizer/g_n_u_plot.cc
/* -------------------------------------------------------------------------- */
#include "export/visualizer/g_n_u_plot.hh"
#include "streamable/temporary_directory.hh"
#include <cerrno>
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

/* -------------------------------------------------------------------------- */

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
             << "set terminal svg size 960,540\nset output ARG1\n"
                "set xlabel 'x'\nset ylabel 'y'\nset grid\nset key outside top center horizontal\n";
    auto point = [&](DataPoint p)
    { commands << p.x() << ' ' << p.y() << '\n'; };
    commands << "$curve << EOD\n";
    for_each_plot_point(false, point);
    commands << "EOD\n$knots << EOD\n";
    bool hasKnots = false;
    for_each_plot_point(true, [&](DataPoint p)
                        { point(p); hasKnots = true; });
    commands << "EOD\nplot $curve using 1:2 with linespoints lw 2 pt 7 ps 0.35 "
                "lc rgb '#186293' title 'Interpolation'";
    if (hasKnots)
        commands << ", $knots using 1:2 with points pt 6 ps 1.2 lw 2 lc rgb '#aa5030' title 'Samples'";
    commands << "\nunset output\n";
    commands.close();
    render(script, svg);
    std::ifstream result(svg, std::ios::binary);
    if (!result || !(output << result.rdbuf()) || !output.flush())
        throw std::runtime_error("Could not read or write the rendered SVG");
}

/* -------------------------------------------------------------------------- */
