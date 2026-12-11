/// @file src/export/visualizer/visualizer.cc
/* -------------------------------------------------------------------------- */
#include "export/visualizer/visualizer.hh"
#include "streamable/streamable.hh"
#include <algorithm>
#include <array>
#include <cmath>

// Retain each occupied horizontal pixel's first, lowest, highest and last point.
// Emit them in x order so a narrow peak or trough survives downsampling.

/* -------------------------------------------------------------------------- */

void Visualizer::for_each_plot_point(bool drawKnots, const std::function<void(DataPoint)> &emit) const
{
    const long double left = domain.leftBound().x();
    const long double width = static_cast<long double>(domain.rightBound().x()) - left;
    int column = -1;
    std::array<DataPoint, 4> group{};
    auto flush = [&]
    {
        if (column < 0)
            return;
        auto ordered = group;
        std::sort(ordered.begin(), ordered.end(), [](auto a, auto b)
                  { return a.x() < b.x(); });
        for (std::size_t i = 0; i < ordered.size(); ++i)
            if (i == 0 || ordered[i].x() != ordered[i - 1].x())
                emit(ordered[i]);
    };
    auto consume = [&](DataPoint p)
    {
        // Scale before subtraction on platforms where long double is just double.
        long double position = 0;
        if (width > 0)
        {
            position = std::isfinite(width) ? (p.x() - left) / width
                                            : (p.x() / 2 - left / 2) / (domain.rightBound().x() / 2 - left / 2);
        }
        int next = std::min(959, static_cast<int>(position * 960));
        if (next != column)
        {
            flush();
            column = next;
            group.fill(p);
        }
        else
        {
            if (p.y() < group[1].y())
                group[1] = p;
            if (p.y() > group[2].y())
                group[2] = p;
            group[3] = p;
        }
    };
    if (drawKnots)
    {
        const auto [first, end] = knots.sample_indices(domain);
        auto stream = dynamic_cast<const Streamable<DataPoint> *>(&knots);
        if (!stream)
        {
            for (auto i = first; i < end; ++i)
                consume(knots.get_point(i));
        }
        else if (first < end)
        {
            consume(knots.get_point(first));
            for (auto i = first; i < end - 1;)
            {
                auto block = stream->read_intervals(i, std::min<std::size_t>(4096, end - 1 - i));
                for (std::size_t j = 1; j < block.size(); ++j)
                    consume(block[j]);
                i += block.size() - 1;
            }
        }
    }
    else
    {
        for_each_sample(consume);
    }
    flush();
}

/* -------------------------------------------------------------------------- */

Visualizer::Visualizer(Interpolator &fit, Interval bounds, double step, const DataSet &knots)
    : Export(fit, bounds, step), knots(knots), domain(bounds) {}

/* -------------------------------------------------------------------------- */
