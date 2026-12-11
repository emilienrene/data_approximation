/// @file include/types/data_point.hh
#ifndef DATAPOINTHEADERDEF
#define DATAPOINTHEADERDEF

/// A finite sample or evaluated point in the interpolation plane.
class DataPoint
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    /// Construct the origin.
    DataPoint();

    /// Construct a point with the given coordinates.
    /// @param x Finite abscissa.
    /// @param y Finite ordinate.
    /// @throws std::invalid_argument If either coordinate is non-finite.
    DataPoint(double x, double y);

    /// @return The abscissa.
    double x() const noexcept;
    /// @return The ordinate.
    double y() const noexcept;

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

private:
    double xCoordinate;
    double yCoordinate;
};

/* -------------------------------------------------------------------------- */
#endif // DATAPOINTHEADERDEF
