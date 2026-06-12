// SPDX-License-Identifier: MIT
// Copyright (c) 2025, Elite Robots.
#include "PrimaryStatePackage.hpp"

#include "Elite/PrimaryPackage.hpp"
#include "Elite/PrimaryStatePackage.hpp"

#include <memory>

namespace py = pybind11;
using namespace ELITE;

void bindPrimaryStatePackage(py::module_& m) {
    py::class_<RobotModeData>(m, "RobotModeData")
        .def(py::init<>())
        .def_readonly("timestamp", &RobotModeData::timestamp)
        .def_readonly("is_robot_power_on", &RobotModeData::is_robot_power_on)
        .def_readonly("is_emergency_stopped", &RobotModeData::is_emergency_stopped)
        .def_readonly("is_robot_protective_stopped", &RobotModeData::is_robot_protective_stopped)
        .def_readonly("is_task_running", &RobotModeData::is_task_running)
        .def_readonly("is_task_paused", &RobotModeData::is_task_paused)
        .def_readonly("robot_mode", &RobotModeData::robot_mode)
        .def_readonly("robot_control_mode", &RobotModeData::robot_control_mode)
        .def_readonly("target_speed_fraction", &RobotModeData::target_speed_fraction)
        .def_readonly("speed_scaling", &RobotModeData::speed_scaling)
        .def_readonly("target_speed_fraction_limit", &RobotModeData::target_speed_fraction_limit)
        .def_readonly("robot_speed_mode", &RobotModeData::robot_speed_mode)
        .def_readonly("is_in_package_mode", &RobotModeData::is_in_package_mode);

    py::class_<MasterBoardData>(m, "MasterBoardData")
        .def(py::init<>())
        .def_readonly("safety_mode", &MasterBoardData::safety_mode)
        .def_readonly("is_robot_in_reduced_mode", &MasterBoardData::is_robot_in_reduced_mode)
        .def_readonly("operational_mode_selector_input", &MasterBoardData::operational_mode_selector_input)
        .def_readonly("threeposition_enabling_device_input", &MasterBoardData::threeposition_enabling_device_input)
        .def_readonly("internal_use", &MasterBoardData::internal_use);

    py::class_<RobotModeDataPackage, PrimaryPackage, std::shared_ptr<RobotModeDataPackage>>(m, "RobotModeDataPackage")
        .def(py::init<>())
        .def("data", &RobotModeDataPackage::data,
             R"doc(
                Get parsed RobotModeData snapshot.

                Returns:
                    RobotModeData: Parsed data snapshot
             )doc");

    py::class_<MasterBoardDataPackage, PrimaryPackage, std::shared_ptr<MasterBoardDataPackage>>(m, "MasterBoardDataPackage")
        .def(py::init<>())
        .def("data", &MasterBoardDataPackage::data,
             R"doc(
                Get parsed MasterBoardData snapshot.

                Returns:
                    MasterBoardData: Parsed data snapshot
             )doc");
}
