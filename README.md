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

## Library use

The project is also designed to be used as a C++ library. CMake builds the core as the static `approximation` target; the `main` executable is a separate CLI frontend. A client can use `Pipeline` for a complete load-fit-export run, or compose lower-level components such as `DataLoader`, `DataSet`, `Interpolator`, and `Export`. Their separate interfaces and explicit ownership/lifetime contracts support using or replacing individual stages without depending on the CLI.

For example, a client can run the pipeline and direct values to its own stream:

```cpp
#include "pipeline.hh"
#include <iostream>

int main() {
    PipelineOptions options;
    options.method = Method::natural;
    Pipeline run("samples.csv", options);
    run.execute(std::cout);
}
```

The current CMake project does not install or export a package configuration. An embedding project should add this repository to its build, link `approximation`, and make the project's `include/` and `src/` directories available to the compiler; Eigen3 is a required dependency.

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
| Input formats | Headerless CSV `x,y`, whitespace-separated pairs, and native binary double records. Format can be selected with `--format` or inferred from the file extension. Inputs are checked for finite values. |
| Sorting and selection | Unsorted inputs are externally sorted in bounded runs; duplicate x-coordinates are rejected. `--range` selects an inclusive knot range without changing the source file. |
| Dataset storage | RAM datasets provide direct vector access. Disk datasets use indexed reads with a reusable chunk cache and sequential interval streaming. `--capacity` limits sort runs and RAM datasets; automatic spline storage selects RAM or disk based on the selected knot count. |
| Polynomial interpolation | Lagrange evaluates the global polynomial using cardinal basis functions. Barycentric interpolation uses the same global polynomial with logarithmic weights. Both depend on the complete knot set and are supported only when the selected dataset fits in RAM. |
| Cubic splines | Natural, clamped, and not-a-knot boundary conditions are supported. The CLI's clamped option uses zero endpoint slopes; the C++ API also accepts custom boundary rules. Tests cover endpoint behavior, polynomial reproduction, and C² continuity. |
| Disk-backed fitting | Cubic splines solve their tridiagonal curvature system with the Thomas algorithm, performing forward elimination and backward substitution in interval chunks and storing intermediate equations and coefficients on disk. Adjacent knot chunks share an endpoint; chunk size does not change the spline's boundary conditions. |
| Sampling and export | `--at` evaluates one coordinate; `--query-range` samples an interval at `--step` spacing, including its endpoint. Values CSV stays within the fitted range, while SVG plots may extrapolate and distinguish extrapolated segments. Coefficient CSV uses the fitted method's schema. |
| SVG plots | Gnuplot renders interpolation curves and sample markers. Dense curve samples are reduced to display resolution while retaining each screen column's local extrema. Gnuplot is required only for SVG output. |
| Automated tests | Seven C++ module suites cover datasets, parsers, bases, interpolators, exports, streaming, and loaders; the Python CLI suite checks end-to-end behavior and failure handling. |

The loader makes a sorted binary sidecar for downstream access and removes it when the run finishes. `--storage ram` keeps knots and coefficients in memory; `--storage disk` uses chunked passes and disk-backed coefficients; `auto` chooses based on the selected data size. Use `--chunk K` to set the maximum number of intervals processed per block; a block of K intervals contains K+1 knots.

Cubic spline fitting lends itself to streaming because its interpolation conditions reduce to a tridiagonal system: the Thomas algorithm can carry a small elimination state forward through the knots, then substitute backward once the end condition is known. Lagrange and barycentric interpolation instead define one global polynomial, so their weights or basis depend on the full selected knot set. Implementing these methods with on-disk streaming would trade storage for O(n²) time through repeated passes over the data. This project deliberately chooses the simpler RAM-based implementations and accepts those methods only when the selected knots fit within the configured capacity.

Spline coefficient rows are `x_left,x_right,a,b,c,d`, representing `a + b*t + c*t² + d*t³`, with `t = x - x_left`. Values CSV preserves every requested evaluation. SVG output samples the curve at the requested step, reduces dense samples for display resolution, and can display extrapolation outside the fitted knots.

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
- Periodic approximation algorithms, such as Fourier series approximation, have not been implemented. The modular design of the code would make it easy to do so, as we can just add an Interpolator/ subclass and its corresponding basis/ subclass.

## AI assistance

OpenAI Codex assisted with implementation. The class hierarchy and overall architecture were designed by the project team.
