# TVFIX — Windows / Linux x86

Copy the entire archive into the local GitHub Desktop repository, including `.github`, `regamedll`, `dep`, and `msvc`. Commit and publish. Actions → Build TVFIX Windows and Linux x86 → Run workflow → All / Windows / Linux. Pushes to main/master build both automatically.

Artifacts: TVFIX-Win32/mp.dll and TVFIX-Linux32/cs.so. Both artifacts also include game.cfg and LICENSE. Merge the TVFIX settings into your existing cstrike/game.cfg. Linux builds inside Ubuntu 20.04 with GCC multilib and static libstdc++. Back up the original game DLL, stop the server, replace the corresponding file in cstrike/dlls, disable old teleport fixes, and restart. sv_teleport_velocity_mode 1; sv_teleport_velocity_debug 0. Builds and gameplay have not been tested here.
