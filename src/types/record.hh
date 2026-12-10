#ifndef RECORDHEADERDEF
#define RECORDHEADERDEF

#include <array>
#include <cstddef>

/**
 * Compile-time interface for a fixed-width record of native doubles.
 * Parsers fill a Fields array and list-initialize the concrete record from it.
 * Concrete records may restrict access to their backing array to preserve invariants.
 * The record stores contiguous doubles in file order.
 * @tparam N Number of double fields in file order.
 */
template<std::size_t N>
struct Record : std::array<double, N> {
    static_assert(N > 0);
    /// Writable staging storage for one unvalidated record in file order.
    using Fields = std::array<double, N>;

    /// Number of doubles exposed by data().
    static constexpr std::size_t num_elements = N;
};

#endif // RECORDHEADERDEF
