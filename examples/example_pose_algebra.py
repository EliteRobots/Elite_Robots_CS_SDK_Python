#!/usr/bin/env python3
"""
Pose algebra example for elite_cs_sdk.

This script mirrors the flow of the C++ pose_algebra_example:
1) Load pose algebra plugin by ClassLoader.
2) Create PoseAlgebraBase instance from plugin class name.
3) Run matrix/vector pose operations and print results.

Usage:
    python examples/example_pose_algebra.py
    python examples/example_pose_algebra.py --plugin-class ELITE::ElitePoseAlgebra
    python examples/example_pose_algebra.py --plugin-class ELITE::ElitePoseAlgebra --plugin-path /abs/path/to/libelite_pose_algebra.so
"""

import argparse
from pathlib import Path
import platform
import sys

import elite_cs_sdk as cs

# New pose algebra bindings may not be re-exported by elite_cs_sdk.__init__ in all builds.
# Fallback to native extension module to ensure ClassLoader/PoseAlgebraBase availability.
try:
    import elite_cs_sdk.elite_cs_sdk_python as cs_native
except Exception:
    cs_native = cs


def _fmt_vec(vec):
    return "[" + ", ".join(f"{float(x):.6f}" for x in vec) + "]"


def _print_vec(name, vec):
    print(f"{name}: {_fmt_vec(vec)}")


def _print_matrix(name, mat):
    print(f"{name}:")
    for row in mat.data:
        print("  [" + ", ".join(f"{float(x):.6f}" for x in row) + "]")


def _resolve_plugin_path(plugin_path_arg, plugin_class):
    if plugin_path_arg:
        user_path = Path(plugin_path_arg).expanduser().resolve()
        if not user_path.exists():
            raise FileNotFoundError(f"Plugin file not found: {user_path}")
        return user_path

    module_dir = Path(cs_native.__file__).resolve().parent

    preferred_name = {
        "Linux": (
            "libelite_pose_algebra.so"
            if "ElitePoseAlgebra" in plugin_class
            else "libelite_eigen_pose_algebra.so"
        ),
        "Windows": (
            "elite_pose_algebra.dll"
            if "ElitePoseAlgebra" in plugin_class
            else "elite_eigen_pose_algebra.dll"
        ),
        "Darwin": (
            "libelite_pose_algebra.dylib"
            if "ElitePoseAlgebra" in plugin_class
            else "libelite_eigen_pose_algebra.dylib"
        ),
    }.get(platform.system())

    if preferred_name:
        preferred = module_dir / preferred_name
        if preferred.exists():
            return preferred

    candidates = list(module_dir.glob("*pose*algebra*.so"))
    candidates += list(module_dir.glob("*pose*algebra*.dll"))
    candidates += list(module_dir.glob("*pose*algebra*.dylib"))
    if candidates:
        return candidates[0]

    raise FileNotFoundError(
        "Pose algebra plugin library was not found in installed package. "
        f"Checked under: {module_dir}"
    )


def _check_result(operation, ret):
    ok = ret[0]
    result = ret[-1]
    if not ok:
        print(
            f"[ERROR] {operation} failed: "
            f"error={getattr(result, 'error', 'UNKNOWN')}, "
            f"message={getattr(result, 'message', '')}",
            file=sys.stderr,
        )
    return ok


def main():
    parser = argparse.ArgumentParser(description="Run pose algebra operations with plugin.")
    parser.add_argument(
        "--plugin-class",
        default="ELITE::EigenPoseAlgebra",
        help="Plugin class name (default: ELITE::EigenPoseAlgebra)",
    )
    parser.add_argument(
        "--plugin-path",
        default="",
        help="Optional absolute path to pose algebra plugin library",
    )
    args = parser.parse_args()

    if not hasattr(cs_native, "ClassLoader"):
        print(
            "[ERROR] Current Python package does not expose ClassLoader. "
            "Please reinstall the latest built wheel.",
            file=sys.stderr,
        )
        return 1

    try:
        plugin_path = _resolve_plugin_path(args.plugin_path or None, args.plugin_class)
    except FileNotFoundError as ex:
        print(f"[ERROR] {ex}", file=sys.stderr)
        return 1

    print(f"[INFO] Loading pose algebra plugin: {plugin_path}")

    loader = cs_native.ClassLoader(str(plugin_path))
    if not loader.loadLib():
        print("[ERROR] Failed to load pose algebra plugin library", file=sys.stderr)
        return 1

    pose_algebra = loader.createPoseAlgebraInstance(args.plugin_class)
    if pose_algebra is None:
        print(
            f"[ERROR] Failed to create PoseAlgebraBase instance: {args.plugin_class}",
            file=sys.stderr,
        )
        return 1

    base_pose = [0.4, -0.2, 0.5, 0.1, 0.2, -0.3]
    tool_offset = [0.05, 0.0, 0.12, 0.0, 0.0, 1.570796]

    ret_base_matrix = pose_algebra.vectorToMatrix(base_pose)
    if not _check_result("vectorToMatrix(base_pose)", ret_base_matrix):
        return 1
    base_matrix = ret_base_matrix[1]

    ret_tool_matrix = pose_algebra.vectorToMatrix(tool_offset)
    if not _check_result("vectorToMatrix(tool_offset)", ret_tool_matrix):
        return 1
    tool_matrix = ret_tool_matrix[1]

    ret_composed_matrix = pose_algebra.multiply(base_matrix, tool_matrix)
    if not _check_result("multiply(base_matrix, tool_matrix)", ret_composed_matrix):
        return 1
    composed_matrix = ret_composed_matrix[1]

    ret_tool_in_base_matrix = pose_algebra.worldToLocal(base_matrix, composed_matrix)
    if not _check_result("worldToLocal(base_matrix, composed_matrix)", ret_tool_in_base_matrix):
        return 1
    tool_in_base_matrix = ret_tool_in_base_matrix[1]

    ret_recovered_world_matrix = pose_algebra.localToWorld(base_matrix, tool_in_base_matrix)
    if not _check_result("localToWorld(base_matrix, tool_in_base_matrix)", ret_recovered_world_matrix):
        return 1
    recovered_world_matrix = ret_recovered_world_matrix[1]

    ret_inverse_base_matrix = pose_algebra.inverse(base_matrix)
    if not _check_result("inverse(base_matrix)", ret_inverse_base_matrix):
        return 1
    inverse_base_matrix = ret_inverse_base_matrix[1]

    ret_identity = pose_algebra.multiply(base_matrix, inverse_base_matrix)
    if not _check_result("multiply(base_matrix, inverse_base_matrix)", ret_identity):
        return 1
    identity_check = ret_identity[1]

    ret_composed_pose = pose_algebra.matrixToVector(composed_matrix)
    if not _check_result("matrixToVector(composed_matrix)", ret_composed_pose):
        return 1
    composed_pose = ret_composed_pose[1]

    ret_tool_in_base_pose = pose_algebra.worldToLocal(base_pose, composed_pose)
    if not _check_result("worldToLocal(base_pose, composed_pose)", ret_tool_in_base_pose):
        return 1
    tool_in_base_pose = ret_tool_in_base_pose[1]

    ret_recovered_world_pose = pose_algebra.localToWorld(base_pose, tool_in_base_pose)
    if not _check_result("localToWorld(base_pose, tool_in_base_pose)", ret_recovered_world_pose):
        return 1
    recovered_world_pose = ret_recovered_world_pose[1]

    ret_added = pose_algebra.add(base_pose, tool_offset)
    if not _check_result("add(base_pose, tool_offset)", ret_added):
        return 1
    added_pose = ret_added[1]

    ret_recovered = pose_algebra.subtract(added_pose, tool_offset)
    if not _check_result("subtract(added_pose, tool_offset)", ret_recovered):
        return 1
    recovered_pose = ret_recovered[1]

    ret_distance = pose_algebra.distance(base_pose, composed_pose)
    if not _check_result("distance(base_pose, composed_pose)", ret_distance):
        return 1
    dist_pose = ret_distance[1]

    print("=== Pose Algebra Example ===")
    print(f"plugin_class: {args.plugin_class}")
    _print_vec("base_pose", base_pose)
    _print_vec("tool_offset", tool_offset)
    _print_matrix("base_matrix", base_matrix)
    _print_matrix("composed_matrix", composed_matrix)
    _print_matrix("tool_in_base_matrix", tool_in_base_matrix)
    _print_matrix("recovered_world_matrix", recovered_world_matrix)
    _print_matrix("identity_check", identity_check)
    _print_vec("composed_pose", composed_pose)
    _print_vec("tool_in_base_pose", tool_in_base_pose)
    _print_vec("recovered_world_pose", recovered_world_pose)
    _print_vec("added_pose", added_pose)
    _print_vec("recovered_pose", recovered_pose)
    print(f"distance.linear_distance:  {float(dist_pose.linear_distance):.6f}")
    print(f"distance.angular_distance: {float(dist_pose.angular_distance):.6f}")
    print("[INFO] Pose algebra example finished successfully")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as ex:
        print(f"[ERROR] Unexpected exception: {ex}", file=sys.stderr)
        sys.exit(1)
