# Change Log

All notable changes to Elite Robots CS SDK (Python) will be documented in this file.

## [1.0.0] - 2026-07-21

This release is based on `Elite_Robots_CS_SDK` version `1.4.7`.

### Added
- First stable public release of the Python bindings for Elite Robots CS C++ SDK.
- Added Python package `elite-cs-sdk` with pybind11-based bindings and packaged native SDK artifacts.
- Added robot control interfaces, including `EliteDriver`, `DashboardClientInterface`, `PrimaryClientInterface`, `RtsiClientInterface`, and `RtsiIOInterface`.
- Added support for kinematics, pose algebra, trajectory control, freedrive, speed control, serial communication, controller logs, remote upgrade, runtime utilities, version information, and structured robot exceptions.
- Added English and Chinese API references and build guides.
- Added examples for robot connection, dashboard commands, RTSI communication, primary port access, trajectory execution, servo planning, speed control, freedrive, kinematics, pose algebra, and serial communication.

### Changed
- Migrated applicable dashboard interfaces to port `30001` to stay aligned with the Elite Robots CS C++ SDK.
- Removed macOS build support from the Python SDK package.

### Fixed
- Fixed KDL plugin linkage and Windows binding symbol issues.
- Fixed pybind11 overload resolution for `writeTrajectoryPoint`.
- Improved build and API documentation for installation, trajectory APIs, kinematics, and pose algebra.
