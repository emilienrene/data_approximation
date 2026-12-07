#ifndef __C_S_V_DUMP__HH__
#define __C_S_V_DUMP__HH__

/* -------------------------------------------------------------------------- */
#include "dump.hh"

/**
 * Write the interpolated dataset as comma-separated x and y values
 */

class CSVDump : public Dump
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Inherit the constructor which prepares the interpolated dataset
  using Dump::Dump;

  //! Write the x,y header and sampled points, overwriting the destination
  void write(const std::string& filePath) override;
};

/* -------------------------------------------------------------------------- */
#endif //__C_S_V_DUMP__HH__
