#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "Config.hpp"
#include "MirrorPlasma.hpp"

namespace py = pybind11;

void init_mctrans_config(py::module_ &m) {
    // Enum for solve types
    py::enum_<MCTransConfig::SolveType>(m, "SolveType")
        .value("STEADY_STATE_MACH_SOLVE", MCTransConfig::SolveType::SteadyStateMachSolve,
               "Solve for Mach number with fixed temperature")
        .value("STEADY_STATE_TEMP_SOLVE", MCTransConfig::SolveType::SteadyStateTempSolve,
               "Solve for temperature with fixed voltage")
        .value("FREEWHEEL_SOLVE", MCTransConfig::SolveType::FreewheelSolve,
               "Freewheel decay simulation")
        .value("CAP_BANK_SOLVE", MCTransConfig::SolveType::CapBankSolve,
               "Capacitor bank discharge simulation")
        .export_values();

    // MCTransConfig class
    py::class_<MCTransConfig>(m, "MCTransConfig")
        .def(py::init<std::shared_ptr<MirrorPlasma>, double, double>(),
             py::arg("reference_plasma_state"),
             py::arg("delta_t") = 0.0005,
             py::arg("t_final") = 0.5,
             R"pbdoc(
                Create a MCTrans configuration object

                Parameters
                ----------
                reference_plasma_state : MirrorPlasma
                    The plasma object to simulate
                delta_t : float, optional
                    Output time step (seconds), default 0.0005
                t_final : float, optional
                    Final simulation time (seconds), default 0.5
             )pbdoc")

        .def("solve", &MCTransConfig::Solve,
             R"pbdoc(
                Run the simulation and return the solved plasma state

                Returns
                -------
                MirrorPlasma
                    The solved plasma state

                Notes
                -----
                The solve type is automatically determined based on the
                configuration of the MirrorPlasma object:
                - If ElectronTemperature > 0 and ImposedVoltage == 0: Mach solve
                - If ElectronTemperature == 0 and ImposedVoltage > 0: Temp solve
                - If ExternalResistance > 0: Freewheel solve
                - If CapBank == True: Capacitor bank solve
             )pbdoc")

        .def_readonly("type", &MCTransConfig::Type, "The solve type for this configuration")
        .def_readonly("reference_plasma_state", &MCTransConfig::ReferencePlasmaState,
                      "The reference plasma state");
}
