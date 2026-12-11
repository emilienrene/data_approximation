#include "../barycentric.hh"
#include "../lagrange.hh"
#include "../cubic_splines/cubic_splines.hh"
#include "../../tests/test_support.hh"
#include <sstream>

void multidimensional_interpolation() {
    // The separable first output distinguishes cubic splines from global polynomials.
    using Point = DataPoint<2, 2>;
    std::vector<Point> points;
    for (double x : {0., 1., 2.})
        for (double y : {0., 2., 4.})
            points.emplace_back(Point::Fields{x, y, (x == 1 && y == 2) ? 1. : 0., x*y + 3*y});
    RAMDataSet grid(points);
    Lagrange<2, 2> polynomial(grid);
    Barycentric<2, 2> barycentric(grid);
    using Conditions = CubicSplines<>::BoundaryConditions;
    CubicSplines spline(grid, Conditions::natural());
    for (Interpolator<2, 2>* fit : std::array<Interpolator<2, 2>*, 3>{&polynomial, &barycentric, &spline}) {
        fit->compute_coefficients();
        const auto middle = fit->compute({0.5, 1});
        assert(middle.input(0) == 0.5 && middle.input(1) == 1);
        const double oneAxis = fit == &spline ? 0.6875 : 0.75;
        TestSupport::near(middle.output(0), oneAxis * oneAxis);
        TestSupport::near(middle.output(1), 3.5);
        for (const auto& node : points) {
            const auto result = fit->compute(node.x());
            for (std::size_t m = 0; m < 2; ++m)
                TestSupport::near(result.output(m), node.output(m));
        }
        std::ostringstream out;
        fit->write_coefficients(out);
        assert(out.str().find("coefficient1") != std::string::npos);
        TestSupport::throws<std::out_of_range>([&] { fit->compute({1, 4.5}); });
    }
    // Independent reference: interpolate each y-line at the query y, then
    // interpolate the resulting values in x. Nonzero endpoint derivatives
    // exercise the constant and higher-power coefficient lines separately.
    for (const auto& conditions : {Conditions::clamped(1.5, -0.5), Conditions::not_a_knot()}) {
        CubicSplines surface(grid, conditions);
        const std::array<double, 2> query{1.25, 3.5};
        const auto result = surface.compute(query);
        for (std::size_t m = 0; m < 2; ++m) {
            std::vector<ScalarDataPoint> alongX;
            for (std::size_t i = 0; i < 3; ++i) {
                std::vector<ScalarDataPoint> alongY;
                for (std::size_t j = 0; j < 3; ++j) {
                    const auto& point = points[3*i + j];
                    alongY.emplace_back(point.input(1), point.output(m));
                }
                RAMDataSet yLine(std::move(alongY));
                CubicSplines<> yFit(yLine, conditions);
                alongX.emplace_back(points[3*i].input(0), yFit.compute(query[1]).y());
            }
            RAMDataSet xLine(std::move(alongX));
            CubicSplines<> xFit(xLine, conditions);
            TestSupport::near(result.output(m), xFit.compute(query[0]).y());
        }
    }
    using VolumePoint = DataPoint<3, 1>;
    std::vector<VolumePoint> volume;
    for (double x : {-1., 2.})
        for (double y : {0., 2., 3.})
            for (double z : {-3., -1., 1., 4.})
                volume.emplace_back(VolumePoint::Fields{x, y, z, x*y + y*z - 2*x*z});
    RAMDataSet volumeData(volume);
    Lagrange volumePolynomial(volumeData);
    Barycentric volumeBarycentric(volumeData);
    CubicSplines<3, 1> volumeSpline(volumeData);
    for (Interpolator<3, 1>* fit : std::array<Interpolator<3, 1>*, 3>{
             &volumePolynomial, &volumeBarycentric, &volumeSpline})
        TestSupport::near(fit->compute({0.5, 2.5, -2}).y(), -1.75);

    points.erase(points.begin() + 4);
    RAMDataSet incomplete(points);
    TestSupport::throws<std::invalid_argument>([&] { Lagrange<2, 2> invalid(incomplete); });
    TestSupport::throws<std::invalid_argument>([&] { CubicSplines<2, 2> invalid(incomplete); });

    using Curve = DataPoint<1, 2>;
    RAMDataSet<1, 2> curve({Curve({0, 0, 0}), Curve({1, 1, 2}), Curve({2, 0, 4})});
    CubicSplines<1, 2> clamped(curve, CubicSplines<>::BoundaryConditions::clamped(0, 0));
    const auto vector = clamped.compute(0.5);
    TestSupport::near(vector.y()[0], 0.5);
    TestSupport::near(vector.y()[1], 0.625);
}
