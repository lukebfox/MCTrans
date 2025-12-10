#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>

namespace py = pybind11;

// Forward declarations of module initializers
void init_mirror_plasma(py::module_ &m);
void init_mctrans_config(py::module_ &m);

PYBIND11_MODULE(MCTrans, m) {
    m.doc() = R"pbdoc(
        MCTrans++ Python Bindings
        =========================

        Core C++ bindings for the MCTrans++ fusion plasma simulation code.

        This module provides low-level access to the C++ MCTrans++ classes.

        Classes
        -------
        MirrorPlasma
            Main plasma simulation class containing all physics calculations
        MCTransConfig
            Configuration and solver class for running simulations
        SolveType
            Enum defining different simulation solve types

        Examples
        --------
        >>> import MCTrans as mct
        >>> params = {
        ...     'CentralCellField': 0.3,
        ...     'MirrorRatio': 10.0,
        ...     'AxialGapDistance': 0.15,
        ...     'PlasmaColumnWidth': 0.2,
        ...     'PlasmaLength': 0.6,
        ...     'WallRadius': 0.5,
        ...     'ElectronDensity': 0.1,
        ...     'ElectronTemperature': 1.0,
        ...     'Zeff': 3.0,
        ...     'Voltage': 0.0,
        ...     'IonToElectronTemperatureRatio': 1.0
        ... }
        >>> plasma = mct.MirrorPlasma(params, "Hydrogen")
        >>> config = mct.MCTransConfig(plasma)
        >>> result = config.solve()
        >>> print(f"Mach number: {result.mach_number}")
        >>> print(f"Beta: {result.beta():.3f}")

        Notes
        -----
        This module is automatically generated from the C++ source using pybind11.
        Parameter names and types should match the C++ interface exactly.

        See Also
        --------
        mctrans : High-level Python interface with Pydantic models
    )pbdoc";

    // Register the plasma and config classes
    init_mirror_plasma(m);
    init_mctrans_config(m);

    // Module-level version and metadata
    m.attr("__version__") = "0.5.0";

#ifdef VERSION_INFO
    m.attr("__version__") = VERSION_INFO;
#endif
}
