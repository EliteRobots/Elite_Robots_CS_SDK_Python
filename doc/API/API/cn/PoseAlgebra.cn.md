# Pose Algebra

## 简介

Pose Algebra 模块提供位姿矩阵/位姿向量相关运算能力，支持运行时动态加载插件。

主要接口包括：

- PoseMatrix
- PoseDistance
- PoseAlgebraError
- PoseAlgebraResult
- PoseAlgebraBase
- ElitePoseAlgebra（开启 ELITE_COMPILE_POSE_ALG_PLUGIN=ON 时可用）
- EigenPoseAlgebra（开启 ELITE_COMPILE_POSE_ALG_PLUGIN=ON 时可用）
- ClassLoader.createPoseAlgebraInstance

## 导入

当前版本中，Pose Algebra 相关类型在扩展模块中导出：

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

## PoseAlgebraError 枚举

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

常见枚举值含义：

- SUCCESS：操作成功。
- INVALID_INPUT：输入非法，例如数据非有限值、位姿格式不正确。
- SINGULAR_MATRIX：矩阵奇异，无法求逆。
- INVALID_ROTATION_MATRIX：旋转子矩阵不满足正交归一。
- NUMERICAL_ERROR：数值不稳定或精度问题。
- UNSUPPORTED_OPERATION：当前插件不支持该操作。
- INTERNAL_ERROR：内部异常错误。

## PoseAlgebraResult 类

```python
class PoseAlgebraResult:
    error: PoseAlgebraError
    message: str
```

- error：用于程序判断的状态码。
- message：用于日志/排查的人类可读错误信息。

## PoseMatrix 类

```python
class PoseMatrix:
    data: list[list[float]]  # 4x4
```

表示齐次变换矩阵：

- 左上 3x3：旋转。
- 最后一列前 3 项：平移。
- 最后一行应为 [0, 0, 0, 1]。

## PoseDistance 类

```python
class PoseDistance:
    linear_distance: float
    angular_distance: float
```

- linear_distance：平移距离（单位 m）。
- angular_distance：姿态角距离（单位 rad）。

## ClassLoader 类

### 构造函数

```python
ClassLoader(lib_path: str)
```

- lib_path：插件动态库绝对路径。

### 加载插件

```python
loadLib() -> bool
```

按 lib_path 加载动态库。必须先加载成功，后续才能创建实例。

### 查询是否已加载

```python
hasLoadedLib() -> bool
```

返回插件动态库是否已成功加载。

### 创建 Pose Algebra 实例

```python
createPoseAlgebraInstance(derived_class_name: str) -> PoseAlgebraBase | None
```

- derived_class_name：注册的派生类名，例如 ELITE::EigenPoseAlgebra。
- 返回值：成功返回 PoseAlgebraBase 实例，失败返回 None。

## PoseAlgebraBase 类

### 常量

```python
PoseAlgebraBase.ZERO_TOLERANCE: float
```

建议用于矩阵有效性判断的数值容差。

### 核心运算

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

核心接口行为说明：

- inverse：
    计算位姿逆变换，常用于坐标系反向转换。
- multiply：
    进行位姿复合（left * right），用于串联坐标变换。
- add / subtract：
    元素级加减辅助，不等同于刚体位姿复合。
- vectorToMatrix / matrixToVector：
    在 [x, y, z, roll, pitch, yaw] 与 4x4 齐次矩阵之间转换。
- distance：
    计算两个位姿之间的平移距离与角度距离。
- worldToLocal：
    将世界坐标系下的位姿转换到局部参考系。
- localToWorld：
    将局部参考系下的位姿转换回世界坐标系。

所有核心接口统一返回约定：

- tuple[0] (bool)：是否成功。
- tuple[1]：操作输出（位姿矩阵/位姿向量/距离结构体）。
- tuple[2] (PoseAlgebraResult)：详细状态与错误信息。

### 静态辅助方法

```python
setSuccess(result: PoseAlgebraResult)
setError(result: PoseAlgebraResult, error: PoseAlgebraError, message: str)
clamp(value: float, low: float, high: float) -> float
safeAcos(cos_theta: float) -> float
validateVectorFinite(pose: list[float], name: str) -> tuple[bool, PoseAlgebraResult]
validateMatrixFinite(pose: PoseMatrix, name: str) -> tuple[bool, PoseAlgebraResult]
determinant3x3(pose: PoseMatrix) -> float
```

辅助接口说明：

- setSuccess / setError：
    用于手动设置 PoseAlgebraResult。
- clamp / safeAcos：
    数值稳定性辅助函数，避免越界。
- validateVectorFinite / validateMatrixFinite：
    输入前置检查，返回 (ok, result) 并附错误原因。
- determinant3x3：
    用于快速检查旋转矩阵行列式。

## 插件类

```python
ElitePoseAlgebra()
EigenPoseAlgebra()
```

两者都继承自 PoseAlgebraBase。

## 示例

完整示例请参考：

- examples/example_pose_algebra.py

示例流程：

1. 通过 ClassLoader 加载 Pose Algebra 插件；
2. 通过 ClassLoader.createPoseAlgebraInstance 创建实例；
3. 执行 inverse/multiply/add/subtract/转换/distance/world-local 转换。
