#include "data_point.hh"

#ifndef INTERVALHEADERDEF
#define INTERVALHEADERDEF

/* -------------------------------------------------------------------------- */

/**
  * Closed interval bounded by two sample points.
  */

class Interval{

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Left endpoint.
  DataPoint leftBound;
  //! Right endpoint.
  DataPoint rightBound;

};

/* -------------------------------------------------------------------------- */
#endif //INTERVALHEADERDEF
