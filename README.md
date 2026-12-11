# data_approximation
MATH-458 C++/OOP course project (EPFL)

## Running the pipeline

Run `build/cli/main` with no arguments for guided setup, or
`build/cli/main --interactive samples.csv` to start with a file. Press Enter
to accept a displayed default. Choose `values`, `coefficients` or `svg`, then
confirm the suggested output path or enter your own. Values and plots accept
a single query x or a sampling step. Coefficients describe the entire fit.

With command-line flags, `--output values`, `--dump` (or `--output coefficients`)
and `--plot` (or `--output svg`) save files beside the input. For `samples.csv`
the defaults are `samples.values.csv`, `samples.coefficients.csv` and `samples.svg`.
Use `--output-file PATH` for a different destination. A successful export replaces
that destination. Omitting all output flags prints sampled values to stdout.

Spline coefficient CSV contains one row per interval: `x_left,x_right,a,b,c,d`,
where the value at x is `a + b*t + c*t² + d*t³` for `t = x - x_left`.
Lagrange exports the node coordinates and their ordinates in the global cardinal basis.
Barycentric exports the nodes, their coefficients, and each weight's sign and
logarithmic magnitude (the weights share an arbitrary common scale).

Build from the project root. This example explicitly selects disk fitting and processes a natural spline one interval at a time.

```sh
cmake -S . -B build/cli
cmake --build build/cli
printf '2,4\n0,0\n3,9\n1,1\n' > samples.csv
build/cli/main samples.csv --method natural --storage disk --capacity 2 --chunk 1 --at 1.5
# 1.5,2.2000000000000002
ctest --test-dir build/cli --output-on-failure
```

Use `--step DX` to sample the fitted domain, including its final knot. CSV output groups up to 1,024 complete rows per batch and writes each batch
to the chosen destination. `--range LEFT RIGHT` selects input knots inclusively.
The first and last selected knots determine the fitted domain. See
`build/cli/main --help` for formats, methods and defaults. Input CSV has two
numeric fields per row and no header. The loader also accepts whitespace pairs
and native binary pairs of doubles. Each successful preprocessing run publishes
a distinct sorted binary file alongside the source. The solver removes its
temporary equation and coefficient files when their owners finish using them.

### Plotting an interpolation

With gnuplot on your PATH, write a standalone SVG and open it in a browser.

```sh
build/cli/main samples.csv --method natural --step 0.02 --plot --output-file curve.svg
```

The line shows the same evaluations you get with CSV output. Circles mark the
selected input knots. Choose a step small enough to resolve the curve between
knots. With `--at X`, the plot shows the single evaluated point. For dense
data, the renderer keeps the first, lowest, highest and last point in each
horizontal display bin. This bounds the renderer input while preserving sampled
extrema. CSV retains every requested evaluation.

## Presentation notes on DataSet and Streamable

**Why is `DataSet` a stateless interface?** When an interpolator asks for knot
`i`, it needs the same answer whether the knots live in RAM or on disk.
`DataSet` defines that contract through pure virtual methods and has no
instance data members. A concrete class must supply the required overrides
before C++ allows us to instantiate it. `RAMDataSet` retrieves the knot from
a contiguous vector. `DiskDataSet` retrieves it from a selected range in a
file, using a cached chunk. The interpolator uses the same call in both cases.
Both implementations can reuse the same binary search because both promise
that their knots are sorted by x.

**Why is `Streamable` a stateless interface?** A caller asks for intervals and
each implementation owns its own cursor. Three intervals require four knots
from `DiskDataSet` and three polynomials from `SplineCoefficients`. Both cursors
advance by three. Indexed reads can retrieve blocks without changing that cursor.

## How the classes fit together

The CLI parses arguments into `PipelineOptions`. `Pipeline::execute` asks
`DataLoader` to parse and sort the file, obtains the selected dataset, builds
one interpolator, then selects an `Export`. `Dump` writes CSV and `GNUPlot` renders SVG. The dataset outlives the
interpolator that borrows it. This is the single-owner use of `unique_ptr`
in **PCSC week 7, Some features of modern C++, Smart Pointers (PDF pp. 19–24)**.
Reading arguments, writing results to stdout and redirecting them into a file
follow **week 2, File Input and Output (PDF pp. 2–6 and 25–28)**.

`DataSet` is a stateless interface; all its operations are pure virtual.
Both concrete datasets override the entire contract. Their lookup overrides
can call the shared definitions in `data_set.cc`, which use the backend's own
`size()` and `get_point()`. The binary search stays
local to the implementation. `DiskDataSet` additionally implements
`Streamable<DataPoint>` for file-backed reads. The spline fitter and plotter
query that capability when they need chunk access. In PCSC week 5,
`code_snippets/abstract_class.hh` illustrates how a pure virtual operation
defines a contract for callers and derived classes.

`RAMDataSet` owns sorted
points in a vector. `DiskDataSet` presents a selected range of records in the
sorted file. Indexed point lookups reuse the chunk containing the requested
knot; loading that chunk leaves the sequential interval cursor in place.
A block read hands this vector to the caller and refills it when the requested
knots are outside the cached range. During a disk fit the forward pass owns the
knot buffer, and the backward pass only needs equations and coefficients. For spline fitting the loader chooses between them by counting
the selected knots. Each interpolator fits the entire dataset supplied by the loader.
`Lagrange` and `Barycentric` accept a `RAMDataSet&`,
so the capacity check happens before construction. Lagrange evaluates the full polynomial by the direct product formula,
which takes quadratic time per off-knot query. Barycentric fits one polynomial to the selected nodes,
with quadratic weight setup and linear evaluation per query. It stores weights
in logarithmic form to avoid overflow in the product of node spacings.

`Streamable<Record>` is a stateless interface for indexed and sequential interval reads.
Each file-backed implementation owns its next interval index. Following the
course text's explicit-instantiation example, `streamable.cc` defines the pure
virtual destructor and explicitly instantiates the class for `DataPoint` and
`SplinePolynomial`. A stream using a new record type needs its own explicit
instantiation in that source file.
`chunk_streamer(k)` advances it, `rewind()` resets it, and
`read_intervals(first, k)` leaves it in place. A block of three intervals
needs four knots but exactly three coefficient records. Both types advance by
three intervals. The spline fitter uses indexed blocks so that fitting a
subrange preserves a caller's stream position. See **PCSC week 6, Templates,
Template Classes (PDF pp. 19–29)** for parameterizing a class by its element type.

The CLI selects natural, clamped, or not-a-knot boundary conditions at runtime.
Each is a `CubicSplines::BoundaryConditions` value containing two endpoint rules
shared by the regular and streaming solvers. Each rule returns one linear equation in the curvatures of
up to three knots, ordered from its endpoint inward. Callers can combine
`prescribed_slope(1)` on the left with `prescribed_curvature(0)` on the right, or
supply their own callables. The streaming solver handles local equations with
nonzero elimination pivots. Conditions that couple the two endpoints, such as
periodicity, require a different system solve.
## Course references

Lecture paths below are relative to `pcsc/lectures/`. Page numbers refer to
the PDF pages unless marked as printed pages.

| Code | Course concept |
| --- | --- |
| [DataPoint and Interval](src/types) | Week 5, `struct-classes.pdf`. Constructors enforce finite coordinates and ordered endpoints. Private members protect those invariants. |
| [DataSet](include/data_set/data_set.hh), [Interpolator](include/interpolator/interpolator.hh), [PointParser](include/point_parser/point_parser.hh), and [Export](include/export/export.hh) | Week 5, `inheritance-classes.pdf`, pp. 30–32. Pure virtual methods let callers work through a contract. Concrete storage, parsers, fits and exporters supply the operations. PointParser and Export also share state and behavior in their bases. |
| [Streamable](include/streamable/streamable.hh) and [explicit instantiations](src/streamable/streamable.cc) | Week 6, `template.pdf`, pp. 19–29. One class template expresses block access for both knots and polynomial records. The course textbook's explicit-instantiation example uses the same strategy of compiling a known set of specializations. |
| [CLI](app/main.cc), [Pipeline](src/pipeline.cc), [loader](src/data_loader.cc) and [export](src/export) | Week 2, `file-io.pdf`, pp. 2–6 and 25–28, and week 9, `design.pdf`, pp. 12–14. Input, fitting and output have separate responsibilities. |
| [Pipeline owners](src/pipeline.cc) and [scratch owner](include/streamable/temporary_directory.hh) | Week 7, `advanced_features.pdf`, smart pointers, pp. 19–24, and `exceptions.pdf`. Automatic object destruction releases owned resources on scope exit and during exception unwinding. |
| [Lagrange and barycentric basis](src/basis) | The project brief, p. 7, asks for two evaluations of the same global polynomial. Quarteroni and Saleri, [Scientific Computing with MATLAB and Octave](docs/3-540-32613-8.pdf), printed p. 76, Eq. (3.4), gives the cardinal-basis sum. Barycentric evaluation reuses weights computed from the same knots. |
| [Spline solver](src/interpolator/cubic_splines/cubic_splines.cc) | Quarteroni and Saleri, §3.3, printed pp. 88–90, Eq. (3.20) and Program 3.1. Matching endpoint values and first and second derivatives gives the curvature system. Local rules supply the two end equations. The disk-backed passes apply elimination and substitution to that system in blocks. |
| [Build, tests and docs](CMakeLists.txt) and [plotting](src/export/visualizer/g_n_u_plot.cc) | Week 2, `make-system-and-cmake.pdf`; week 10, `advanced_cmake.pdf`, p. 14, and `doxygen.pdf`, pp. 6–8 and 13. CTest registers the tests and Doxygen builds the API reference. Week 11, `gnuplot.pdf`, p. 7, shows scripted plotting through gnuplot-iostream. The project invokes the gnuplot executable with a generated script. |

The course gives the numerical and C++ building blocks. External sorting, the
one-block cache, streaming spline storage, and staged export are project
design decisions.

## Ownership and cleanup

1. The CLI gives the pipeline its input path and options by value. During
   preprocessing, the loader owns the source stream and the parser through
   `std::unique_ptr<PointParser>`. The parser borrows the source stream. A
   scoped scratch-directory owner removes intermediate sorting runs. Once the
   sort succeeds, a hard link publishes the sorted sidecar beside the input.
2. The loader returns a `std::unique_ptr` to the selected dataset. The
   pipeline owns that dataset. For the polynomial fits it moves the pointer
   from the RAM-specific local into the general dataset owner. The fit's
   reference still refers to the same object. A disk dataset owns its binary
   reader. A block read returns a vector owned by the caller and can transfer
   the dataset's lookup buffer to that vector.
3. The pipeline owns the fit and exporter through separate `unique_ptr`s.
   The fit borrows the dataset and the exporter borrows the fit. An SVG
   exporter also borrows the original knots. Reverse declaration order gives
   destruction in this order: exporter, fit, dataset. A disk fit owns a
   scratch directory and coefficient reader. Member declaration order closes
   the reader before removing its directory.
4. The SVG exporter waits for gnuplot and then releases its script and
   intermediate SVG. For a named output, the pipeline writes into a scratch
   directory beside the destination. It closes the stream before publishing
   the file by rename. If fitting or export throws, the previous destination
   is preserved and scoped scratch owners remove intermediate files. Output
   bytes already sent to stdout cannot be recalled. On POSIX a closed stdout
   pipe is reported as a write error, allowing scope cleanup.

A sorted sidecar is a persistent preprocessing result, including when a
later fit or export fails. Each run uses a new name. Named exports reserve
the loader's sidecar naming pattern. Cleanup uses best-effort filesystem
removal during destruction. Forced termination or an OS removal failure can
leave a temporary directory.

## Running the class tests

Each module keeps its class tests in a nearby `tests/` directory. The
`DataLoader` test lives in `src/tests/` alongside the shared test runner
configuration. From the project root, run

```sh
cmake -S src/tests -B build/tests
cmake --build build/tests
ctest --test-dir build/tests --output-on-failure
```

### Cubic splines on disk

There are exactly two fitting classes, with the same boundary-condition structs:

- `CubicSplines(data, boundaries)` keeps the full system and coefficient table in RAM.
  It uses the original interval widths, secant slopes, diagonal arrays, elimination,
  backward substitution, and four-coefficient construction. Endpoint rules involving
  a third knot add one band to the otherwise tridiagonal system.
- `StreamableCubicSplines(data, boundaries, chunkIntervals)` requires a streamable
  dataset. It retains Architecture's disk-backed global forward/backward algorithm.

The CLI accepts `--storage ram|disk|auto` and asks the same question interactively.
RAM always uses `CubicSplines`, subject to `--capacity`. Disk uses
`StreamableCubicSplines` only when the selected interval count exceeds `--chunk`;
a selection fitting in one chunk uses `CubicSplines`, even when the knots reside
on disk. Auto preserves capacity-based dataset selection, then applies the same
one-chunk rule. Chunk sizes count intervals: a chunk of K intervals contains K+1 knots.
Global Lagrange and barycentric methods require RAM and reject explicit disk mode.

Include `interpolator/cubic_splines/streamable_cubic_splines.hh` for an explicit disk
fit. Both constructors accept `CubicSplines::BoundaryConditions::natural()`,
`clamped(leftSlope, rightSlope)`, `not_a_knot()`, or a pair of custom endpoint rules.
The rules apply only at the first and last selected samples. There are no
boundary-condition subclasses.

Adjacent chunks share a knot. A forward pass carries the reduced tridiagonal
equation at each knot into the next chunk. Once the right endpoint condition
is known, a backward pass propagates the knot curvatures and writes one cubic
per interval. This gives a single C² spline across the selected range. For a
disk dataset the solve takes linear time, linear temporary disk space and
memory proportional to the chunk size. Evaluating a point uses binary search
and reads only the polynomial for its interval.

## Validation and API documentation

The [project brief](docs/project-presentation.pdf) gives the report requirements
on pages 2-3 and the interpolation assignment on page 7. The root CMake build
requires a C++17 compiler. Run CTest from that build to include the central
executable as well as the class tests.

| Feature | What the tests check |
| --- | --- |
| Parsing and storage | Parser, loader and dataset tests exercise text and binary records, range selection and indexed reads. |
| Global polynomial interpolation | Basis and interpolator tests check cardinal weights and polynomial reproduction. The CLI test evaluates both formulas between knots of a known quadratic. |
| Cubic splines | Natural spline tests check endpoint curvature and smoothness. Disk spline tests exercise chunk boundaries and compare fits across storage backends. |
| Export and CLI | Dump and pipeline tests exercise CSV, coefficient export and guided input. The CLI test also checks generated SVG when gnuplot is available. |

With Doxygen on your PATH, configure and build the reference from the project root:

```sh
cmake -S . -B build/cli
cmake --build build/cli --target docs
```

In VS Code, open `include/streamable/streamable.hh` to read the `///` comments beside
the declarations. Doxygen generates a separate HTML reference from those comments.
Open `build/cli/docs/html/index.html` for the report and
`build/cli/docs/html/hierarchy.html` for the class hierarchy. Documentation
warnings fail the docs target.

## Limitations and future work

Both global polynomial methods require the selected knots to fit in RAM.
High-degree interpolation can oscillate between equally spaced knots, even
when it reproduces every input value. The cubic spline paths support larger datasets, but the disk solve requires temporary space for one
reduced equation and one polynomial per interval. Native binary point files
assume compatible representations of a pair of doubles. SVG export requires
gnuplot. The pipeline evaluates only inside the selected knot range.

A useful next experiment is to benchmark chunk sizes on the same disk dataset,
recording runtime and peak memory while checking the fitted values against the
RAM solver.

## AI assistance

OpenAI Codex assisted with the dataset and streaming design, pipeline and
export integration, and associated tests. In commit `12c481a`, Codex assisted
with making `Streamable` stateless, moving cursor ownership into the two
file-backed implementations, and moving function bodies into `.cc` files.
The later switch to explicit instantiation for the two supported stream record
types was also AI-assisted. The course-requirement review also
used Codex to correct the direct Lagrange formula, document the API and prepare
this report. The course requires AI-assisted changes to be identified in the
corresponding commit messages as well. Codex also assisted with boundary-rule
extensibility, the ownership review, cleanup fixes, regression checks, and the
course references above.

### CSV specialization

`CSVDump` preserves the buffered stream output used by the incoming pipeline.
Its `write(std::ostream&)` follows the incoming headerless values-CSV convention.
Its `write(const std::string&)` convenience method preserves the original file
export API: it overwrites the destination and includes the `x,y` header.
Sampling uses the incoming callback-based Export implementation so disk fitting
is not followed by an unbounded in-memory output dataset.

### Interactive queries and source layout

`app/main.cc` contains `interactive()` (questions), `ask()` (input retries),
`parse()` (command-line options), and `main()` (error reporting).
`include/pipeline.hh` defines the options; `src/pipeline.cc` loads, fits, and exports.

The knot range controls the fit. The output query independently accepts a single
x, `[left, right]`, or Enter for the complete fitted domain. A sampled interval
includes both endpoints; the final step can be shorter. An output interval must
lie inside the selected knots. Coefficient exports skip sampling questions.

For command-line use, `--query-range LEFT RIGHT --step DX` selects an output
interval; `--range LEFT RIGHT` still selects the knots used to build the fit.
`--at X` is mutually exclusive with `--query-range` and `--step`.
Only spline methods ask about storage, and only explicit disk mode asks about
chunk size. Automatic mode uses the default chunk size (4096 intervals).

Headers live under `include/`, mirroring the implementation tree under `src/`,
including test headers. Include paths are relative to `include/`; CMake supplies
that directory to the application and test targets. Template implementation
files remain in `src/` and are included by their corresponding headers.
