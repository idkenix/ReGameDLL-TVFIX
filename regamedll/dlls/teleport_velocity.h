// TVFIX - Teleport Velocity Fix for ReGameDLL_CS.
// Distributed under the same license as ReGameDLL_CS (see LICENSE).
#pragma once

class CTeleportVelocity
{
public:
	enum Mode
	{
		Disabled = 0,
		Rotate,
		Redirect
	};

	static void RegisterCvars();
	static Mode GetMode(const char *targetName, bool isPlayer);
	static void PreserveVelocity(int playerIndex, entvars_t *player, const Vector &oldVelocity, float oldYaw, float newYaw, Mode mode);

	// Player indices are zero-based, like playermove_t::player_index.
	static void ResetState(int playerIndex);
	static void ResetAllStates();
	static void BeginAngleSync(int playerIndex, float oldYaw, float newYaw);
	static bool UpdateAngleSync(int playerIndex, float &yaw, bool dead);

private:
	static float NormalizeYaw(float yaw);
	static void RotateVelocity(Vector &velocity, float yawDelta);
	static void RedirectVelocity(Vector &velocity, float yaw);
};
