# Data approximation · MATH-458

This C++17 program interpolates scalar samples and exports evaluated points, polynomial coefficients or an SVG plot. The CLI parses the options. The pipeline sorts the input by x, selects the requested knots, fits the interpolator and sends the result to the chosen exporter.

## Build, test and generate documentation

From the repository root on Linux or WSL, use CMake (3.13+ for the commands below), a C++17 compiler and a build tool. Install Doxygen before configuring to enable the documentation target. Install gnuplot to run the SVG example.

```sh
cmake -S . -B build/report
cmake --build build/report -j 4
(cd build/report && ctest --output-on-failure)
cmake --build build/report --target docs
```

Open `build/report/docs/html/index.html` for the API reference. The design notes in `docs/design-notes.md` explain the class hierarchy and its links to the course lectures.

## Reproduce a disk-backed spline

The following commands create four unsorted knots. A capacity of two points forces the disk-backed path. A chunk size of one interval exercises the boundary between successive chunks.

```sh
app=./build/report/main
printf '2,4\n0,0\n3,9\n1,1\n' > build/report/samples.csv
input=build/report/samples.csv
"$app" "$input" --method natural --capacity 2 --chunk 1 --at 1.5
"$app" "$input" --method natural --capacity 2 --chunk 1 --dump --output-file build/report/coefficients.csv
"$app" "$input" --method natural --capacity 2 --chunk 1 --step 0.05 --plot --output-file build/report/curve.svg
```

The first command prints x = 1.5 and y ≈ 2.2. The coefficient CSV has three data rows. Each row contains the interval endpoints and coefficients of `a + b*t + c*t² + d*t³`, where `t = x - x_left`. Open the SVG in a browser to see the curve and knots. Use `--query-range 1 2` to sample a subrange of the fitted curve, or `--storage disk` to select disk storage explicitly. For sampled CSV values, use `--output values --step 0.05`. Run `"$app" --help` for all flags or `"$app" --interactive "$input"` for guided setup.

## Features and tests

| Feature | Coverage in CTest |
| --- | --- |
| Input and storage | CSV (two numeric columns, no header), whitespace and native binary doubles. Parser, loader and dataset tests cover malformed records, sorting, ranges and disk lookups. The CLI publishes a sorted binary sidecar beside the input. |
| Global polynomial interpolation | Lagrange and barycentric methods operate on RAM datasets. Tests check cardinal basis values and polynomial reproduction between knots. |
| Cubic splines | Natural, clamped and not-a-knot boundaries. The streamed Thomas solver saves reduced equations for backward substitution. Tests check continuity, endpoint conditions, short streams and RAM/disk agreement. |
| Export | Ordered sampling reuses the current spline interval. Tests cover CSV values and coefficients, repeated exports, CLI execution and SVG generation when gnuplot is available. |

## Limitations and perspectives

Global polynomial fits require all selected knots in RAM. A disk spline uses bounded working memory but needs temporary disk space proportional to the interval count. A future sensor adapter could feed ordered knots directly to the spline solver. A finite capture must end before backward substitution can finalize the coefficients. Native binary records use the host double representation; a portable interchange format would need an explicit encoding.

## AI assistance

OpenAI Codex assisted with implementation, code review, tests and documentation. The relevant commit messages record that assistance.
