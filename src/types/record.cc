#ifndef RECORDIMPLEMENTATIONDEF
#define RECORDIMPLEMENTATIONDEF

#include "types/record.hh"
#include <algorithm>
#include <cmath>
#include <stdexcept>

template<std::size_t N>
void Record<N>::validate() const {
    if (!std::all_of(Fields::begin(), Fields::end(), [](double field) {
        return std::isfinite(field);
    })) throw std::invalid_argument("Record fields must be finite");
}

#endif // RECORDIMPLEMENTATIONDEF
