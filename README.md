# data_approximation
MATH-458 C++/OOP course project (EPFL)

## Running the pipeline

Run `build/cli/main` with no arguments for guided setup, or
`build/cli/main --interactive samples.csv` to start with a file. Press Enter
to accept a displayed default. Enter a single x coordinate for one evaluation,
or leave it blank to choose a sampling step. Prompts go to stderr, so redirect
stdout to save the result. Scripts can use the flags below without prompts.
`--output csv` and `--output svg` select the exporter; `--plot` also selects SVG.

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
to stdout. Shell redirection can save a large result with bounded output memory. `--range LEFT RIGHT` selects input knots inclusively.
The first and last selected knots determine the fitted domain. See
`build/cli/main --help` for formats, methods and defaults. Input CSV has two
numeric fields per row and no header. The loader also accepts whitespace pairs
and native binary pairs of doubles. Each successful preprocessing run publishes
a distinct sorted binary file alongside the source. The solver removes its
temporary equation and coefficient files when their owners finish using them.

### Plotting an interpolation

With gnuplot on your PATH, write a standalone SVG and open it in a browser.

```sh
build/cli/main samples.csv --method natural --step 0.02 --plot > curve.svg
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
so the capacity check happens before construction. Here Lagrange uses the
two bracketing samples. Barycentric fits one polynomial to the selected nodes,
with quadratic weight setup and linear evaluation per query. It stores weights
in logarithmic form to avoid overflow in the product of node spacings.

`Streamable<Record>` is a separate, stateful abstract base. Each instance
stores its own sequential position. The file readers override its pure virtual
operations and delegate cursor handling to the shared base definitions.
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
per interval. This gives a single CÂ² spline across the selected range. For a
disk dataset the solve takes linear time, linear temporary disk space and
memory proportional to the chunk size. Evaluating a point uses binary search
and reads only the polynomial for its interval.
