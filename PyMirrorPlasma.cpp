#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "MirrorPlasma.hpp"

namespace py = pybind11;

void init_mirror_plasma(py::module_ &m) {
    py::class_<Species_t>(m, "Species")
        .def_readonly("charge", &Species_t::Charge, "Ion charge in units of e")
        .def_readonly("mass", &Species_t::Mass, "Ion mass in proton masses")
        .def_readonly("name", &Species_t::Name, "Species name");

    py::class_<MirrorPlasma, std::shared_ptr<MirrorPlasma>>(m, "MirrorPlasma")
        // Constructor
        .def(py::init<const std::map<std::string, double>&, std::string, bool,
                      std::optional<bool>, std::optional<bool>, bool, bool, bool,
                      std::string, std::string, std::string>(),
             py::arg("parameter_map"),
             py::arg("fuel_name"),
             py::arg("report_thrust") = false,
             py::arg("include_alpha_heating") = std::nullopt,
             py::arg("report_nuclear_diagnostics") = std::nullopt,
             py::arg("use_ambipolar_phi") = true,
             py::arg("collisions") = false,
             py::arg("include_cx_losses") = false,
             py::arg("ascii_output") = "",
             py::arg("netcdf_output") = "",
             py::arg("voltage_trace") = "")

        // Plasma species and geometry
        .def_readonly("ion_species", &MirrorPlasma::IonSpecies, "Ion species properties")
        .def_readonly("mirror_ratio", &MirrorPlasma::MirrorRatio, "Mirror ratio (B_throat/B_center)")
        .def_readonly("plasma_column_width", &MirrorPlasma::PlasmaColumnWidth, "Radial width of plasma column (m)")
        .def_readonly("plasma_length", &MirrorPlasma::PlasmaLength, "Axial length of plasma (m)")
        .def_readonly("wall_radius", &MirrorPlasma::WallRadius, "First wall radius (m)")
        .def_readonly("axial_gap_distance", &MirrorPlasma::AxialGapDistance, "Inner plasma radius (m)")
        .def_readonly("central_cell_field_strength", &MirrorPlasma::CentralCellFieldStrength, "Central cell magnetic field (T)")

        // Plasma state variables
        .def_readwrite("ion_density", &MirrorPlasma::IonDensity, "Ion density (10^20 m^-3)")
        .def_readwrite("ion_temperature", &MirrorPlasma::IonTemperature, "Ion temperature (keV)")
        .def_readwrite("electron_density", &MirrorPlasma::ElectronDensity, "Electron density (10^20 m^-3)")
        .def_readwrite("electron_temperature", &MirrorPlasma::ElectronTemperature, "Electron temperature (keV)")
        .def_readwrite("neutral_density", &MirrorPlasma::NeutralDensity, "Neutral density (10^20 m^-3)")
        .def_readwrite("mach_number", &MirrorPlasma::MachNumber, "Sonic Mach number")
        .def_readwrite("zeff", &MirrorPlasma::Zeff, "Effective charge")

        // Operating parameters
        .def_readwrite("imposed_voltage", &MirrorPlasma::ImposedVoltage, "Applied voltage (V)")
        .def_readwrite("auxiliary_heating", &MirrorPlasma::AuxiliaryHeating, "Auxiliary heating power (MW)")
        .def_readonly("fuelling_rate", &MirrorPlasma::FuellingRate, "Particle fuelling rate")

        // Geometry methods
        .def("plasma_volume", &MirrorPlasma::PlasmaVolume, "Calculate plasma volume (m^3)")
        .def("wall_area", &MirrorPlasma::WallArea, "Calculate wall area (m^2)")
        .def("plasma_inner_radius", &MirrorPlasma::PlasmaInnerRadius, "Inner plasma radius (m)")
        .def("plasma_outer_radius", &MirrorPlasma::PlasmaOuterRadius, "Outer plasma radius (m)")
        .def("plasma_central_radius", &MirrorPlasma::PlasmaCentralRadius, "Central plasma radius (m)")

        // Physics calculations - Basic properties
        .def("sound_speed", &MirrorPlasma::SoundSpeed, "Sound speed (m/s)")
        .def("electric_potential", &MirrorPlasma::ElectricPotential, "Electric potential (V)")
        .def("ion_larmor_radius", &MirrorPlasma::IonLarmorRadius, "Ion Larmor radius (m)")
        .def("beta", &MirrorPlasma::Beta, "Plasma beta")
        .def("debye_length", &MirrorPlasma::DebyeLength, "Debye length (m)")
        .def("alfven_mach_number", &MirrorPlasma::AlfvenMachNumber, "Alfven Mach number")

        // Energy calculations
        .def("kinetic_energy", &MirrorPlasma::KineticEnergy, "Kinetic energy (J)")
        .def("thermal_energy", &MirrorPlasma::ThermalEnergy, "Thermal energy (J)")
        .def("energy_confinement_time", &MirrorPlasma::EnergyConfinementTime, "Energy confinement time (s)")

        // Heating and losses
        .def("electron_heating", &MirrorPlasma::ElectronHeating, "Electron heating rate (W/m^3)")
        .def("ion_heating", &MirrorPlasma::IonHeating, "Ion heating rate (W/m^3)")
        .def("electron_heat_losses", &MirrorPlasma::ElectronHeatLosses, "Electron heat loss rate (W/m^3)")
        .def("ion_heat_losses", &MirrorPlasma::IonHeatLosses, "Ion heat loss rate (W/m^3)")
        .def("viscous_heating", &MirrorPlasma::ViscousHeating, "Viscous heating rate (W/m^3)")

        .def("classical_heat_losses", &MirrorPlasma::ClassicalHeatLosses, "Classical heat losses (W/m^3)")
        .def("radiation_losses", &MirrorPlasma::RadiationLosses, "Radiation losses (W/m^3)")
        .def("bremsstrahlung_losses", &MirrorPlasma::BremsstrahlungLosses, "Bremsstrahlung losses (W/m^3)")
        .def("cyclotron_losses", &MirrorPlasma::CyclotronLosses, "Cyclotron losses (W/m^3)")

        // Particle losses
        .def("classical_ion_particle_losses", &MirrorPlasma::ClassicalIonParticleLosses, "Classical ion particle losses (1/s)")
        .def("classical_electron_particle_losses", &MirrorPlasma::ClassicalElectronParticleLosses, "Classical electron particle losses (1/s)")
        .def("parallel_ion_particle_loss", &MirrorPlasma::ParallelIonParticleLoss, "Parallel ion particle loss (1/s)")
        .def("parallel_electron_particle_loss", &MirrorPlasma::ParallelElectronParticleLoss, "Parallel electron particle loss (1/s)")

        // Heat losses - perpendicular (classical)
        .def("classical_ion_heat_loss", &MirrorPlasma::ClassicalIonHeatLoss, "Classical ion heat loss (W/m^3)")
        .def("classical_electron_heat_loss", &MirrorPlasma::ClassicalElectronHeatLoss, "Classical electron heat loss (W/m^3)")
        .def("classical_viscosity", &MirrorPlasma::ClassicalViscosity, "Classical viscosity (Pa·s)")

        // Heat losses - parallel (Pastukhov)
        .def("parallel_ion_heat_loss", &MirrorPlasma::ParallelIonHeatLoss, "Parallel ion heat loss (W/m^3)")
        .def("parallel_electron_heat_loss", &MirrorPlasma::ParallelElectronHeatLoss, "Parallel electron heat loss (W/m^3)")

        // Charge exchange losses
        .def("cx_loss_rate", &MirrorPlasma::CXLossRate, "Charge exchange loss rate (1/s)")
        .def("cx_heat_losses", &MirrorPlasma::CXHeatLosses, "Charge exchange heat losses (W/m^3)")
        .def("cx_momentum_losses", &MirrorPlasma::CXMomentumLosses, "Charge exchange momentum losses (N/m^3)")

        // Fusion reactions (for DT fuel)
        .def("fusion_alpha_power_density", &MirrorPlasma::FusionAlphaPowerDensity, "Fusion alpha power density (W/m^3)")
        .def("alpha_production_rate", &MirrorPlasma::AlphaProductionRate, "Alpha production rate (1/(s·m^3))")
        .def("alpha_heating", &MirrorPlasma::AlphaHeating, "Alpha heating rate (W/m^3)")
        .def("neutron_output", &MirrorPlasma::NeutronOutput, "Neutron power output (W)")
        .def("thermal_power_output", &MirrorPlasma::ThermalPowerOutput, "Thermal power output (W)")
        .def("neutron_wall_loading", &MirrorPlasma::NeutronWallLoading, "Neutron wall loading (MW/m^2)")
        .def("dd_neutron_rate", &MirrorPlasma::DDNeutronRate, "DD neutron production rate (1/s)")

        // Collision times
        .def("electron_collision_time", &MirrorPlasma::ElectronCollisionTime, "Electron collision time (s)")
        .def("ion_collision_time", &MirrorPlasma::IonCollisionTime, "Ion collision time (s)")
        .def("collisional_temperature_equilibration_time", &MirrorPlasma::CollisionalTemperatureEquilibrationTime,
             "Temperature equilibration time (s)")
        .def("ion_to_electron_heat_transfer", &MirrorPlasma::IonToElectronHeatTransfer, "Ion-electron heat transfer (W/m^3)")

        // Angular momentum and rotation
        .def("angular_momentum_per_particle", &MirrorPlasma::AngularMomentumPerParticle, "Angular momentum per particle (J·s)")
        .def("moment_of_inertia", &MirrorPlasma::MomentOfInertia, "Moment of inertia (kg·m^2)")
        .def("viscous_torque", &MirrorPlasma::ViscousTorque, "Viscous torque (N·m)")
        .def("total_angular_momentum_losses", &MirrorPlasma::TotalAngularMomentumLosses, "Total angular momentum losses (N·m)")
        .def("parallel_angular_momentum_loss_rate", &MirrorPlasma::ParallelAngularMomentumLossRate, "Parallel angular momentum loss (N·m)")

        // Electrical properties
        .def("radial_current", &MirrorPlasma::RadialCurrent, "Radial current (A)")
        .def("centrifugal_potential", &MirrorPlasma::CentrifugalPotential, "Centrifugal potential (V)")

        // Dimensionless parameters
        .def("nu_star", &MirrorPlasma::NuStar, "Collisionality parameter nu*")
        .def("ion_cyclotron_frequency", &MirrorPlasma::IonCyclotronFrequency, "Ion cyclotron frequency (rad/s)")
        .def("electron_cyclotron_frequency", &MirrorPlasma::ElectronCyclotronFrequency, "Electron cyclotron frequency (rad/s)")

        // Utility methods
        .def("compute_steady_state_neutrals", &MirrorPlasma::ComputeSteadyStateNeutrals,
             "Compute steady-state neutral density")
        .def("update_phi", &MirrorPlasma::UpdatePhi, "Update electric potential")
        .def("ambipolar_phi", &MirrorPlasma::AmbipolarPhi, "Calculate ambipolar potential (V)")

        // Output methods
        .def("print_report",
             py::overload_cast<const std::map<std::string, double>*, int, int>(&MirrorPlasma::PrintReport),
             py::arg("parameter_map") = nullptr,
             py::arg("current_run") = 1,
             py::arg("total_run") = 1,
             "Print simulation report")
        .def("write_netcdf_report",
             &MirrorPlasma::WriteNetCDFReport,
             py::arg("parameter_map") = nullptr,
             py::arg("current_run") = 1,
             py::arg("total_run") = 1,
             "Write NetCDF report")

        // Time-dependent simulation methods
        .def("initialise_netcdf", &MirrorPlasma::InitialiseNetCDF, "Initialize NetCDF output")
        .def("write_timeslice", &MirrorPlasma::WriteTimeslice, py::arg("time"), "Write a time slice to NetCDF")
        .def("finalise_netcdf", &MirrorPlasma::FinaliseNetCDF, "Finalize NetCDF output")

        // Configuration flags
        .def_readonly("include_alpha_heating", &MirrorPlasma::IncludeAlphaHeating, "Include alpha heating in simulation")
        .def_readonly("report_nuclear_diagnostics", &MirrorPlasma::ReportNuclearDiagnostics, "Report nuclear diagnostics")
        .def_readonly("include_cx_losses", &MirrorPlasma::IncludeCXLosses, "Include charge exchange losses")
        .def_readonly("is_steady", &MirrorPlasma::isSteady, "Is steady-state simulation")
        .def_readonly("is_time_dependent", &MirrorPlasma::isTimeDependent, "Is time-dependent simulation");
}
