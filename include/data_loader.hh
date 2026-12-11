/// @file data_loader.hh
#ifndef DATALOADERHEADERDEF
#define DATALOADERHEADERDEF

#include "data_set/data_set.hh"
#include "data_set/r_a_m_data_set.hh"
#include <filesystem>
#include <memory>

//! Input formats supported by the data loader.
enum class PointFormat { automatic, csv, whitespace, binary };

/**
 * Parse input samples, sort by x, and open a dataset for an inclusive range.
 */
class DataLoader {
public:

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    /**
     * Parse and externally sort the input, preserving the original file.
     * Create a temporary sorted binary file beside the input, which is
     * automatically deleted upon destruction of the loader.
     * Dataset views relying on this file must not outlive the loader.
     *
     * @param input Path to the source sample file.
     * @param capacity Maximum number of points in a sorting run or RAM dataset.
     * @param format Input format, or automatic to select by file extension.
     */
    explicit DataLoader(const std::filesystem::path& input,
                        std::size_t capacity = 65536,
                        PointFormat format = PointFormat::automatic);

    /**
     * Remove the temporary sorted binary file.
     */
    ~DataLoader() noexcept;

    /// Disable copying because this object owns its temporary sorted file.
    DataLoader(const DataLoader&) = delete;
    /// Disable copy assignment to preserve unique ownership of the sorted file.
    DataLoader& operator=(const DataLoader&) = delete;

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    /**
     * Load the selected points into RAM, subject to the configured capacity.
     *
     * @param range Inclusive x bounds of the knots to load.
     * @return An owning pointer to the selected knots in RAM.
     * @throws std::length_error If the selected knot count exceeds capacity.
     */
    std::unique_ptr<RAMDataSet<>> get_data(Interval<> range) const;
    /**
     * Open a RAM or disk dataset according to the size of the selected range.
     *
     * @param range Inclusive x bounds of the knots to load.
     * @param chunkIntervals Positive lookup block size in intervals for a disk-backed view.
     * @return An owning pointer to a RAM or disk dataset according to the selected knot count.
     */
    std::unique_ptr<DataSet<>> get_spline_data(Interval<> range, std::size_t chunkIntervals = 4096) const;
    /**
     * Return the path of the sorted binary output.
     *
     * @return Reference to the sorted file path held by this loader.
     */
    const std::filesystem::path& binary_path() const;

private:

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Maximum number of points in a sorting run or RAM dataset.
    std::size_t capacity;
    //! Path to the sorted binary output.
    std::filesystem::path sortedPath;
};

#endif // DATALOADERHEADERDEF
