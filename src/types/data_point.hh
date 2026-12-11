#ifndef DATAPOINTHEADERDEF
#define DATAPOINTHEADERDEF

#include "record.hh"
#include <type_traits>

/**
 * A sample of finite doubles, with the inputs followed by the outputs.
 * @tparam N Number of input coordinates.
 * @tparam M Number of output coordinates.
 */
template<std::size_t N, std::size_t M>
class DataPoint : private Record<N + M> {
    static_assert(N > 0 && M > 0, "Both point dimensions must be positive");
    using Storage = Record<N + M>;

public:
    /// Input key used for ordered lookup (a scalar for a single input).
    using Input = std::conditional_t<N == 1, double, std::array<double, N>>;
    /// Output value, or the ordered tuple of all output components.
    using Output = std::conditional_t<M == 1, double, std::array<double, M>>;
    using typename Storage::Fields;
    using Storage::num_elements;
    using Storage::validate;
    using Storage::data;

    /// Construct a point with all fields set to zero.
    DataPoint();

    /**
     * Construct a scalar point from two finite fields.
     * @param x Input coordinate.
     * @param y Output coordinate.
     * @throws std::invalid_argument If either field is non-finite.
     */
    template<std::size_t FieldCount = N + M, std::enable_if_t<FieldCount == 2 && N == 1 && M == 1, int> = 0>
    DataPoint(double x, double y);

    /**
     * Copy and validate the decoded fields.
     * @param fields Inputs followed by outputs in file order.
     * @throws std::invalid_argument If any field is non-finite.
     */
    explicit DataPoint(const Fields& fields);

    /**
     * Get one input coordinate.
     * @param index Zero-based input coordinate index.
     * @return The input coordinate at index.
     * @throws std::out_of_range If index is outside the input dimensions.
     */
    double input(std::size_t index) const;

    /**
     * Get one output coordinate.
     * @param index Zero-based output coordinate index.
     * @return The output coordinate at index.
     * @throws std::out_of_range If index is outside the output dimensions.
     */
    double output(std::size_t index) const;

    /// @return The input coordinate or the ordered tuple of all input coordinates.
    Input x() const noexcept;
    /// @return The output value or the ordered tuple of all output components.
    Output y() const noexcept;
};

/// Scalar sample used by the existing interpolation pipeline.
using ScalarDataPoint = DataPoint<1, 1>;

#include "data_point.cc"

#endif // DATAPOINTHEADERDEF
