// Only SDK headers here: its user command and move data clash with the s2sdk entity headers.
#include <cstrike15/cs_movedata.h>
#include <cstrike15/usercmd.h>

#include <core/usercmd.hpp>

#if PLATFORM_LINUX
// The layouts the plugins read by hand, checked against libserver.so (ProcessUsercmds steps by 144)
static_assert(sizeof(CUserCmd) == 144);
static_assert(offsetof(CMoveData, m_vecVelocity) == 0x38);
static_assert(offsetof(CMoveData, m_outWishVel) == 228);
#endif

plg::vector<CUserCmd*> usercmd::FromArray(void* cmds, int count) {
	plg::vector<CUserCmd*> result;
	if (!cmds || count <= 0)
		return result;

	result.reserve(static_cast<size_t>(count));
	auto* cmd = static_cast<CUserCmd*>(cmds);
	for (int i = 0; i < count; ++i) {
		result.emplace_back(cmd + i);
	}
	return result;
}

PLUGIFY_WARN_PUSH()

PLUGIFY_LINKAGE()

/**
 * @brief Retrieves the buttons held down in a user command.
 *
 * @param cmd A pointer to the user command.
 * @return The held buttons as InputBitMask bits, or 0 if the command is invalid.
 */
extern "C" PLUGIN_API uint64_t GetUserCmdButtons(CUserCmd* cmd) {
	if (!cmd) return 0;
	return cmd->m_ButtonStates.m_pButtonStates[0];
}

/**
 * @brief Retrieves the buttons that changed state in a user command.
 *
 * @param cmd A pointer to the user command.
 * @return The buttons pressed or released by this command as InputBitMask bits, or 0 if the command is invalid.
 */
extern "C" PLUGIN_API uint64_t GetUserCmdChangedButtons(CUserCmd* cmd) {
	if (!cmd) return 0;
	return cmd->m_ButtonStates.m_pButtonStates[1];
}

/**
 * @brief Retrieves the view angles of a user command.
 *
 * @param cmd A pointer to the user command.
 * @return The view angles (pitch, yaw, roll), or a zero vector if the command has none.
 */
extern "C" PLUGIN_API plg::vec3 GetUserCmdViewAngles(CUserCmd* cmd) {
	if (!cmd) return {};
	const CBaseUserCmdPB& base = cmd->GetBase();
	if (!base.has_viewangles()) return {};
	const CMsgQAngle& angles = base.viewangles();
	return { angles.x(), angles.y(), angles.z() };
}

/**
 * @brief Retrieves the movement input of a user command.
 *
 * @param cmd A pointer to the user command.
 * @return The forward, left and up movement, each from -1 to 1, or a zero vector if the command is invalid.
 */
extern "C" PLUGIN_API plg::vec3 GetUserCmdMovement(CUserCmd* cmd) {
	if (!cmd) return {};
	const CBaseUserCmdPB& base = cmd->GetBase();
	return { base.forwardmove(), base.leftmove(), base.upmove() };
}

/**
 * @brief Retrieves the mouse movement of a user command.
 *
 * @param cmd A pointer to the user command.
 * @return The mouse delta (x, y), or a zero vector if the command is invalid.
 */
extern "C" PLUGIN_API plg::vec2 GetUserCmdMouseDelta(CUserCmd* cmd) {
	if (!cmd) return {};
	const CBaseUserCmdPB& base = cmd->GetBase();
	return { static_cast<float>(base.mousedx()), static_cast<float>(base.mousedy()) };
}

/**
 * @brief Retrieves the client tick a user command was created on.
 *
 * @param cmd A pointer to the user command.
 * @return The client tick, or 0 if the command is invalid.
 */
extern "C" PLUGIN_API int GetUserCmdClientTick(CUserCmd* cmd) {
	if (!cmd) return 0;
	return cmd->GetBase().client_tick();
}

/**
 * @brief Retrieves the velocity in a move data.
 *
 * @param moveData A pointer to the move data.
 * @return The velocity, or a zero vector if the move data is invalid.
 */
extern "C" PLUGIN_API plg::vec3 GetMoveDataVelocity(CMoveData* moveData) {
	if (!moveData) return {};
	return std::bit_cast<plg::vec3>(moveData->m_vecVelocity);
}

/**
 * @brief Sets the velocity in a move data.
 *
 * @param moveData A pointer to the move data.
 * @param velocity The new velocity.
 */
extern "C" PLUGIN_API void SetMoveDataVelocity(CMoveData* moveData, const plg::vec3& velocity) {
	if (!moveData) return;
	moveData->m_vecVelocity = std::bit_cast<Vector>(velocity);
}

/**
 * @brief Retrieves the wish velocity the movement produced in a move data.
 *
 * @param moveData A pointer to the move data.
 * @return The wish velocity, or a zero vector if the move data is invalid.
 */
extern "C" PLUGIN_API plg::vec3 GetMoveDataWishVelocity(CMoveData* moveData) {
	if (!moveData) return {};
	return std::bit_cast<plg::vec3>(moveData->m_outWishVel);
}

/**
 * @brief Sets the wish velocity in a move data.
 *
 * @param moveData A pointer to the move data.
 * @param velocity The new wish velocity.
 */
extern "C" PLUGIN_API void SetMoveDataWishVelocity(CMoveData* moveData, const plg::vec3& velocity) {
	if (!moveData) return;
	moveData->m_outWishVel = std::bit_cast<Vector>(velocity);
}

/**
 * @brief Retrieves the view angles in a move data.
 *
 * @param moveData A pointer to the move data.
 * @return The view angles (pitch, yaw, roll), or a zero vector if the move data is invalid.
 */
extern "C" PLUGIN_API plg::vec3 GetMoveDataViewAngles(CMoveData* moveData) {
	if (!moveData) return {};
	return std::bit_cast<plg::vec3>(moveData->m_vecViewAngles);
}

PLUGIFY_WARN_POP()
