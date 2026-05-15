# Pose Algebra

## Overview

The Pose Algebra module provides matrix/vector pose operations in Python by loading pose plugins at runtime.

Main interfaces:

- PoseMatrix
- PoseDistance
- PoseAlgebraError
- PoseAlgebraResult
- PoseAlgebraBase
- ElitePoseAlgebra (available when built with ELITE_COMPILE_POSE_ALG_PLUGIN=ON)
- EigenPoseAlgebra (available when built with ELITE_COMPILE_POSE_ALG_PLUGIN=ON)
- ClassLoader.createPoseAlgebraInstance

## Import

In the current version, Pose Algebra related types are exported by the extension module:

```python
from elite_cs_sdk.elite_cs_sdk_python import (
    ClassLoader,
    PoseMatrix,
    PoseDistance,
    PoseAlgebraError,
    PoseAlgebraResult,
    PoseAlgebraBase,
    ElitePoseAlgebra,
    EigenPoseAlgebra,
)
```

## PoseAlgebraError Enum

```python
class PoseAlgebraError(Enum):
    SUCCESS
    INVALID_INPUT
    SINGULAR_MATRIX
    INVALID_ROTATION_MATRIX
    NUMERICAL_ERROR
    UNSUPPORTED_OPERATION
    INTERNAL_ERROR
```

Meaning of common values:

- SUCCESS: operation completed successfully.
- INVALID_INPUT: input data is malformed, non-finite, or not a valid pose representation.
- SINGULAR_MATRIX: matrix inverse failed because the transform is singular.
- INVALID_ROTATION_MATRIX: rotation block is not a valid orthonormal rotation matrix.
- NUMERICAL_ERROR: numerical instability or precision issue occurred.
- UNSUPPORTED_OPERATION: selected plugin does not support that operation.
- INTERNAL_ERROR: unexpected internal failure.

## PoseAlgebraResult

```python
class PoseAlgebraResult:
    error: PoseAlgebraError
    message: str
```

- error: machine-readable status for programmatic checks.
- message: human-readable detail for logs and debugging.

## PoseMatrix

```python
class PoseMatrix:
    data: list[list[float]]  # 4x4
```

Represents a homogeneous transform:

- top-left 3x3: rotation.
- last column (first 3 rows): translation.
- last row: expected to be [0, 0, 0, 1].

## PoseDistance

```python
class PoseDistance:
    linear_distance: float
    angular_distance: float
```

- linear_distance: translation difference in meters.
- angular_distance: orientation difference in radians.

## ClassLoader

### Constructor

```python
ClassLoader(lib_path: str)
```

- lib_path: absolute path to plugin shared library.

### Load plugin library

```python
loadLib() -> bool
```

Loads the shared library from lib_path. Must be called before creating plugin instances.

### Check loaded state

```python
hasLoadedLib() -> bool
```

Returns whether the target library has been loaded successfully.

### Create pose algebra instance

```python
createPoseAlgebraInstance(derived_class_name: str) -> PoseAlgebraBase | None
```

- derived_class_name: registered derived class name, e.g. ELITE::EigenPoseAlgebra.
- Returns a ready-to-use PoseAlgebraBase instance on success, otherwise None.

## PoseAlgebraBase

### Constants

```python
PoseAlgebraBase.ZERO_TOLERANCE: float
```

Recommended numeric tolerance for matrix validity checks.

### Core operations

```python
inverse(pose_matrix: PoseMatrix) -> tuple[bool, PoseMatrix, PoseAlgebraResult]
inverse(pose_vector: list[float]) -> tuple[bool, list[float], PoseAlgebraResult]

multiply(left_pose: PoseMatrix, right_pose: PoseMatrix) -> tuple[bool, PoseMatrix, PoseAlgebraResult]
multiply(left_pose: list[float], right_pose: list[float]) -> tuple[bool, list[float], PoseAlgebraResult]

add(left_pose: PoseMatrix, right_pose: PoseMatrix) -> tuple[bool, PoseMatrix, PoseAlgebraResult]
add(left_pose: list[float], right_pose: list[float]) -> tuple[bool, list[float], PoseAlgebraResult]

subtract(left_pose: PoseMatrix, right_pose: PoseMatrix) -> tuple[bool, PoseMatrix, PoseAlgebraResult]
subtract(left_pose: list[float], right_pose: list[float]) -> tuple[bool, list[float], PoseAlgebraResult]

vectorToMatrix(pose_vector: list[float]) -> tuple[bool, PoseMatrix, PoseAlgebraResult]
matrixToVector(pose_matrix: PoseMatrix) -> tuple[bool, list[float], PoseAlgebraResult]

distance(pose_a: PoseMatrix, pose_b: PoseMatrix) -> tuple[bool, PoseDistance, PoseAlgebraResult]
distance(pose_a: list[float], pose_b: list[float]) -> tuple[bool, PoseDistance, PoseAlgebraResult]

worldToLocal(world_ref_pose: PoseMatrix, world_pose: PoseMatrix) -> tuple[bool, PoseMatrix, PoseAlgebraResult]
worldToLocal(world_ref_pose: list[float], world_pose: list[float]) -> tuple[bool, list[float], PoseAlgebraResult]

localToWorld(world_ref_pose: PoseMatrix, local_pose: PoseMatrix) -> tuple[bool, PoseMatrix, PoseAlgebraResult]
localToWorld(world_ref_pose: list[float], local_pose: list[float]) -> tuple[bool, list[float], PoseAlgebraResult]
```

Operation behavior notes:

- inverse:
    Computes inverse transform. Useful for frame reversal and relative transform derivation.
- multiply:
    Composes transforms (left * right). Use when chaining base/tool/world transforms.
- add / subtract:
    Element-wise arithmetic helper. This is not rigid-body composition.
- vectorToMatrix / matrixToVector:
    Converts between [x, y, z, roll, pitch, yaw] and 4x4 homogeneous matrix.
- distance:
    Measures translational and rotational gap between two poses.
- worldToLocal:
    Converts a world-frame pose into coordinates of a reference local frame.
- localToWorld:
    Converts a local-frame pose back into world coordinates.

Unified return contract for all core operations:

- tuple[0] (bool): success flag.
- tuple[1]: operation output (pose matrix, pose vector, or pose distance).
- tuple[2] (PoseAlgebraResult): detailed status.

### Static helper methods

```python
setSuccess(result: PoseAlgebraResult)
setError(result: PoseAlgebraResult, error: PoseAlgebraError, message: str)
clamp(value: float, low: float, high: float) -> float
safeAcos(cos_theta: float) -> float
validateVectorFinite(pose: list[float], name: str) -> tuple[bool, PoseAlgebraResult]
validateMatrixFinite(pose: PoseMatrix, name: str) -> tuple[bool, PoseAlgebraResult]
determinant3x3(pose: PoseMatrix) -> float
```

Helper usage notes:

- setSuccess / setError:
    Manually set operation result object when building wrappers or utility layers.
- clamp / safeAcos:
    Numeric helpers to keep values in valid domains.
- validateVectorFinite / validateMatrixFinite:
    Input pre-checks that return (ok, result) with failure reason.
- determinant3x3:
    Useful for quick rotation block sanity checks.

## Plugin classes

```python
ElitePoseAlgebra()
EigenPoseAlgebra()
```

Both derive from PoseAlgebraBase.

## Example

See:

- examples/example_pose_algebra.py

It demonstrates:

1. Loading pose algebra plugin with ClassLoader;
2. Creating solver with ClassLoader.createPoseAlgebraInstance;
3. Running inverse/multiply/add/subtract/convert/distance/world-local conversions.
