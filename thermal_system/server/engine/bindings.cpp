#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "solver.hpp"

namespace py = pybind11;

PYBIND11_MODULE(thermal_engine, m) {
    // Expose the numerical result to Python.
    py::class_<Solution>(m, "Solution")
        .def_readonly("temperature", &Solution::temperature)
        .def_readonly("times", &Solution::times)
        .def_readonly("maximum", &Solution::maximum)
        .def_readonly("mean", &Solution::mean);

    // Release the Python GIL during native computation.
    m.def("solve", &solve, py::call_guard<py::gil_scoped_release>());
}
