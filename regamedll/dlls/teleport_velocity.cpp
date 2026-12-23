// TVFIX - Teleport Velocity Fix for ReGameDLL_CS.
// Distributed under the same license as ReGameDLL_CS (see LICENSE).
#include "precompiled.h"
#include "teleport_velocity.h"
#include <cmath>

namespace
{
	cvar_t g_velocityMode = { "sv_teleport_velocity_mode", "1", 0, 0.0f, nullptr };
	cvar_t g_velocitySync = { "sv_teleport_velocity_sync", "1", 0, 0.0f, nullptr };
	cvar_t g_velocityTimeout = { "sv_teleport_velocity_timeout", "500", 0, 0.0f, nullptr };
	cvar_t g_velocityDebug = { "sv_teleport_velocity_debug", "0", 0, 0.0f, nullptr };

	struct TeleportAngleState
	{
		bool active;
		float oldYaw;
		float newYaw;
		float deadline;
	};

	TeleportAngleState g_angleStates[MAX_CLIENTS] = {};
	const float DEG_TO_RAD = 0.017453292519943295f;

	bool IsValidPlayerIndex(int index)
	{
		return index >= 0 && index < MAX_CLIENTS;
	}
}

void CTeleportVelocity::RegisterCvars()
{
	CVAR_REGISTER(&g_velocityMode);
	CVAR_REGISTER(&g_velocitySync);
	CVAR_REGISTER(&g_velocityTimeout);
	CVAR_REGISTER(&g_velocityDebug);
	ALERT(at_console, "[TVFIX] ReGameDLL TVFIX 1.0.1 loaded\n");
}

CTeleportVelocity::Mode CTeleportVelocity::GetMode(const char *targetName, bool isPlayer)
{
	if (!isPlayer || !targetName || Q_stricmp(targetName, "teleport_save_velocity"))
		return Disabled;

	// Keep the original numeric mode semantics (integer part of the cvar).
	const float value = g_velocityMode.value;
	if (value >= 1.0f && value < 2.0f)
		return Rotate;
	if (value >= 2.0f && value < 3.0f)
		return Redirect;

	return Disabled;
}

float CTeleportVelocity::NormalizeYaw(float yaw)
{
	if (!std::isfinite(yaw))
		return 0.0f;

	yaw = static_cast<float>(Q_fmod(yaw, 360.0f));
	if (yaw > 180.0f)
		yaw -= 360.0f;
	else if (yaw < -180.0f)
		yaw += 360.0f;

	return yaw;
}

void CTeleportVelocity::ResetState(int playerIndex)
{
	if (IsValidPlayerIndex(playerIndex))
		g_angleStates[playerIndex] = {};
}

void CTeleportVelocity::ResetAllStates()
{
	for (int index = 0; index < MAX_CLIENTS; ++index)
		ResetState(index);
}

void CTeleportVelocity::BeginAngleSync(int playerIndex, float oldYaw, float newYaw)
{
	if (!IsValidPlayerIndex(playerIndex))
		return;

	ResetState(playerIndex);
	if (g_velocitySync.value <= 0.0f || g_velocityMode.value <= 0.0f)
		return;
	if (!std::isfinite(oldYaw) || !std::isfinite(newYaw))
		return;
	if (Q_fabs(NormalizeYaw(newYaw - oldYaw)) < 5.0f)
		return;

	const float timeout = Q_max(0.0f, Q_min(2000.0f, g_velocityTimeout.value));
	if (!(timeout > 0.0f))
		return;

	g_angleStates[playerIndex] = { true, oldYaw, newYaw, gpGlobals->time + timeout * 0.001f };
}

bool CTeleportVelocity::UpdateAngleSync(int playerIndex, float &yaw, bool dead)
{
	if (!IsValidPlayerIndex(playerIndex))
		return false;

	TeleportAngleState &state = g_angleStates[playerIndex];
	if (!state.active)
		return false;

	if (dead || gpGlobals->time > state.deadline || g_velocitySync.value <= 0.0f || g_velocityMode.value <= 0.0f || !std::isfinite(yaw))
	{
		ResetState(playerIndex);
		return false;
	}

	const float fromOld = NormalizeYaw(yaw - state.oldYaw);
	const float fromNew = NormalizeYaw(yaw - state.newYaw);

	// D3 heuristic: once the received yaw is closer to the exit yaw, stop translating it.
	if (Q_fabs(fromNew) <= Q_fabs(fromOld))
	{
		ResetState(playerIndex);
		return false;
	}

	yaw = NormalizeYaw(state.newYaw + fromOld);
	return true;
}

void CTeleportVelocity::RotateVelocity(Vector &velocity, float yawDelta)
{
	const float radians = yawDelta * DEG_TO_RAD;
	const float c = static_cast<float>(Q_cos(radians));
	const float s = static_cast<float>(Q_sin(radians));
	const float x = velocity.x;
	const float y = velocity.y;
	velocity.x = x * c - y * s;
	velocity.y = x * s + y * c;
}

void CTeleportVelocity::RedirectVelocity(Vector &velocity, float yaw)
{
	const float radians = yaw * DEG_TO_RAD;
	const float speed = velocity.Length2D();
	velocity.x = speed * static_cast<float>(Q_cos(radians));
	velocity.y = speed * static_cast<float>(Q_sin(radians));
}

void CTeleportVelocity::PreserveVelocity(int playerIndex, entvars_t *player, const Vector &oldVelocity, float oldYaw, float newYaw, Mode mode)
{
	// Explicit component copy avoids the upstream Vector copy constructor
	// type-punning through int pointers under optimizing compilers.
	Vector velocity(oldVelocity.x, oldVelocity.y, oldVelocity.z);
	if (mode == Rotate)
		RotateVelocity(velocity, newYaw - oldYaw);
	else if (mode == Redirect)
		RedirectVelocity(velocity, newYaw);
	else
		return;

	BeginAngleSync(playerIndex, oldYaw, newYaw);
	player->velocity = velocity;
	player->basevelocity = g_vecZero;

	if (g_velocityDebug.value > 0.0f)
	{
		ALERT(at_console, "[TVFIX] Native TP player=%d mode=%d speed=%.2f -> %.2f yaw=%.2f -> %.2f z=%.2f\n",
			playerIndex + 1, static_cast<int>(mode), oldVelocity.Length2D(), velocity.Length2D(), oldYaw, newYaw, velocity.z);
	}
}
