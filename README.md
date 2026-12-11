# Data approximation

MATH-458 C++/OOP project (EPFL): interpolate one-dimensional data, evaluate points or ranges, and export values, coefficients, or plots.

## Build

Requirements: **CMake 3.20+** (for the commands below), a **C++17 compiler**, and a build tool (Make or Ninja). **Python 3** runs the CLI tests (standard library only). **Gnuplot** enables SVG plots; **Doxygen** generates HTML documentation; **Graphviz** (`dot`) adds graphical class hierarchies. These executables must be on `PATH`.

Run from the project root (commands below use a Unix shell):

```sh
cmake -S . -B build -DBUILD_TESTING=ON -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build --parallel
./build/main --help
```

## Flow and interactive usage

`CLI → DataLoader → DataSet → Interpolator → Export`

The loader parses the input, sorts samples by x, and creates a temporary binary sidecar that is removed when the loader is destroyed. The pipeline selects the input knots, constructs the fit in RAM or using disk chunks, then evaluates and exports the requested output. Headers are in `include/`, implementations in `src/`, and the CLI in `app/main.cc`.

Create a small, deliberately unsorted quadratic dataset:

```sh
mkdir -p build/demo
printf '2,4\n0,0\n3,9\n1,1\n' > build/demo/points.csv
./build/main --interactive build/demo/points.csv
```

Choose the format, method, fitting range, capacity, storage mode, and output. Enter accepts the displayed default.

- **Fitting range:** `[left, right]`, or Enter for all knots. Only selected knots build the interpolator; its domain runs from the first to the last selected knot.
- **Output query:** one x, `[left, right]`, or Enter for the full input dataset range when plotting (the fitted domain for CSV). A range asks for a positive sampling step and includes both endpoints. CSV queries must stay inside the fitted domain. Plots retain out-of-domain requests and warn: blue denotes interpolation, orange denotes extrapolation. Splines extend the endpoint cubics; polynomial methods extend their fitted polynomial.
- **Capacity:** interactive input accepts decimal GB, e.g. `0.5 GB` (default 8 GB), converted using `GB × 10⁹ / sizeof(ScalarDataPoint)`. Points contain two FP64 values. This budgets point storage, not total process memory. The command-line `--capacity` instead takes **points** (default 65536).
- Storage is asked only for splines; chunk size only for explicit disk mode. Automatic mode uses 4096 intervals per chunk. Coefficient exports skip query/step questions; single queries skip step size.

## Reproducible examples

Use the dataset created above. Lagrange and barycentric methods both reproduce its quadratic; the following returns approximately `1.5,2.25` (last digits may differ):

```sh
./build/main build/demo/points.csv --method lagrange --at 1.5
./build/main build/demo/points.csv --method barycentric --at 1.5
```

Fit all four knots, then export only the requested interval:

```sh
./build/main build/demo/points.csv --method not-a-knot --range 0 3 \
  --query-range 0.5 2.5 --step 1 --output values
cat build/demo/points.values.csv
# 0.5,0.25
# 1.5,2.25
# 2.5,6.25
```

Exercise the streaming solver with one interval per chunk (same quadratic result):

```sh
./build/main build/demo/points.csv --method not-a-knot \
  --storage disk --capacity 2 --chunk 1 --at 1.5
```

Export spline coefficients and, with Gnuplot installed, an SVG:

```sh
./build/main build/demo/points.csv --method natural --output coefficients
./build/main build/demo/points.csv --method natural --step 0.02 --output plot
```

Outputs are `build/demo/points.coefficients.csv` and `build/demo/points.svg`; open the SVG in a browser. Use `--output-file PATH` to override a destination. Without output flags, values go to stdout. Named exports replace existing destinations after successful generation.

## Features and tests

| Feature | Behavior / test coverage |
|---|---|
| Input and datasets | Headerless CSV `x,y`, whitespace pairs, and native binary point records; sorting, duplicate rejection, range selection, RAM/disk reads. |
| Polynomial interpolation | Global Lagrange and barycentric formulas; cardinal basis values and polynomial reproduction. Both require RAM. |
| Cubic splines | Natural, clamped (CLI: zero endpoint slopes), and not-a-knot conditions stored as structs; interpolation, endpoint conditions, and C² continuity. |
| Streaming | RAM solver versus global disk forward/backward passes; agreement across chunk sizes and boundary conditions. Chunks do not introduce new end conditions. |
| Export and CLI | Values CSV, coefficient CSV, SVG; prompt conditions, GB conversion, query ranges, invalid inputs, and preservation of existing output on failure. SVG checks run only when Gnuplot is available. |

`CubicSplines` now handles both storage modes: `--storage ram` keeps knots and coefficients in memory; `disk` uses streamed forward/backward passes with disk-backed coefficients. `auto` chooses dataset storage by point capacity. A chunk of K intervals spans K+1 knots.

Spline coefficient rows are `x_left,x_right,a,b,c,d`, representing `a + b*t + c*t² + d*t³`, with `t = x - x_left`. CSV preserves every evaluation; plotting reduces dense samples for display resolution before Gnuplot renders the SVG.

Tests use one C++ test class per tested class and one `main.cc` per module. There are no test-folder CMake or README files; the root CMake file builds seven module executables and registers one Python CLI test class. Run everything:

```sh
ctest --test-dir build --output-on-failure
```

Or run test programs directly:

```sh
./build/basis_tests
./build/interpolator_tests
./build/data_set_tests
./build/record_parser_tests
./build/streamable_tests
./build/export_tests
./build/data_loader_tests
python3 src/tests/cli_test.py ./build/main
```

Each C++ runner prints every case and accepts an optional case name, e.g.
`./build/interpolator_tests CubicSplinesTest.streaming`. Assertions stay enabled
in Release builds too. SVG tests explicitly skip when Gnuplot is unavailable.
Use `-DBUILD_TESTING=OFF` to build only the application without Python.

See [design notes](docs/design-notes.md) for the class hierarchy and course references. Tests live in module `tests/` directories, with shared support in `src/tests/`. The code uses inheritance and virtual interfaces, templates, exceptions, and RAII/smart pointers for resource ownership.

## API documentation

Install the documentation tools, then reconfigure so CMake detects them:

```sh
# macOS (Homebrew)
brew install doxygen graphviz
# Debian/Ubuntu alternative
sudo apt install doxygen graphviz
```

Graphviz supplies `dot`, required for the [graphical hierarchy and relationship diagrams](https://www.doxygen.nl/manual/diagrams.html).
Without it, HTML and a textual hierarchy still build; CMake reports the missing tool.
LaTeX is not required because this project generates HTML only. To build the docs:

```sh
cmake -S . -B build
cmake --build build --target docs
```

Open `build/docs/html/index.html` in a browser; `hierarchy.html` contains the class hierarchy. The `docs` target is available only when Doxygen is found. Header documentation, including private methods and test classes, is checked with warnings treated as errors. Implementation `.cc` files contain no comments.

## Limitations, TODOs and perspectives

- Generic record parsers and dimension-parameterized points are implemented; the interpolation pipeline remains scalar and file-based. Multidimensional interpolation and a live/network adapter remain future work. A finite input stream must end before spline backward substitution can finalize coefficients.
- Add user-specified clamped slopes to the CLI; periodic boundaries need a different system solver.
- Benchmark runtime, peak RAM, and disk usage across chunk sizes on large datasets. High-degree global polynomial interpolation may oscillate.
- Native binary records require compatible machine representations. The loader removes its `*.sorted*.bin` sidecar on destruction, and solver scratch files are cleaned automatically. Forced termination can still leave temporary files.

## AI assistance

OpenAI Codex assisted with implementation. The class hierarchy and overall architecture were designed by the project team.
