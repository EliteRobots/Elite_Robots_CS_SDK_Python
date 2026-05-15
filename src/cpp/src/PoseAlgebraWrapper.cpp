// SPDX-License-Identifier: MIT
// Copyright (c) 2025, Elite Robots.
#include "PoseAlgebraWrapper.hpp"

#include <pybind11/stl.h>

#ifndef ELITE_STATIC_LIBRARY
#define ELITE_STATIC_LIBRARY
#endif
#include <Elite/PoseAlgebraBase.hpp>

#if defined(ELITE_PY_BIND_ELITE_POSE_ALGEBRA_PLUGIN)
#include <ElitePoseAlgebra.hpp>
#endif

#if defined(ELITE_PY_BIND_EIGEN_POSE_ALGEBRA_PLUGIN)
#include <EigenPoseAlgebra.hpp>
#endif

namespace py = pybind11;

void bindPoseAlgebra(py::module_& m) {
    using namespace ELITE;

    py::class_<PoseMatrix>(m, "PoseMatrix")
        .def(py::init<>())
        .def_readwrite("data", &PoseMatrix::data, "4x4 pose matrix in row-major order.");

    py::class_<PoseDistance>(m, "PoseDistance")
        .def(py::init<>())
        .def_readwrite("linear_distance", &PoseDistance::linear_distance, "Linear distance in meters.")
        .def_readwrite("angular_distance", &PoseDistance::angular_distance, "Angular distance in radians.");

    py::enum_<PoseAlgebraError>(m, "PoseAlgebraError", py::arithmetic())
        .value("SUCCESS", PoseAlgebraError::SUCCESS)
        .value("INVALID_INPUT", PoseAlgebraError::INVALID_INPUT)
        .value("SINGULAR_MATRIX", PoseAlgebraError::SINGULAR_MATRIX)
        .value("INVALID_ROTATION_MATRIX", PoseAlgebraError::INVALID_ROTATION_MATRIX)
        .value("NUMERICAL_ERROR", PoseAlgebraError::NUMERICAL_ERROR)
        .value("UNSUPPORTED_OPERATION", PoseAlgebraError::UNSUPPORTED_OPERATION)
        .value("INTERNAL_ERROR", PoseAlgebraError::INTERNAL_ERROR)
        .export_values();

    py::class_<PoseAlgebraResult>(m, "PoseAlgebraResult")
        .def(py::init<>())
        .def_readwrite("error", &PoseAlgebraResult::error, "Operation status code.")
        .def_readwrite("message", &PoseAlgebraResult::message, "Human-readable details.");

    py::class_<PoseAlgebraBase, PoseAlgebraBaseSharedPtr> pose_algebra_base(
        m, "PoseAlgebraBase", "Base interface for pose algebra operations.");

    pose_algebra_base
        .def(
            "inverse",
            [](const PoseAlgebraBase& self, const PoseMatrix& pose) {
                PoseMatrix inverse_pose{};
                PoseAlgebraResult result{};
                bool ok = self.inverse(pose, inverse_pose, result);
                return py::make_tuple(ok, inverse_pose, result);
            },
            py::arg("pose"),
            R"doc(
                Invert a 4x4 pose matrix.

                Returns:
                    tuple: (ok, inverse_pose, result)
            )doc")
        .def(
            "inverse",
            [](const PoseAlgebraBase& self, const vector6d_t& pose) {
                vector6d_t inverse_pose{};
                PoseAlgebraResult result{};
                bool ok = self.inverse(pose, inverse_pose, result);
                return py::make_tuple(ok, inverse_pose, result);
            },
            py::arg("pose"),
            R"doc(
                Invert a 6D pose vector [x, y, z, roll, pitch, yaw].

                Returns:
                    tuple: (ok, inverse_pose, result)
            )doc")
        .def(
            "multiply",
            [](const PoseAlgebraBase& self, const PoseMatrix& left_pose, const PoseMatrix& right_pose) {
                PoseMatrix out_pose{};
                PoseAlgebraResult result{};
                bool ok = self.multiply(left_pose, right_pose, out_pose, result);
                return py::make_tuple(ok, out_pose, result);
            },
            py::arg("left_pose"), py::arg("right_pose"),
            R"doc(
                Compose two pose matrices.

                Returns:
                    tuple: (ok, out_pose, result)
            )doc")
        .def(
            "multiply",
            [](const PoseAlgebraBase& self, const vector6d_t& left_pose, const vector6d_t& right_pose) {
                vector6d_t out_pose{};
                PoseAlgebraResult result{};
                bool ok = self.multiply(left_pose, right_pose, out_pose, result);
                return py::make_tuple(ok, out_pose, result);
            },
            py::arg("left_pose"), py::arg("right_pose"),
            R"doc(
                Compose two 6D poses.

                Returns:
                    tuple: (ok, out_pose, result)
            )doc")
        .def(
            "add",
            [](const PoseAlgebraBase& self, const PoseMatrix& left_pose, const PoseMatrix& right_pose) {
                PoseMatrix out_pose{};
                PoseAlgebraResult result{};
                bool ok = self.add(left_pose, right_pose, out_pose, result);
                return py::make_tuple(ok, out_pose, result);
            },
            py::arg("left_pose"), py::arg("right_pose"),
            R"doc(
                Element-wise add two pose matrices.

                Returns:
                    tuple: (ok, out_pose, result)
            )doc")
        .def(
            "add",
            [](const PoseAlgebraBase& self, const vector6d_t& left_pose, const vector6d_t& right_pose) {
                vector6d_t out_pose{};
                PoseAlgebraResult result{};
                bool ok = self.add(left_pose, right_pose, out_pose, result);
                return py::make_tuple(ok, out_pose, result);
            },
            py::arg("left_pose"), py::arg("right_pose"),
            R"doc(
                Element-wise add two 6D poses.

                Returns:
                    tuple: (ok, out_pose, result)
            )doc")
        .def(
            "subtract",
            [](const PoseAlgebraBase& self, const PoseMatrix& left_pose, const PoseMatrix& right_pose) {
                PoseMatrix out_pose{};
                PoseAlgebraResult result{};
                bool ok = self.subtract(left_pose, right_pose, out_pose, result);
                return py::make_tuple(ok, out_pose, result);
            },
            py::arg("left_pose"), py::arg("right_pose"),
            R"doc(
                Element-wise subtract two pose matrices.

                Returns:
                    tuple: (ok, out_pose, result)
            )doc")
        .def(
            "subtract",
            [](const PoseAlgebraBase& self, const vector6d_t& left_pose, const vector6d_t& right_pose) {
                vector6d_t out_pose{};
                PoseAlgebraResult result{};
                bool ok = self.subtract(left_pose, right_pose, out_pose, result);
                return py::make_tuple(ok, out_pose, result);
            },
            py::arg("left_pose"), py::arg("right_pose"),
            R"doc(
                Element-wise subtract two 6D poses.

                Returns:
                    tuple: (ok, out_pose, result)
            )doc")
        .def(
            "vectorToMatrix",
            [](const PoseAlgebraBase& self, const vector6d_t& pose_vector) {
                PoseMatrix pose_matrix{};
                PoseAlgebraResult result{};
                bool ok = self.vectorToMatrix(pose_vector, pose_matrix, result);
                return py::make_tuple(ok, pose_matrix, result);
            },
            py::arg("pose_vector"),
            R"doc(
                Convert a 6D pose vector to a 4x4 pose matrix.

                Returns:
                    tuple: (ok, pose_matrix, result)
            )doc")
        .def(
            "matrixToVector",
            [](const PoseAlgebraBase& self, const PoseMatrix& pose_matrix) {
                vector6d_t pose_vector{};
                PoseAlgebraResult result{};
                bool ok = self.matrixToVector(pose_matrix, pose_vector, result);
                return py::make_tuple(ok, pose_vector, result);
            },
            py::arg("pose_matrix"),
            R"doc(
                Convert a 4x4 pose matrix to a 6D pose vector.

                Returns:
                    tuple: (ok, pose_vector, result)
            )doc")
        .def(
            "distance",
            [](const PoseAlgebraBase& self, const PoseMatrix& pose_a, const PoseMatrix& pose_b) {
                PoseDistance out_distance{};
                PoseAlgebraResult result{};
                bool ok = self.distance(pose_a, pose_b, out_distance, result);
                return py::make_tuple(ok, out_distance, result);
            },
            py::arg("pose_a"), py::arg("pose_b"),
            R"doc(
                Compute linear and angular distances between two pose matrices.

                Returns:
                    tuple: (ok, out_distance, result)
            )doc")
        .def(
            "distance",
            [](const PoseAlgebraBase& self, const vector6d_t& pose_a, const vector6d_t& pose_b) {
                PoseDistance out_distance{};
                PoseAlgebraResult result{};
                bool ok = self.distance(pose_a, pose_b, out_distance, result);
                return py::make_tuple(ok, out_distance, result);
            },
            py::arg("pose_a"), py::arg("pose_b"),
            R"doc(
                Compute linear and angular distances between two 6D poses.

                Returns:
                    tuple: (ok, out_distance, result)
            )doc")
        .def(
            "worldToLocal",
            [](const PoseAlgebraBase& self, const PoseMatrix& world_ref_pose, const PoseMatrix& world_pose) {
                PoseMatrix local_pose{};
                PoseAlgebraResult result{};
                bool ok = self.worldToLocal(world_ref_pose, world_pose, local_pose, result);
                return py::make_tuple(ok, local_pose, result);
            },
            py::arg("world_ref_pose"), py::arg("world_pose"),
            R"doc(
                Convert a pose matrix from world frame to local frame.

                Returns:
                    tuple: (ok, local_pose, result)
            )doc")
        .def(
            "worldToLocal",
            [](const PoseAlgebraBase& self, const vector6d_t& world_ref_pose, const vector6d_t& world_pose) {
                vector6d_t local_pose{};
                PoseAlgebraResult result{};
                bool ok = self.worldToLocal(world_ref_pose, world_pose, local_pose, result);
                return py::make_tuple(ok, local_pose, result);
            },
            py::arg("world_ref_pose"), py::arg("world_pose"),
            R"doc(
                Convert a 6D pose from world frame to local frame.

                Returns:
                    tuple: (ok, local_pose, result)
            )doc")
        .def(
            "localToWorld",
            [](const PoseAlgebraBase& self, const PoseMatrix& world_ref_pose, const PoseMatrix& local_pose) {
                PoseMatrix world_pose{};
                PoseAlgebraResult result{};
                bool ok = self.localToWorld(world_ref_pose, local_pose, world_pose, result);
                return py::make_tuple(ok, world_pose, result);
            },
            py::arg("world_ref_pose"), py::arg("local_pose"),
            R"doc(
                Convert a pose matrix from local frame to world frame.

                Returns:
                    tuple: (ok, world_pose, result)
            )doc")
        .def(
            "localToWorld",
            [](const PoseAlgebraBase& self, const vector6d_t& world_ref_pose, const vector6d_t& local_pose) {
                vector6d_t world_pose{};
                PoseAlgebraResult result{};
                bool ok = self.localToWorld(world_ref_pose, local_pose, world_pose, result);
                return py::make_tuple(ok, world_pose, result);
            },
            py::arg("world_ref_pose"), py::arg("local_pose"),
            R"doc(
                Convert a 6D pose from local frame to world frame.

                Returns:
                    tuple: (ok, world_pose, result)
            )doc")
        .def_static("setSuccess", &PoseAlgebraBase::setSuccess, py::arg("result"),
                    "Mark a PoseAlgebraResult as success.")
        .def_static("setError", &PoseAlgebraBase::setError, py::arg("result"), py::arg("error"), py::arg("message"),
                    "Set an error code and message into PoseAlgebraResult.")
        .def_static("clamp", &PoseAlgebraBase::clamp, py::arg("value"), py::arg("low"), py::arg("high"),
                    "Clamp a value into [low, high].")
        .def_static("safeAcos", &PoseAlgebraBase::safeAcos, py::arg("cos_theta"),
                    "Safe acos with domain clamping.")
        .def_static(
            "validateVectorFinite",
            [](const vector6d_t& pose, const std::string& name) {
                PoseAlgebraResult result{};
                bool ok = PoseAlgebraBase::validateVectorFinite(pose, result, name);
                return py::make_tuple(ok, result);
            },
            py::arg("pose"), py::arg("name"),
            "Validate that all vector elements are finite. Returns (ok, result).")
        .def_static(
            "validateMatrixFinite",
            [](const PoseMatrix& pose, const std::string& name) {
                PoseAlgebraResult result{};
                bool ok = PoseAlgebraBase::validateMatrixFinite(pose, result, name);
                return py::make_tuple(ok, result);
            },
            py::arg("pose"), py::arg("name"),
            "Validate that all matrix elements are finite. Returns (ok, result).")
        .def_static("determinant3x3", &PoseAlgebraBase::determinant3x3, py::arg("pose"),
                    "Compute determinant of the top-left 3x3 rotation matrix.");

    pose_algebra_base.attr("ZERO_TOLERANCE") = py::float_(PoseAlgebraBase::ZERO_TOLERANCE);

#if defined(ELITE_PY_BIND_ELITE_POSE_ALGEBRA_PLUGIN)
    py::class_<ElitePoseAlgebra, PoseAlgebraBase, std::shared_ptr<ElitePoseAlgebra>>(
        m, "ElitePoseAlgebra", "Elite pose algebra plugin implementation.");
#endif

#if defined(ELITE_PY_BIND_EIGEN_POSE_ALGEBRA_PLUGIN)
    py::class_<EigenPoseAlgebra, PoseAlgebraBase, std::shared_ptr<EigenPoseAlgebra>>(
        m, "EigenPoseAlgebra", "Eigen pose algebra plugin implementation.");
#endif
}
