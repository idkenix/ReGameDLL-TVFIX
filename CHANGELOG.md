# Changelog

## 1.0.1

- Extracted teleport velocity preservation and post-teleport yaw correction into `CTeleportVelocity` (`regamedll/dlls/teleport_velocity.cpp` and `.h`).
- Renamed cvars to `sv_teleport_velocity_mode`, `sv_teleport_velocity_sync`, `sv_teleport_velocity_timeout` and `sv_teleport_velocity_debug`. Update existing configs; old names are not aliases.
- Reset correction state on death, spawn, connect/disconnect and map activation. Use `MAX_CLIENTS` and bounded yaw normalization.
- Copy velocity components explicitly to avoid the upstream Vector copy constructor's strict-aliasing issue observed in an optimized GCC test.
- Retained the angle proximity heuristic and both velocity modes. A zero timeout now disables correction immediately.
- Updated Windows/Linux build projects, configuration, bilingual README and shared JACK diagram.

Validation: syntax checks of all six modified C++ translation units passed with GCC 14 using the actual ReGameDLL headers in a native 64-bit check; 19 isolated runtime checks of the class passed with stub engine registration and time. The x86 build could not proceed locally because the environment lacks multilib headers. Windows/Linux x86 compilation and in-game verification remain necessary. Chained teleports, extreme latency and abrupt mouse movement remain unverified limitations of the yaw heuristic.
