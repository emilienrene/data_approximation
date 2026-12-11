import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

PROGRAM = str(Path(sys.argv.pop(1)).resolve())


class CLITest(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory(prefix="approximation-test-")
        self.addCleanup(self.temporary.cleanup)
        self.directory = Path(self.temporary.name)
        self.input = self.directory / "points.csv"
        self.input.write_text("2,4\n0,0\n3,9\n1,1\n")

    def invoke(self, *arguments, answers=None, success=True, interactive=False, no_path=False):
        command = [PROGRAM]
        if interactive:
            command.append("--interactive")
        if not no_path:
            command.append(str(self.input))
        command.extend(map(str, arguments))
        env = dict(os.environ, TMPDIR=str(self.directory), TMP=str(self.directory), TEMP=str(self.directory))
        result = subprocess.run(command, input=answers, capture_output=True, text=True, env=env, timeout=30)
        if success:
            self.assertEqual(result.returncode, 0, result.stderr)
        else:
            self.assertNotEqual(result.returncode, 0)
        return result

    def read(self, suffix):
        return (self.directory / ("points." + suffix)).read_text()

    def test_values_and_storage(self):
        self.assertEqual(self.invoke("--range", 1, 2, "--step", 2).stdout, "1,1\n2,4\n")
        self.assertEqual(self.invoke("--method", "clamped", "--range", 0, 1, "--at", 0.25,
                                     "--capacity", 1, "--chunk", 1).stdout, "0.25,0.15625\n")
        for method in ("lagrange", "barycentric", "not-a-knot"):
            with self.subTest(method=method):
                x, y = map(float, self.invoke("--method", method, "--at", 1.5).stdout.split(","))
                self.assertEqual(x, 1.5)
                self.assertAlmostEqual(y, 2.25)
        for mode in ("ram", "disk", "auto"):
            for chunk in (1, 3, 4):
                self.assertEqual(self.invoke("--method", "not-a-knot", "--storage", mode,
                                            "--chunk", chunk, "--at", 1.5).stdout, "1.5,2.25\n")
        for method in ("lagrange", "barycentric"):
            self.assertIn("exceed RAM capacity", self.invoke("--method", method, "--capacity", 2, success=False).stderr)
            self.assertIn("only for cubic splines", self.invoke("--method", method, "--storage", "disk", success=False).stderr)

    def test_ranges_and_invalid_options(self):
        self.assertEqual(self.invoke("--method", "not-a-knot", "--query-range", 0.5, 2.5, "--step", 1).stdout,
                         "0.5,0.25\n1.5,2.25\n2.5,6.25\n")
        self.assertEqual(self.invoke("--method", "not-a-knot", "--query-range", 1.5, 1.5).stdout, "1.5,2.25\n")
        for args in [("--at", 1, "--query-range", 0, 2), ("--query-range", 2, 1),
                     ("--query-range", -1, 2), ("--query-range", 0, 4), ("--dump", "--query-range", 0, 2)]:
            self.invoke(*args, success=False)

    def test_exports_and_cleanup(self):
        custom = self.directory / "custom.csv"
        self.assertEqual(self.invoke("--method", "lagrange", "--at", 1.5, "--output", "values",
                                     "--output-file", custom).stdout, "")
        self.assertEqual(custom.read_text(), "1.5,2.25\n")
        for capacity in (1, 8):
            self.invoke("--method", "clamped", "--range", 0, 1, "--capacity", capacity, "--chunk", 1, "--dump")
            self.assertEqual(self.read("coefficients.csv"), "x_left,x_right,a,b,c,d\n0,1,0,0,3,-2\n")
        for method, expected in [("lagrange", "x,coefficient\n0,0\n1,1\n"),
                                 ("barycentric", "x,coefficient,weight_sign,log_abs_weight\n0,0,1,0\n1,1,-1,0\n")]:
            self.invoke("--method", method, "--range", 0, 1, "--output", "coefficients")
            self.assertEqual(self.read("coefficients.csv"), expected)
        conflict = Path(str(self.input) + ".sorted.98765.bin")
        self.assertIn("sorted binary sidecar", self.invoke("--output-file", conflict, success=False).stderr)
        self.assertFalse(conflict.exists())
        custom.write_text("previous output\n")
        self.assertIn("Query outside", self.invoke("--capacity", 1, "--chunk", 1, "--at", 8,
                                                   "--output-file", custom, success=False).stderr)
        self.assertEqual(custom.read_text(), "previous output\n")
        self.assertFalse(list(self.directory.glob(".approx-*")))

    def test_interactive_retries_and_defaults(self):
        answers = f"{self.input}\n\nunknown\nclamped\n[0, 1]\n0.000000032 GB\ndisk\n1\nvalues\n0.25\n\n"
        result = self.invoke(answers=answers, no_path=True)
        self.assertIn("Choose natural", result.stderr)
        self.assertEqual(result.stdout, "")
        self.assertEqual(self.read("values.csv"), "0.25,0.15625\n")
        result = self.invoke(interactive=True, answers="\nlagrange\n\n\nvalues\n\n2\n\n")
        self.assertEqual(self.read("values.csv"), "0,0\n2,4\n3,9\n")
        self.assertNotIn("Spline coefficient streaming", result.stderr)
        self.assertIn("Input ended", self.invoke(interactive=True, no_path=True, answers="", success=False).stderr)

    def test_conditional_prompts(self):
        for mode in ("ram", "disk", "auto"):
            for product in ("values", "coefficients"):
                replies = f"\nnot-a-knot\n\n0.001\n{mode}\n" + ("1\n" if mode == "disk" else "") + product + "\n"
                if product == "values":
                    replies += "[2, 1]\n[0.5, 2.5]\n1\n"
                result = self.invoke(interactive=True, answers=replies + "\n")
                if mode != "disk":
                    self.assertNotIn("Spline coefficient streaming", result.stderr)
                if product == "coefficients":
                    self.assertNotIn("Query x", result.stderr)
                    self.assertNotIn("Sampling step", result.stderr)
                else:
                    self.assertEqual(self.read("values.csv"), "0.5,0.25\n1.5,2.25\n2.5,6.25\n")
        for method in ("lagrange", "barycentric"):
            result = self.invoke(interactive=True, answers=f"\n{method}\n\n0.001\nvalues\n2\n\n")
            for prompt in ("Computational memory", "Spline coefficient streaming", "Sampling step"):
                self.assertNotIn(prompt, result.stderr)

    def test_gb_capacity(self):
        for capacity, success in [("0.000000032 GB", False), ("0.00000012gb", True)]:
            result = self.invoke(interactive=True, success=success,
                                 answers=f"\nlagrange\n[0, 3]\n0\n-2\n1e100\n{capacity}\nvalues\n2\n\n")
            if not success:
                self.assertIn("exceed RAM capacity", result.stderr)

    @unittest.skipUnless(shutil.which("gnuplot"), "Gnuplot is not installed")
    def test_plots(self):
        for args in [("--capacity", 2, "--chunk", 1, "--step", 0.125), ("--at", 1.5), ("--at", 2)]:
            self.invoke("--plot", *args)
            svg = self.read("svg")
            self.assertIn("<svg", svg)
            self.assertIn("</svg>", svg)
            self.assertIn("Interpolation", svg)
            if args != ("--at", 1.5):
                self.assertIn("Samples", svg)
        for method in ("natural", "clamped", "not-a-knot", "lagrange", "barycentric"):
            for left, right in [(0, 2), (1, 3), (0, 3), (4, 5), (-2, 0)]:
                result = self.invoke("--method", method, "--range", 1, 2, "--plot", "--step", 0.3,
                                     "--query-range", left, right)
                svg = self.read("svg")
                self.assertIn("will be extrapolated", result.stderr)
                self.assertIn("Extrapolation", svg)
                self.assertIn("rgb(230, 126,  34)", svg)
                self.assertEqual("Interpolation" in svg, right >= 1 and left <= 2)
        self.invoke("--storage", "disk", "--chunk", 1, "--plot", "--query-range", -1, 4)
        self.assertIn("will be extrapolated", self.invoke("--plot", "--at", 4).stderr)

    @unittest.skipUnless(shutil.which("gnuplot"), "Gnuplot is not installed")
    def test_whole_input_plot_default(self):
        for mode in ("ram", "disk", "auto"):
            replies = f"\nnatural\n[1, 2]\n0.001\n{mode}\n" + ("1\n" if mode == "disk" else "")
            result = self.invoke(interactive=True, answers=replies + "plot\n\n0.25\n\n")
            implicit = self.read("svg")
            self.assertIn("will be extrapolated", result.stderr)
            self.assertIn("Interpolation", implicit)
            self.assertIn("Extrapolation", implicit)
            self.invoke("--range", 1, 2, "--storage", mode, "--plot", "--step", 0.25, "--query-range", 0, 3)
            self.assertEqual(implicit, self.read("svg"))


if __name__ == "__main__":
    unittest.main()
