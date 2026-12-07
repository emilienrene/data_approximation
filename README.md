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

Build from the project root. This example forces disk storage with a capacity
of two points and fits a natural spline one interval at a time.

```sh
cmake -S . -B build/cli
cmake --build build/cli
printf '2,4\n0,0\n3,9\n1,1\n' > samples.csv
build/cli/main samples.csv --method natural --capacity 2 --chunk 1 --at 1.5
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

**Why is `Streamable` a stateful abstract base class?** When a caller asks
for the *next* three intervals, the object needs to remember where the
previous chunk ended. That logical interval position belongs to each stream
instance. The base class stores it once per object and shares the code for
advancing and rewinding it. The concrete classes give those intervals their
meaning: three spline intervals require four knots from `DiskDataSet` and
three polynomial records from `SplineCoefficients`. Both streams advance
their logical cursor by three. An indexed lookup between chunks leaves that
cursor in place.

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

The UML's `CubicSplines` class uses zero endpoint slopes by default.
Its `SecondOrderDerivativeEnds` subclass prescribes endpoint second derivatives,
with zero giving natural splines. The existing C++ names `ClampedSplines` and
`NaturalSplines` are type aliases.
The shared `CubicSplines` implementation handles interior equations, storage
and evaluation. The CLI selects the boundary condition at runtime. This keeps one
solver to verify and gives each endpoint rule a name in the class hierarchy.
It follows **PCSC week 5, Inheritance and Classes, Abstract class (PDF pp. 30–32)**
and the spline specialization in [the project UML](docs/uml_hierarchy.pdf).
The lecture references here are in the sibling `pcsc/lectures` checkout.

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

Use `ClampedSplines spline(*data, chunkIntervals)` for zero endpoint
slopes. Include `interpolator/cubic_splines/clamped_splines.hh` and obtain
`data` with `DataLoader::get_spline_data(range)`. The endpoint conditions apply
at the first and last selected sample. `NaturalSplines` uses zero endpoint
curvature. Both accept a positive number of intervals per chunk (default 4096).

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

In VS Code, open `src/streamable/streamable.hh` to read the `///` comments beside
the declarations. Doxygen generates a separate HTML reference from those comments.
Open `build/cli/docs/html/index.html` for the report and
`build/cli/docs/html/hierarchy.html` for the class hierarchy. Documentation
warnings fail the docs target.

## Limitations and future work

Both global polynomial methods require the selected knots to fit in RAM.
High-degree interpolation can oscillate between equally spaced knots, even
when it reproduces every input value. The natural and clamped spline paths
support larger datasets, but the disk solve requires temporary space for one
reduced equation and one polynomial per interval. Native binary point files
assume compatible representations of a pair of doubles. SVG export requires
gnuplot. The pipeline evaluates only inside the selected knot range.

A useful next experiment is to benchmark chunk sizes on the same disk dataset,
recording runtime and peak memory while checking the fitted values against the
RAM solver. A possible numerical extension is a not-a-knot boundary condition
with a test that reproduces a cubic on nonuniform knots.

## AI assistance

OpenAI Codex assisted with the dataset and streaming design, pipeline and
export integration, and associated tests. In commit `12c481a`, Codex assisted
with making `Streamable` stateless, moving cursor ownership into the two
file-backed implementations, and moving function bodies into `.cc` files.
The later switch to explicit instantiation for the two supported stream record
types was also AI-assisted. The course-requirement review also
used Codex to correct the direct Lagrange formula, document the API and prepare
this report. The course requires AI-assisted changes to be identified in the
corresponding commit messages as well.
