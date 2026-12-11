# Data approximation

MATH-458 C++/OOP project (EPFL): interpolate one-dimensional data, evaluate points or ranges, and export values, coefficients, or plots.

## Build

Use CMake 3.20+, a C++17 compiler, a build tool, and Python 3 for the CLI tests. Install gnuplot for SVG output. The optional documentation target requires Doxygen and Graphviz (`dot`) on your PATH before configuration. On Ubuntu: `sudo apt install cmake g++ make python3 gnuplot doxygen graphviz`.

From the repository root in a Unix shell:

```sh
cmake -S . -B build
cmake --build build --parallel 4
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

Press Enter to accept a displayed default. The fitting range selects knots; the output query selects which coordinates to evaluate. CSV values stay inside the fitted domain. Plots can show extrapolation in orange. Interactive capacity is in decimal GB; the command-line `--capacity` counts points.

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

CTest runs seven C++ module suites and the Python CLI suite. To reproduce all checks or isolate the disk-spline case:

```sh
ctest --test-dir build --output-on-failure
./build/src/tests/interpolator_tests CubicSplinesTest.streaming
```

## API documentation

```sh
cmake --build build --target docs
```

Open `build/docs/html/index.html` for the API reference and `build/docs/html/inherits.html` for the graphical hierarchy. Doxygen scans production headers and implementations and generates linked source listings, call and caller graphs, include graphs and reference lists. See the [design notes](docs/design-notes.md) for course references and implementation details.

## Limitations, TODOs and perspectives

- Generic record parsers and dimension-parameterized points are implemented; the interpolation pipeline remains scalar and file-based. Multidimensional interpolation and a live/network adapter remain future work. A finite input stream must end before spline backward substitution can finalize coefficients.
- Export is synchronous rather than a live producer-consumer pipeline. Value dumps evaluate samples sequentially and write them to the destination in 1,024-row batches; coefficient dumps write through the fitted method's output stream. SVG plotting also samples sequentially, but writes points to a temporary Gnuplot script and starts rendering only after the script is complete, then copies the finished SVG to the destination. Live or overlapped production and rendering would require multithreaded programming and adequate synchronization primitives to coordinate producers and consumers.
- Add user-specified clamped slopes to the CLI; periodic boundaries need a different system solver.

## AI assistance

OpenAI Codex assisted with implementation. The class hierarchy and overall architecture were designed by the project team.
