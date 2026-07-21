# 更新日志

本文档记录 Elite Robots CS SDK (Python) 的重要变更。

## [1.0.0] - 2026-07-21

本版本基于 `Elite_Robots_CS_SDK` `1.4.7` 版本。

### 新增
- 首个稳定公开版本，提供 Elite Robots CS C++ SDK 的 Python 绑定。
- 新增 `elite-cs-sdk` Python 包，基于 pybind11 封装并随包提供原生 SDK 相关产物。
- 新增机器人控制接口，包括 `EliteDriver`、`DashboardClientInterface`、`PrimaryClientInterface`、`RtsiClientInterface` 和 `RtsiIOInterface`。
- 新增运动学、位姿代数、轨迹控制、拖动示教、速度控制、串口通信、控制器日志、远程升级、实时工具、版本信息以及结构化机器人异常等能力。
- 新增英文和中文 API 手册及编译安装向导。
- 新增机器人连接、Dashboard 命令、RTSI 通信、Primary 端口访问、轨迹执行、Servo 规划、速度控制、拖动示教、运动学、位姿代数和串口通信示例。

### 变更
- 将适用的 Dashboard 接口迁移至 `30001` 端口，与 Elite Robots CS C++ SDK 保持一致。
- 移除 Python SDK 包的 macOS 构建支持。

### 修复
- 修复 KDL 插件链接问题和 Windows 绑定符号问题。
- 修复 `writeTrajectoryPoint` 的 pybind11 重载解析问题。
- 优化编译安装、轨迹接口、运动学和位姿代数等相关构建与 API 文档。
