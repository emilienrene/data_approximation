/// @file types/record.hh
#ifndef RECORDHEADERDEF
#define RECORDHEADERDEF

#include <array>
#include <cstddef>

/**
 * Fixed-width storage with a virtual validation contract for native doubles.
 * Parsers fill a Fields array and list-initialize the concrete record from it.
 * Concrete records may restrict access to their backing array to preserve invariants.
 * The underlying array is private. Records expose their contiguous fields through
 * explicit access operations.
 * @tparam N Number of double fields in file order.
 */
template <std::size_t N>
class Record : private std::array<double, N>
{
    static_assert(N > 0);
public:
    /// Writable staging storage for one unvalidated record in file order.
    using Fields = std::array<double, N>;

    /// Number of doubles exposed by data().
    static constexpr std::size_t num_elements = N;

    /// Destroy a record through the validation interface.
    virtual ~Record() = default;

    /// @return Read-only pointer to num_elements consecutive doubles in file order.
    virtual const double* data() const noexcept { return Fields::data(); }

    /// Check the record invariant. Overrides may extend this check with Record::validate().
    /// @throws std::invalid_argument If a field is non-finite.
    virtual void validate() const;

protected:
    /// Concrete constructors call validate() once their record is initialized.
    explicit Record(const Fields& fields) : Fields(fields) {}
    /// Copy the fields when constructing a concrete record.
    Record(const Record&) = default;
    /// Copy fields during assignment of a concrete record.
    Record& operator=(const Record&) = default;

};

#include "types/record.cc"

#endif // RECORDHEADERDEF
