#include <bit>

#include <core/sdk/cvars.hpp>
#include <core/sdk/vtable_slots.hpp>
#include <core/sdk/entity/cgamerules.h>
#include <core/sdk/entity/cteam.h>
#include <eiface.h>
#include <engine/igameeventsystem.h>
#include <entity2/entityclass.h>
#include <entity2/entitysystem.h>
#include <igameevents.h>
#include <iserver.h>
#include <netmessages.h>
#include <usermessages.pb.h>
#include <networksystem/inetworksystem.h>
#include <steam_gameserver.h>
#include <vscript/ccscript.h>
#include <vscript_server.h>

#include "plugin.hpp"

#include "con_command_manager.hpp"
#include "con_var_manager.hpp"
#include "core_config.hpp"
#include "event_listener.hpp"
#include "event_manager.hpp"
#include "hook_manager.hpp"
#include "inventory.hpp"
#include "listeners.hpp"
#include "menu/menu_manager.hpp"
#include "multi_addon_manager.hpp"
#include "output_manager.hpp"
#include "panorama_vote.hpp"
#include "player_manager.hpp"
#include "server_manager.hpp"
#include "timer_system.hpp"
#include "transmit_manager.hpp"
#include "user_message.hpp"
#include "user_message_manager.hpp"
#include "usercmd.hpp"

Source2SDK g_sdk;
PLUGIFY_PLUGIN(PLUGIN_API, &g_sdk)

extern Result<void> ServerStartup();

namespace {
// inline char CS_SCRIPT_PATH[] = "maps/editor/zoo/scripts/hello.vjs";

GAME_EVENT_F(round_start) {
	g_PanoramaVoteHandler.Init();
	g_TransmitManager.RoundStart();
}

// Console log: OnLogFormat decides by the format string before it is formatted, OnLogMessage by the
// formatted line. The format verdict is remembered per format string (almost always a literal with a
// fixed address), so a message that floods the console costs one table lookup after the first time.
namespace log_listeners {
	constexpr size_t kFormatSlots = 1024; // a power of two: a mask instead of a division
	constexpr uintptr_t kDropBit = 1;	  // format pointers are aligned, the low bit carries the verdict

	std::atomic<uintptr_t> s_formatCache[kFormatSlots];
	// The cache belongs to one set of OnLogFormat listeners and one reset generation
	std::atomic<const void*> s_cacheListeners{nullptr};
	std::atomic<uint32_t> s_cacheGeneration{0};

	// Plugins log from their callbacks too: the inner messages go out without the listeners
	thread_local bool s_dispatching = false;

	size_t SlotOf(const char* format) {
		auto value = reinterpret_cast<uintptr_t>(format);
		value ^= value >> 17;
		value *= 0x9E3779B97F4A7C15ull;
		value ^= value >> 31;
		return static_cast<size_t>(value) & (kFormatSlots - 1);
	}

	template<typename Handlers, typename... Args>
	ResultType Dispatch(const Handlers& handlers, const Args&... args) {
		ResultType result = ResultType::Continue;
		s_dispatching = true;
		for (const auto& handler : handlers) {
			result = std::max(result, handler(args...));
			if (result == ResultType::Stop)
				break;
		}
		s_dispatching = false;
		return result;
	}

	bool FormatDrops(const void* listeners, const std::vector<LogFormatCallback>& handlers, const char* format) {
		uint32_t generation = g_logFormatCacheGeneration.load(std::memory_order_relaxed);
		if (s_cacheListeners.load(std::memory_order_acquire) != listeners || s_cacheGeneration.load(std::memory_order_relaxed) != generation) {
			for (auto& slot : s_formatCache) {
				slot.store(0, std::memory_order_relaxed);
			}
			s_cacheGeneration.store(generation, std::memory_order_relaxed);
			s_cacheListeners.store(listeners, std::memory_order_release);
		}

		auto key = reinterpret_cast<uintptr_t>(format);
		auto& slot = s_formatCache[SlotOf(format)];
		uintptr_t cached = slot.load(std::memory_order_relaxed);
		if ((cached & ~kDropBit) == key) {
			return (cached & kDropBit) != 0;
		}

		bool drop = Dispatch(handlers, plg::string(format)) >= ResultType::Handled;
		slot.store(key | (drop ? kDropBit : 0), std::memory_order_relaxed);
		return drop;
	}
} // namespace log_listeners

polyhook::ResultType Hook_LogDirect(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// CLoggingSystem* loggingSystem, LoggingChannelID_t channel, LoggingSeverity_t severity, const void* context, const char* message, va_list* args
	auto format = polyhook::GetArgument<const char*>(params, 4);
	if (!format || log_listeners::s_dispatching) {
		return polyhook::ResultType::Ignored;
	}

	auto block = [&] {
		polyhook::SetReturn<int>(ret, LR_CONTINUE);
		return polyhook::ResultType::Supercede;
	};

	if (auto formats = g_LogFormatListenerManager.Get(); formats && !formats->handlers.empty()) {
		if (log_listeners::FormatDrops(formats.get(), formats->handlers, format)) {
			return block();
		}
	}

	auto messages = g_LogMessageListenerManager.Get();
	bool hasMessages = messages && !messages->handlers.empty();
	if (!hasMessages && g_pCoreConfig->FilterConsoleCleaner.empty()) {
		return polyhook::ResultType::Ignored;
	}

	const char* text = format;
	char buffer[MAX_LOGGING_MESSAGE_LENGTH];
	if (auto args = polyhook::GetArgument<va_list*>(params, 5)) {
		// The original function still has to read the arguments
		va_list copy;
		va_copy(copy, *args);
		V_vsnprintf(buffer, sizeof(buffer), format, copy);
		va_end(copy);
		text = buffer;
	}

	if (g_pCoreConfig->IsRegexMatch(text)) {
		return block();
	}

	if (hasMessages) {
		auto channel = polyhook::GetArgument<int>(params, 1);
		auto severity = static_cast<LoggingSeverity_t>(polyhook::GetArgument<int>(params, 2));
		if (log_listeners::Dispatch(messages->handlers, channel, severity, plg::string(text)) >= ResultType::Handled) {
			return block();
		}
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_StartupServer(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	//auto config = polyhook::GetArgument<const GameSessionConfiguration_t *>(params, 1);
	//auto worldSession = polyhook::GetArgument<ISource2WorldSession*>(params, 2);
	auto mapName = polyhook::GetArgument<const char*>(params, 3);

	plg::print(LS_DETAILED, "[StartupServer] = {}\n", mapName);

	auto result = ServerStartup();
	if (!result) {
		plg::print(LS_ERROR, "{}\n", result.error());
		return polyhook::ResultType::Ignored;
	}

	if (gpGlobals == nullptr) {
		plg::print(LS_ERROR, "Failed to lookup gpGlobals\n");
		return polyhook::ResultType::Ignored;
	}

	g_ServerStartupListenerManager();

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_DisconnectGameNow(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto reason = (ENetworkDisconnectionReason) polyhook::GetArgument<int>(params, 1);

	if (reason == NETWORK_DISCONNECT_LOOPDEACTIVATE  || reason == NETWORK_DISCONNECT_EXITING) {
		static ENetworkDisconnectionReason lastReason = NETWORK_DISCONNECT_INVALID;

		if (reason < lastReason)
			return polyhook::ResultType::Ignored;

		lastReason = reason;

		g_TimerSystem.OnMapEnd();

		g_Precached.clear();

		g_MapEndListenerManager();
	}

	if (reason == NETWORK_DISCONNECT_REQUEST_HOSTSTATE_IDLE) {
		static std::once_flag flag;
		std::call_once(flag, g_ServerStartedListenerManager);
	}

	return polyhook::ResultType::Ignored;
}

void LoadMOTDFile() {
	if (!g_pNetworkStringTableServer) {
		return;
	}

	INetworkStringTable* table = g_pNetworkStringTableServer->FindTable("InfoPanel");
	if (table == nullptr) {
		plg::print(LS_WARNING, "Failed to find table InfoPanel\n");
		return;
	}
	
	using namespace std::literals;
	ConVarRef motdCvar = g_pCVar->FindConVar("motdfile");
	fs::path motdFile = motdCvar.IsValidRef() ? cvars::GetConVarValue<CUtlString>(motdCvar) : "motd.txt"sv;
	fs::path motdPath = utils::GameDirectory() / S2SDK_GAME_NAME / motdFile;

	if (!fs::exists(motdPath)) {
		std::ofstream file(motdPath, std::ios::out | std::ios::trunc);
		file << "https://plugify.net/";
	}

	if (!fs::exists(motdPath)) {
		plg::print(LS_WARNING, "File not found at {}\n", plg::as_string(motdPath));
		return;
	}

	std::ifstream file(motdPath, std::ios::binary);
	if (!file.is_open()) {
		plg::print(LS_WARNING, "Failed to open {}\n", plg::as_string(motdPath));
		return;
	}

	std::string msg(
		(std::istreambuf_iterator(file)),
		std::istreambuf_iterator<char>()
	);

	SetStringUserDataRequest_t data {
		.m_pRawData = msg.data(),
		.m_cbDataSize = static_cast<uint32_t>(msg.length() + 1)
	};

	if (table->AddString(true, "motd", &data) != INVALID_STRING_INDEX) {
		plg::print(LS_WARNING, "Successfully added MOTD string\n");
	}
}

polyhook::ResultType Hook_ActivateServer(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	plg::print(LS_DETAILED, "[ActivateServer]\n");

#if defined (CS2)
	if (g_pCoreConfig->FixFlashAlertMessage) {
		g_TimerSystem.CreateTimer(0.5f, [](uint32_t, const plg::vector<plg::any>& data) {
			auto gameRules = *reinterpret_cast<CBaseGameRules**>(plg::get<void*>(data[0]));

			if (gameRules == nullptr || gameRules->m_bWarmupPeriod || gameRules->m_iRoundWinStatus > 0) {
				return;
			}

			gameRules->m_bGameRestart = gameRules->m_flRestartRoundTime == 0.0f;

		}, TimerFlag::Repeat | TimerFlag::NoMapChange, {&g_pGameRules});
	}
#endif

	if (g_pCoreConfig->FixLoadMotd) {
		LoadMOTDFile();
	}

	g_ServerActivateListenerManager();
	g_MapStartListenerManager();

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_SpawnServer(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	plg::print(LS_DETAILED, "[SpawnServer]\n");

	g_ServerSpawnListenerManager();

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_FireEvent(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto event = polyhook::GetArgument<IGameEvent*>(params, 1);
	auto dontBroadcast = polyhook::GetArgument<bool>(params, 2);

	/*if (event) {
		plg::print(LS_DETAILED, "[FireEvent] = {}\n", event->GetName());
	}*/

	auto result = type == polyhook::CallbackType::Post ? g_EventManager.OnFireEvent_Post(event, dontBroadcast) : g_EventManager.OnFireEvent(event, dontBroadcast);
	if (result >= ResultType::Handled) {
		return polyhook::ResultType::Supercede;
	}

	if (result == ResultType::Changed) {
		polyhook::SetArgument<bool>(params, 2, !dontBroadcast);
		return polyhook::ResultType::Handled;
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_PostEvent(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	//auto slot = polyhook::GetArgument<int>(params, 1);
	//auto localOnly = polyhook::GetArgument<bool>(params, 2);
	//auto clientCount = polyhook::GetArgument<int>(params, 3);
	auto clients = polyhook::GetArgument<uint64_t*>(params, 4);
	auto message = polyhook::GetArgument<INetworkMessageInternal*>(params, 5);
	auto data = polyhook::GetArgument<CNetMessage*>(params, 6);

	if (clients == nullptr) {
		return polyhook::ResultType::Ignored;
	}

#if defined (CS2)
	if (type == polyhook::CallbackType::Pre) {
		g_MultiAddonManager.OnPostEvent(message, data, clients);
	}
#endif

	auto result = g_UserMessageManager.ExecuteMessageCallbacks(message, data, clients, static_cast<HookMode>(type));
	if (result >= ResultType::Handled) {
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_GameFrame(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// bool simulating, bool bFirstTick, bool bLastTick
	auto simulating = polyhook::GetArgument<bool>(params, 1);
	auto bFirstTick = polyhook::GetArgument<bool>(params, 2);
	auto bLastTick = polyhook::GetArgument<bool>(params, 3);

#if defined (CS2)
	g_MultiAddonManager.OnGameFrame();
#endif
	g_ServerManager.OnGameFrame();
	g_PlayerManager.OnGameFrame();
	g_TimerSystem.OnGameFrame(simulating);
	g_MenuManager.OnGameFrame();

	g_GameFrameListenerManager(simulating, bFirstTick, bLastTick);
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_ClientActive(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// CPlayerSlot slot, bool bLoadGame, const char* name, uint64 steamID64
	auto slot = polyhook::GetArgument<int>(params, 1);
	auto bLoadGame = polyhook::GetArgument<bool>(params, 2);
	auto name = polyhook::GetArgument<const char*>(params, 3);
	auto steamID64 = (uint64) polyhook::GetArgument<uint64_t>(params, 4);

	plg::print(LS_DETAILED, "[OnClientActive] = {}, {}, {}\n", slot, name, steamID64);

	g_PlayerManager.OnClientActive(slot, bLoadGame);
	g_MultiAddonManager.OnClientActive(slot, steamID64);
	return polyhook::ResultType::Ignored;
}

void OnClientDisconnect(CPlayerSlot slot, ENetworkDisconnectionReason reason) {
#if defined (CS2)
	auto inv = inventory::Get(slot);
#endif
	g_PlayerManager.OnClientDisconnect(slot, reason);
	g_PanoramaVoteHandler.RemovePlayerFromVote(slot);
	g_MenuManager.OnClientDisconnect(slot);
#if defined (CS2)
	inventory::DropOwnCache(inv);
#endif
}

polyhook::ResultType Hook_PerformDisconnection(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// CServerSideClientBase* client, ENetworkDisconnectionReason reason
	auto client = polyhook::GetArgument<CServerSideClientBase*>(params, 0);
	if (!client) {
		return polyhook::ResultType::Ignored;
	}

	auto reason = (ENetworkDisconnectionReason) polyhook::GetArgument<int>(params, 1);
	CPlayerSlot slot = client->GetPlayerSlot();
	const char* name = client->GetClientName();
	uint64 steamID64 = client->GetClientSteamID().ConvertToUint64();
	const char* networkID = client->m_NetworkIDString.Get();

	plg::print(LS_DETAILED, "[PerformDisconnection] = {}, {}, {}, {}, {}\n", slot.Get(), static_cast<int>(reason), name, steamID64, networkID);

#if defined (CS2)
	if (!client->IsFakeClient()) {
		g_MultiAddonManager.OnClientDisconnect(slot, name, steamID64, networkID, reason);
	}
#endif
	Player* player = g_PlayerManager.FindSession(client);
	if (player == nullptr) {
		return polyhook::ResultType::Ignored;
	}

	// ClientDisconnect already handled a player who leaves while loading the next map
	if (player->IsOnMap()) {
		OnClientDisconnect(slot, reason);
	}

	g_PlayerManager.OnClientSessionEnd(slot, reason);
	g_PlayerManager.OnClientDisconnected(slot);

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_ClientDisconnect(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// CPlayerSlot slot, ENetworkDisconnectionReason reason, const char* name, uint64 xuid, const char* networkID
	CPlayerSlot slot = polyhook::GetArgument<int>(params, 1);
	auto reason = (ENetworkDisconnectionReason) polyhook::GetArgument<int>(params, 2);
	auto xuid = polyhook::GetArgument<uint64_t>(params, 4);

	// PerformDisconnection already handled and reset a player who really left.
	// On a map change the engine only calls this, and the player stays on the server.
	Player* player = g_PlayerManager.ToPlayer(slot);
	if (player == nullptr || !player->IsOnMap() || player->GetSteamId().ConvertToUint64() != xuid) {
		return polyhook::ResultType::Ignored;
	}

	plg::print(LS_DETAILED, "[ClientDisconnect] = {}, {}, {}\n", slot.Get(), static_cast<int>(reason), xuid);

	OnClientDisconnect(slot, reason);

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_Reactivate(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// CServerSideClientBase* client, CPlayerSlot slot
	auto client = polyhook::GetArgument<CServerSideClientBase*>(params, 0);

	plg::print(LS_DETAILED, "[Reactivate] = {}, {}\n", client->GetClientName(), client->GetPlayerSlot().Get());

	g_PlayerManager.OnClientReactivate(client);

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_ClientPutInServer(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// CPlayerSlot slot, char const *name, int type, uint64 steamID64
	auto slot = polyhook::GetArgument<int>(params, 1);
	auto name = polyhook::GetArgument<const char*>(params, 2);
	auto conType = polyhook::GetArgument<int>(params, 3);
	auto steamID64 = polyhook::GetArgument<uint64_t>(params, 4);

	plg::print(LS_DETAILED, "[ClientPutInServer] = {}, {}, {}, {}\n", slot, name, conType, steamID64);

	g_PlayerManager.OnClientPutInServer(slot, name, steamID64);
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_ClientSettingsChanged(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// CPlayerSlot slot
	auto slot = polyhook::GetArgument<int>(params, 1);

	plg::print(LS_DETAILED, "[ClientSettingsChanged] = {}\n", slot);

	g_ClientSettingsChangedListenerManager(slot);
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_ConnectClient(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto server = polyhook::GetArgument<CNetworkGameServerBase*>(params, 0);
	bool isGameServer = server == g_pNetworkGameServer || !server->IsHLTV(); // Let GOTV clients connect
	if (!isGameServer) {
		return polyhook::ResultType::Ignored;
	}

	// const char* name, ns_address* pAddr, HSteamNetConnection hPeer, const C2S_CONNECT_Message& msg, const char* pszDecryptedPassword, const byte* pAuthTicket, int nAuthTicketLength, bool bIsLowViolence
	auto name = polyhook::GetArgument<const char*>(params, 1);
	auto pAddr = polyhook::GetArgument<ns_address*>(params, 2);
	auto hPeer = polyhook::GetArgument<HSteamNetConnection>(params, 3);
	auto pAuthTicket = polyhook::GetArgument<const byte*>(params, 6);
	auto nAuthTicketLength = polyhook::GetArgument<int>(params, 7);

	uint64 steamID64 = 0;
	if (nAuthTicketLength >= static_cast<int>(sizeof(steamID64))) {
		steamID64 = *reinterpret_cast<const uint64*>(pAuthTicket);
	}

	ns_address_render address(pAddr ? *pAddr : ns_address{});

	plg::print(LS_DETAILED, "[ConnectClient] = {}, {}, {}\n", name, address.String(), steamID64);

	ENetworkDisconnectionReason reason = g_PlayerManager.OnClientConnect(name, address.String(), steamID64);
	if (reason != NETWORK_DISCONNECT_INVALID) {
		g_pNetworkSystem->RejectConnection(hPeer, reason);
		polyhook::SetReturn<CServerSideClientBase*>(ret, nullptr);
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_ClientCommand(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// CPlayerSlot slot, const CCommand& _cmd
	auto slot = polyhook::GetArgument<int>(params, 1);
	auto args = polyhook::GetArgument<const CCommand*>(params, 2);
	if (args == nullptr) {
		return polyhook::ResultType::Ignored;
	}

	plg::print(LS_DETAILED, "[ClientCommand] = {}, {}\n", slot, args->GetCommandString());

	const char* cmd = args->Arg(0);

	auto result = g_ConCommandManager.ExecuteCommandCallbacks(cmd, CCommandContext(CommandTarget_t::CT_NO_TARGET, slot), *args, HookMode::Pre, ConCommandContext::Console);
	if (result >= ResultType::Handled) {
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}

void OnSteamAPIActivated(bool reloadMap = true) {
	g_pSteam = SteamGameServer();
	g_pSteamUGC = SteamGameServerUGC();

	if (!g_pSteam || !g_pSteamUGC) {
		plg::print(LS_WARNING, "StramAPI could not be initialized!\n");
		return;
	}

	g_PlayerManager.OnSteamAPIActivated();
#if defined (CS2)
	g_MultiAddonManager.OnSteamAPIActivated(reloadMap);
#endif
}

polyhook::ResultType Hook_GameServerSteamAPIActivated(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// This is only intended for dedicated servers
	if (!g_pEngineServer->IsDedicatedServer())
		return polyhook::ResultType::Ignored;

	plg::print(LS_DETAILED, "[GameServerSteamAPIActivated]\n");

	OnSteamAPIActivated();

	//g_GameServerSteamAPIActivatedListenerManager();
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_GameServerSteamAPIDeactivated(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	plg::print(LS_DETAILED, "[GameServerSteamAPIDeactivated]\n");

	g_PlayerManager.OnSteamAPIDeactivated();

	//g_GameServerSteamAPIDeactivatedListenerManager();
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_UpdateWhenNotInGame(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// float flFrameTime
	auto frameTime = polyhook::GetArgument<float>(params, 1);
	//plg::print(LS_DETAILED, "UpdateWhenNotInGame = {}\n", frameTime);
	g_UpdateWhenNotInGameListenerManager(frameTime);
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_PreWorldUpdate(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// bool simulating
	auto simulating = polyhook::GetArgument<bool>(params, 1);
	//plg::print(LS_DETAILED, "PreWorldUpdate = {}\n", simulating);

	g_ServerManager.OnPreWorldUpdate();

	g_PreWorldUpdateListenerManager(simulating);
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_FireOutputInternal(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// CEntityIOOutput* const self, CEntityInstance* activator, CEntityInstance* caller, const CPulseArgumentPack* args, float delay, const CPulseInputParamMap* paramMap, const CVariant* value
	auto self = polyhook::GetArgument<CEntityIOOutput* const>(params, 0);
	auto activator = polyhook::GetArgument<CEntityInstance*>(params, 1);
	auto caller = polyhook::GetArgument<CEntityInstance*>(params, 2);
	//auto args = polyhook::GetArgument<const CPulseArgumentPack*>(params, 3);
	auto delay = polyhook::GetArgument<float>(params, 4);
	//auto paramMap = polyhook::GetArgument<const CPulseInputParamMap*>(params, 5);
	//auto value = polyhook::GetArgument<const CVariant* const>(params, 6);

	ResultType result = type == polyhook::CallbackType::Post ?
		g_EntityOutputManager.FireOutputInternal_Post(self, activator, caller, delay) :
		g_EntityOutputManager.FireOutputInternal(self, activator, caller, delay);

	if (result >= ResultType::Handled) {
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}

#if defined (CS2)
polyhook::ResultType Hook_TerminateRound(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto gameRules = polyhook::GetArgument<CBaseGameRules*>(params, 0);
	auto delay = polyhook::GetArgument<float>(params, 1);
	auto reason = static_cast<CRoundEndReason>(polyhook::GetArgument<uint32_t>(params, 2));

	if (g_pCoreConfig->FixFlashAlertMessage && gameRules) {
		gameRules->m_bGameRestart = false;
	}

	g_RoundTerminatedListenerManager(delay, reason);

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_ScriptGetAddon(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	if (auto addon = g_MultiAddonManager.OnScriptGetAddon()) {
		polyhook::SetReturn<uint64_t>(hook, addon);
		return polyhook::ResultType::Supercede;
	}
	return polyhook::ResultType::Ignored;
}

#endif

polyhook::ResultType Hook_DispatchConCommand(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// auto cmd = polyhook::GetArgument<ConCommandRef* const>(params, 1);
	auto ctx = polyhook::GetArgument<const CCommandContext*>(params, 2);
	auto args = polyhook::GetArgument<const CCommand*>(params, 3);
	auto result = g_ConCommandManager.DispatchConCommand(ctx, args, static_cast<HookMode>(type));
	if (result >= ResultType::Handled) {
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_CheckTransmit(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto infoList = polyhook::GetArgument<CCheckTransmitInfo**>(params, 1);
	auto infoCount = polyhook::GetArgument<uint32_t>(params, 2);

	plg::view view(infoList, infoCount);

	g_ServerCheckTransmitListenerManager(view.get());
	g_TransmitManager.OnCheckTransmit(view.get());

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_CallGlobalChangeCallbacks(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// auto cmd = polyhook::GetArgument<ICvar* const>(params, 0);
	auto ref = polyhook::GetArgument<ConVarRefAbstract*>(params, 1);
	//auto nSlot = polyhook::GetArgument<CSplitScreenSlot>(params, 2);
	auto newValue = polyhook::GetArgument<const char*>(params, 3);
	auto oldValue = polyhook::GetArgument<const char*>(params, 4);

	g_ConVarManager.OnCvarsChanged(ref, newValue, oldValue);

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_HostStateRequest(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
#if defined (CS2)
	auto mgr = polyhook::GetArgument<CHostStateMgr*>(params, 0);
	auto request = polyhook::GetArgument<CHostStateRequest*>(params, 1);

	g_MultiAddonManager.OnHostStateRequest(mgr, request);
#endif

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_SwitchToLoop(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
#if defined (CS2)
	// const char* pszLoopModeName, KeyValues* pkvLoopOptions, uint32 nId, const char* pszAddonName, bool
	auto loopModeName = polyhook::GetArgument<const char*>(params, 1);

	g_MultiAddonManager.OnSwitchToLoop(loopModeName);
#endif

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_CreateFakeClient(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
#if PLATFORM_WINDOWS
	// MSVC x64 passes this, caller-owned return storage, then netname.
	auto name = polyhook::GetArgument<const char*>(params, 2);
#else
	auto name = polyhook::GetArgument<const char*>(params, 1);
#endif

	plg::print(LS_DETAILED, "[CreateFakeClient] = {}\n", name);

	ENetworkDisconnectionReason reason = g_PlayerManager.OnClientConnect(name, g_pNetworkSystem->GetLocalAdr().ToString(true), 0);
	if (reason != NETWORK_DISCONNECT_INVALID) {
#if PLATFORM_WINDOWS
		auto slot = polyhook::GetArgument<CPlayerSlot*>(params, 1);
		*slot = INVALID_PLAYER_SLOT;
		polyhook::SetReturn<CPlayerSlot*>(ret, slot);
#else
		polyhook::SetReturn<int>(ret, INVALID_PLAYER_SLOT_INDEX);
#endif
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_OnClientConnected(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// CPlayerSlot slot, const char* name, uint64 xuid, const char* networkID, const char* pszAddress, bool bFakePlayer
	CPlayerSlot slot = polyhook::GetArgument<int>(params, 1);
	auto name = polyhook::GetArgument<const char*>(params, 2);
	auto xuid = polyhook::GetArgument<uint64_t>(params, 3);
	auto networkID = polyhook::GetArgument<const char*>(params, 4);
	auto address = polyhook::GetArgument<const char*>(params, 5);
	auto fakePlayer = polyhook::GetArgument<bool>(params, 6);

	plg::print(LS_DETAILED, "[OnClientConnected] = {}, {}, {}, {}, {}, {}\n", slot.Get(), name, xuid, networkID, address, fakePlayer);

#if defined (CS2)
	if (!fakePlayer) {
		g_MultiAddonManager.OnClientConnect(xuid);
	}
#endif
	g_PlayerManager.OnClientConnected(slot, xuid);

	if (!fakePlayer) {
		g_PlayerManager.QueryClientInfo(slot);
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_CanHLTVClientConnect(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
#if defined (CS2)
	// CPlayerSlot slot, const CSteamID& steamID, ENetworkDisconnectionReason* pReason
	auto steamID = polyhook::GetArgument<const CSteamID*>(params, 2);

	g_MultiAddonManager.OnClientConnect(steamID->ConvertToUint64());
#endif

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_ProcessSignonStateMsg(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// CServerSideClientBase* client, SignonState_t state, int spawnCount
	auto client = polyhook::GetArgument<CServerSideClientBase*>(params, 0);
	if (!client) {
		return polyhook::ResultType::Ignored;
	}

	SignonState_t state = client->GetSignonState();
	CPlayerSlot slot = client->GetPlayerSlot();

	auto msgState = static_cast<SignonState_t>(polyhook::GetArgument<int>(params, 1));
	auto spawnCount = polyhook::GetArgument<int>(params, 2);

	plg::print(LS_DETAILED, "[ProcessSignonStateMsg] = {}, {}, msg: {}, {}\n", slot.Get(), SignonState_t_Name(state), SignonState_t_Name(msgState), spawnCount);

	// ClientFullyConnect is not used: the engine also calls it for SourceTV spectators, with a slot of the HLTV server
	if (msgState == SIGNONSTATE_FULL) {
		g_ClientFullyConnectListenerManager(slot);
	}

	g_ClientSignonStateChangedListenerManager(slot, state, spawnCount);

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_ReplyConnection(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
#if defined (CS2)
	auto server = polyhook::GetArgument<CNetworkGameServerBase*>(params, 0);
	auto client = polyhook::GetArgument<CServerSideClient*>(params, 1);

	if (type == polyhook::CallbackType::Post) {
		g_MultiAddonManager.OnReplyConnection_Post(server, client);
	} else if (g_MultiAddonManager.OnReplyConnection(server, client)) {
		return polyhook::ResultType::Supercede;
	}
#endif

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_SendNetMessage(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
#if defined (CS2)
	auto client = polyhook::GetArgument<CServerSideClient*>(params, 0);
	auto data = polyhook::GetArgument<CNetMessage*>(params, 1);
	auto bufType = (NetChannelBufType_t) polyhook::GetArgument<int8_t>(params, 2);

	if (auto* serializer = data->GetSerializerPB(); serializer && serializer->GetNetMessageInfo()->m_MessageId == UM_SayText2) {
		auto* chat = static_cast<const CUserMessageSayText2*>(data->AsMessage());
		auto receiver = g_PlayerManager.ToPlayer(client);
		auto sender = g_PlayerManager.ToPlayer(CPlayerSlot(chat->entityindex() - 1));
		if (receiver != nullptr && sender != nullptr && receiver->CanSeeChat(*sender) == false) {
			polyhook::SetReturn<bool>(ret, true);
			return polyhook::ResultType::Supercede;
		}
	}

	if (client->IsFakeClient() || client->IsHLTV()) {
		// Don't send messages to fake clients or replay clients
		return polyhook::ResultType::Ignored;
	}

	g_MultiAddonManager.OnSendNetMessage(client, data, bufType);

	auto* msgSerializable = data->GetSerializerPB();
	if (msgSerializable && (g_UserMessageManager.HasSendNetMessageHooks() || !g_SendNetMessageListenerManager.Empty() ||
		g_UserMessageManager.HasClientNetMessageHooks(msgSerializable->GetNetMessageInfo()->m_MessageId))) {
		{
			int playerSlot = client->GetPlayerSlot().Get();
			UserMessage message(msgSerializable, data, 1ULL << playerSlot);
			if (g_UserMessageManager.ExecuteSendNetMessageCallbacks(playerSlot, &message) >= ResultType::Handled) {
				// A blocked message still counts as sent, the caller has no reason to treat it as a failure
				polyhook::SetReturn<bool>(ret, true);
				return polyhook::ResultType::Supercede;
			}
			g_SendNetMessageListenerManager(playerSlot, &message);
		}
	}
#endif
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_SendNetMessage_HLTVClient(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
#if defined (CS2)
	auto client = polyhook::GetArgument<CServerSideClientBase*>(params, 0);
	auto data = polyhook::GetArgument<CNetMessage*>(params, 1);
	auto bufType = (NetChannelBufType_t) polyhook::GetArgument<int8_t>(params, 2);

	g_MultiAddonManager.OnSendNetMessage(client, data, bufType);
#endif
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_Serialize(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto data = polyhook::GetArgument<const CNetMessage*>(params, 2);
#if defined (CS2)
	if (data != nullptr) {
		g_MultiAddonManager.OnSerializeMessage(data);
	}
#endif
	if (data == nullptr || g_SerializeMessageListenerManager.Empty()) {
		return polyhook::ResultType::Ignored;
	}

	auto msgSerializable = data->GetSerializerPB();
	if (msgSerializable == nullptr) {
		return polyhook::ResultType::Ignored;
	}

	UserMessage message(msgSerializable, data, 0);
	g_SerializeMessageListenerManager(&message);

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_OnEntityCreated(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto entity = polyhook::GetArgument<CBaseEntity*>(params, 1);
	std::string_view name(entity->GetClassname());
	if (name.ends_with("gamerules")) {
		g_pGameRulesProxy = static_cast<CBaseGameRulesProxy *>(entity);
		g_pGameRules = g_pGameRulesProxy->m_pGameRules;

#if defined (CS2)
		v8::Isolate* isolate = v8::Isolate::TryGetCurrent();
		v8::Locker locker(isolate);
		v8::Isolate::Scope isolateScope(isolate);
		v8::HandleScope handleScope(isolate);

		g_pPointScript = static_cast<CBaseEntity*>(addresses::CreateEntityByName("point_script", -1));
		g_pPointScript->DispatchSpawn({
			{"targetname", "plugify_script"},
			/*{"cs_script", CS_SCRIPT_PATH}*/
		});
		static auto offset = GetOrLog(g_pGameConfig->GetOffset("CCSScript_EntityScript"));
		g_pScripts->AddToTail(reinterpret_cast<uint8_t*>(g_pPointScript) + offset);
#endif
	}

	g_EntityCreatedListenerManager(entity->GetRefEHandle().ToInt());
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_OnEntitySpawned(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto entity = polyhook::GetArgument<CBaseEntity*>(params, 1);
	std::string_view name(entity->GetClassname());
	if (name.ends_with("team_manager")) {
		g_TeamManagers[static_cast<CSTeam>(*entity->m_iTeamNum)] = static_cast<CTeam *>(entity);
	}
	g_EntitySpawnedListenerManager(entity->GetRefEHandle().ToInt());
	return polyhook::ResultType::Ignored;
}

// CBaseEntity::Spawn stores the hammerUniqueId keyvalue only in tools mode or for classes that enable it (props, doors, movers, point_template), store it for every entity
polyhook::ResultType Hook_EntitySystemSpawn(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	static const EntityKeyId_t hammerUniqueIdKey = EntityKeyId_t::Make("hammerUniqueId");

	auto num = polyhook::GetArgument<int>(params, 1);
	auto infos = polyhook::GetArgument<const EntitySpawnInfo_t*>(params, 2);
	for (int i = 0; i < num; ++i) {
		const EntitySpawnInfo_t& info = infos[i];
		if (!info.m_pEntity || !info.m_pEntity->m_pInstance || !info.m_pKeyValues)
			continue;

		const char* hammerId = info.m_pKeyValues->GetString(hammerUniqueIdKey);
		if (*hammerId == '\0')
			continue;

		auto entity = static_cast<CBaseEntity*>(info.m_pEntity->m_pInstance);
		entity->m_sUniqueHammerID->Set(hammerId);
	}
	return polyhook::ResultType::Ignored;
}

#if defined (CS2)
polyhook::ResultType Hook_SOCacheSubscribed(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto inv = polyhook::GetArgument<CCSPlayerInventory*>(params, 0);
	inventory::DropOwnCache(inv);
	inventory::SaveGameLoadout(inv);
	inventory::ValidateCreatedItems(inv);

	auto player = inventory::GetOwner(inv);
	if (player) {
		g_ClientInventoryLoadedListenerManager(player->GetPlayerSlot());
	}
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_SOCacheUnsubscribed(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto inv = polyhook::GetArgument<CCSPlayerInventory*>(params, 0);
	inventory::Forget(inv);
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_SOChanged(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	struct Snapshot {
		explicit Snapshot(CCSPlayerInventory* inv) : inventory(inv) {
			std::copy_n(&inv->m_LoadoutItems[0][0], LOADOUT_COUNT * LOADOUT_SLOT_COUNT, &loadout[0][0]);
		}

		CCSPlayerInventory* inventory;
		LoadoutSlot_t loadout[LOADOUT_COUNT][LOADOUT_SLOT_COUNT];
	};
	static std::vector<Snapshot> s_snapshots;

	auto inv = polyhook::GetArgument<CCSPlayerInventory*>(params, 0);
	if (type == polyhook::CallbackType::Pre) {
		s_snapshots.emplace_back(inv);
		return polyhook::ResultType::Ignored;
	}

	if (s_snapshots.empty())
		return polyhook::ResultType::Ignored;
	const Snapshot snapshot = s_snapshots.back();
	s_snapshots.pop_back();
	if (snapshot.inventory != inv)
		return polyhook::ResultType::Ignored;

	auto player = inventory::GetOwner(inv);
	bool blocked = false;
	for (int team = 0; team < LOADOUT_COUNT; ++team) {
		for (int slot = 0; slot < LOADOUT_SLOT_COUNT; ++slot) {
			const LoadoutSlot_t& before = snapshot.loadout[team][slot];
			const LoadoutSlot_t& after = inv->m_LoadoutItems[team][slot];
			if (before.m_ItemID == after.m_ItemID && before.m_ItemDefIndex == after.m_ItemDefIndex)
				continue;

			inventory::SaveGameLoadoutSlot(inv, team, slot);
			if (!player)
				continue;

			ResultType result = ResultType::Continue;
			if (auto listeners = g_ClientLoadoutChangedListenerManager.Get()) {
				for (const auto& listener : listeners->handlers) {
					result = std::max(result, listener(player->GetPlayerSlot(), static_cast<CSTeam>(team), static_cast<loadout_slot_t>(slot)));
					if (result == ResultType::Stop)
						break;
				}
			}

			if (result >= ResultType::Handled) {
				inv->m_LoadoutItems[team][slot] = before;
				blocked = true;
			}
		}
	}

	if (blocked) {
		inv->SendInventoryUpdateEvent();
	}
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_GiveNamedItem(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto player = g_PlayerManager.ToPlayer(polyhook::GetArgument<CPlayerPawnComponent*>(params, 0));
	if (!player)
		return polyhook::ResultType::Ignored;

	int playerSlot = player->GetPlayerSlot();
	if (type == polyhook::CallbackType::Post) {
		if (auto entity = static_cast<CBaseEntity*>(polyhook::GetReturnPointer(ret))) {
			g_ClientGiveNamedItemPostListenerManager(playerSlot, entity->GetRefEHandle().ToInt());
		}
		return polyhook::ResultType::Ignored;
	}

	auto name = polyhook::GetArgument<const char*>(params, 1);
	if (!name || polyhook::GetArgument<const CEconItemView*>(params, 3))
		return polyhook::ResultType::Ignored;

	uint64 itemId = 0;
	if (auto listeners = g_ClientGiveNamedItemListenerManager.Get()) {
		plg::string itemName(name);
		for (const auto& listener : listeners->handlers) {
			uint64 id = listener(playerSlot, itemName);
			if (!itemId) {
				itemId = id;
			}
		}
	}

	auto item = itemId ? inventory::GetItemView(playerSlot, itemId) : nullptr;
	if (!item)
		return polyhook::ResultType::Ignored;

	polyhook::SetArgument<CEconItemView*>(params, 3, item);
	return polyhook::ResultType::Handled;
}

// Runs the listeners of a pre hook: the highest result wins, Stop skips the rest
template<typename Manager, typename... Args>
ResultType DispatchResult(const Manager& manager, const Args&... args) {
	ResultType result = ResultType::Continue;
	if (auto listeners = manager.Get()) {
		for (const auto& listener : listeners->handlers) {
			result = std::max(result, listener(args...));
			if (result == ResultType::Stop)
				break;
		}
	}
	return result;
}

int ToHandle(CEntityInstance* entity) {
	return entity ? entity->GetRefEHandle().ToInt() : INVALID_EHANDLE_INDEX;
}

polyhook::ResultType Hook_TakeDamageOld(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// int64 CBaseEntity::TakeDamageOld(CBaseEntity* this, CTakeDamageInfo* info, CTakeDamageResult* result)
	auto entity = polyhook::GetArgument<CBaseEntity*>(params, 0);
	auto info = polyhook::GetArgument<CTakeDamageInfo*>(params, 1);
	auto result = polyhook::GetArgument<void*>(params, 2);
	if (!entity || !info)
		return polyhook::ResultType::Ignored;

	int entityHandle = ToHandle(entity);
	if (type == polyhook::CallbackType::Post) {
		g_EntityTakeDamagePostListenerManager(entityHandle, info, result);
		return polyhook::ResultType::Ignored;
	}

	if (DispatchResult(g_EntityTakeDamageListenerManager, entityHandle, info, result) >= ResultType::Handled) {
		polyhook::SetReturn<int64_t>(ret, 0);
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_EntityIdentityAcceptInput(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// bool CEntityIdentity::AcceptInput(CEntityIdentity* this, CUtlSymbolLarge* input, CEntityInstance* activator, CEntityInstance* caller, variant_t* value, int outputId, void*)
	// Every input of every entity comes here, so build the strings only for the listeners
	if (g_EntityAcceptInputListenerManager.Empty())
		return polyhook::ResultType::Ignored;

	auto identity = polyhook::GetArgument<CEntityIdentity*>(params, 0);
	auto input = polyhook::GetArgument<CUtlSymbolLarge*>(params, 1);
	if (!identity || !identity->m_pInstance || !input)
		return polyhook::ResultType::Ignored;

	plg::string value;
	if (auto variant = polyhook::GetArgument<variant_t*>(params, 4); variant && !variant->IsNull()) {
		CBufferString buffer;
		if (variant->AssignTo(buffer)) {
			value = buffer.Get();
		}
	}

	auto result = DispatchResult(g_EntityAcceptInputListenerManager,
		ToHandle(identity->m_pInstance),
		plg::string(input->String()),
		ToHandle(polyhook::GetArgument<CEntityInstance*>(params, 2)),
		ToHandle(polyhook::GetArgument<CEntityInstance*>(params, 3)),
		value);
	if (result >= ResultType::Handled) {
		polyhook::SetReturn<bool>(ret, false);
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_CanAcquire(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// AcquireResult CCSPlayer_ItemServices::CanAcquire(CCSPlayer_ItemServices* this, CEconItemView* item, AcquireMethod method, void*)
	if (g_ClientCanAcquireListenerManager.Empty())
		return polyhook::ResultType::Ignored;

	auto player = g_PlayerManager.ToPlayer(polyhook::GetArgument<CPlayerPawnComponent*>(params, 0));
	auto item = polyhook::GetArgument<CEconItemView*>(params, 1);
	if (!player || !item)
		return polyhook::ResultType::Ignored;

	if (DispatchResult(g_ClientCanAcquireListenerManager, static_cast<int>(player->GetPlayerSlot()), static_cast<void*>(item), polyhook::GetArgument<int>(params, 2)) >= ResultType::Handled) {
		constexpr int8_t AcquireResult_NotAllowedByProhibition = 10;
		polyhook::SetReturn<int8_t>(ret, AcquireResult_NotAllowedByProhibition);
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_ProcessUsercmds(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// int CBasePlayerController::ProcessUsercmds(CBasePlayerController* this, CUserCmd* cmds, int count, bool paused, float margin)
	if (g_ClientProcessUsercmdsListenerManager.Empty())
		return polyhook::ResultType::Ignored;

	auto player = g_PlayerManager.ToPlayer(polyhook::GetArgument<CBasePlayerController*>(params, 0));
	if (!player)
		return polyhook::ResultType::Ignored;

	auto cmds = usercmd::FromArray(polyhook::GetArgument<CUserCmd*>(params, 1), polyhook::GetArgument<int>(params, 2));
	g_ClientProcessUsercmdsListenerManager(player->GetPlayerSlot(), cmds, polyhook::GetArgument<bool>(params, 3), polyhook::GetArgument<float>(params, 4));
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_PostThink(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	if (auto player = g_PlayerManager.ToPlayer(polyhook::GetArgument<CBasePlayerPawn*>(params, 0))) {
		g_ClientPostThinkListenerManager(player->GetPlayerSlot());
	}
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_OnJump(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// int64 CCSPlayerModernJump::OnJump(CCSPlayerModernJump* this, CMoveData* mv), this + 8 is the movement services
	auto jump = polyhook::GetArgument<uint8_t*>(params, 0);
	auto moveData = polyhook::GetArgument<CMoveData*>(params, 1);
	if (!jump || !moveData)
		return polyhook::ResultType::Ignored;

	auto services = *reinterpret_cast<CPlayerPawnComponent**>(jump + 8);
	auto player = services ? g_PlayerManager.ToPlayer(services) : nullptr;
	if (!player)
		return polyhook::ResultType::Ignored;

	if (type == polyhook::CallbackType::Post) {
		g_ClientJumpPostListenerManager(player->GetPlayerSlot(), moveData);
	} else {
		g_ClientJumpListenerManager(player->GetPlayerSlot(), moveData);
	}
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_ProcessMovement(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// void CPlayer_MovementServices::ProcessMovement(CPlayer_MovementServices* this, CMoveData* mv)
	bool post = type == polyhook::CallbackType::Post;
	if (post ? g_ClientProcessMovementPostListenerManager.Empty() : g_ClientProcessMovementListenerManager.Empty())
		return polyhook::ResultType::Ignored;

	auto services = polyhook::GetArgument<CPlayerPawnComponent*>(params, 0);
	auto moveData = polyhook::GetArgument<CMoveData*>(params, 1);
	auto player = services && moveData ? g_PlayerManager.ToPlayer(services) : nullptr;
	if (!player)
		return polyhook::ResultType::Ignored;

	if (post) {
		g_ClientProcessMovementPostListenerManager(player->GetPlayerSlot(), moveData);
	} else {
		g_ClientProcessMovementListenerManager(player->GetPlayerSlot(), moveData);
	}
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_WeaponDrop(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// void CCSPlayer_WeaponServices::DropWeapon(CCSPlayer_WeaponServices* this, CBasePlayerWeapon* weapon, Vector* target, Vector* velocity)
	auto player = g_PlayerManager.ToPlayer(polyhook::GetArgument<CPlayerPawnComponent*>(params, 0));
	auto weapon = polyhook::GetArgument<CEntityInstance*>(params, 1);
	if (!player || !weapon)
		return polyhook::ResultType::Ignored;

	if (DispatchResult(g_ClientWeaponDropListenerManager, static_cast<int>(player->GetPlayerSlot()), ToHandle(weapon)) >= ResultType::Handled) {
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_BumpWeapon(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// int CCSPlayer_WeaponServices::BumpWeapon(CCSPlayer_WeaponServices* this, CBasePlayerWeapon* weapon), 0 leaves the weapon where it is
	if (g_ClientWeaponPickupListenerManager.Empty())
		return polyhook::ResultType::Ignored;

	auto player = g_PlayerManager.ToPlayer(polyhook::GetArgument<CPlayerPawnComponent*>(params, 0));
	auto weapon = polyhook::GetArgument<CEntityInstance*>(params, 1);
	if (!player || !weapon)
		return polyhook::ResultType::Ignored;

	if (DispatchResult(g_ClientWeaponPickupListenerManager, static_cast<int>(player->GetPlayerSlot()), ToHandle(weapon)) >= ResultType::Handled) {
		polyhook::SetReturn<int32_t>(ret, 0);
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_GiveDefaultItems(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// void CCSPlayer_ItemServices::GiveDefaultItems(CCSPlayer_ItemServices* this)
	if (auto player = g_PlayerManager.ToPlayer(polyhook::GetArgument<CPlayerPawnComponent*>(params, 0))) {
		g_ClientGiveDefaultItemsListenerManager(player->GetPlayerSlot());
	}
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_WeaponReload(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	if (auto weapon = polyhook::GetArgument<CEntityInstance*>(params, 0)) {
		g_WeaponReloadListenerManager(ToHandle(weapon));
	}
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_WeaponReloadAction(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	if (auto weapon = polyhook::GetArgument<CEntityInstance*>(params, 0)) {
		g_WeaponReloadActionListenerManager(ToHandle(weapon));
	}
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_GoToIntermission(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	// void CCSGameRules::GoToIntermission(CCSGameRules* this, bool abortedMatch)
	if (DispatchResult(g_GoToIntermissionListenerManager, polyhook::GetArgument<bool>(params, 1)) >= ResultType::Handled) {
		return polyhook::ResultType::Supercede;
	}
	return polyhook::ResultType::Ignored;
}

#endif

polyhook::ResultType Hook_OnEntityDeleted(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto entity = polyhook::GetArgument<CBaseEntity*>(params, 1);
	std::string_view name(entity->GetClassname());
	if (name.ends_with("gamerules")) {
		g_pGameRulesProxy = nullptr;
		g_pGameRules = nullptr;
	} else if (name.ends_with("team_manager")) {
		g_TeamManagers.erase(static_cast<CSTeam>(*entity->m_iTeamNum));
	} else if (entity == g_pPointScript) {
#if defined (CS2)
		// CSScript::ResolveModule uses the last script without checking it, so a deleted one must not stay there
		static auto offset = GetOrLog(g_pGameConfig->GetOffset("CCSScript_EntityScript"));
		g_pScripts->FindAndRemove(reinterpret_cast<uint8_t*>(g_pPointScript) + offset);
#endif
		g_pPointScript = nullptr;
	}

	g_EntityDeletedListenerManager(entity->GetRefEHandle().ToInt());
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_OnEntityParentChanged(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto entity = polyhook::GetArgument<CBaseEntity*>(params, 1);
	auto newParent = polyhook::GetArgument<CBaseEntity*>(params, 2);

	g_EntityParentChangedListenerManager(entity->GetRefEHandle().ToInt(), newParent ? newParent->GetRefEHandle().ToInt() : INVALID_EHANDLE_INDEX);
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_ProcessRespondCvarValue(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto client = polyhook::GetArgument<CServerSideClientBase*>(params, 0);
	auto msg = polyhook::GetArgument<CCLCMsg_RespondCvarValue_t*>(params, 1);

	g_PlayerManager.OnRespondCvarValue(client, *msg);
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_ProcessVoiceData(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto client = polyhook::GetArgument<CServerSideClientBase*>(params, 0);

	// Counts muted players too, so plugins can tell them why nobody hears them
	g_PlayerManager.OnClientVoiceData(client->GetPlayerSlot());

	auto player = g_PlayerManager.ToPlayer(client);
	if (player != nullptr && (player->GetVoiceFlags() & Speak_Muted)) {
		polyhook::SetReturn<bool>(ret, true);
		return polyhook::ResultType::Supercede;
	}

	// The engine broadcasts this message after the hook, so changes reach every listener
	auto msg = const_cast<CCLCMsg_VoiceData_t*>(polyhook::GetArgument<const CCLCMsg_VoiceData_t*>(params, 1));
	if (g_UserMessageManager.ExecuteClientVoiceDataCallbacks(client->GetPlayerSlot().Get(), msg) >= ResultType::Handled) {
		polyhook::SetReturn<bool>(ret, true);
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_IsHearingClient(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto client = polyhook::GetArgument<CServerSideClientBase*>(params, 0);
	auto senderSlot = CPlayerSlot(polyhook::GetArgument<int>(params, 1));

	// The sender's own voice is the loopback setting of the client
	if (client->GetPlayerSlot() == senderSlot) {
		return polyhook::ResultType::Ignored;
	}

	auto receiver = g_PlayerManager.ToPlayer(client);
	auto sender = g_PlayerManager.ToPlayer(senderSlot);
	if (receiver == nullptr || sender == nullptr) {
		return polyhook::ResultType::Ignored;
	}

	if (auto hearing = receiver->CanHearVoice(*sender)) {
		polyhook::SetReturn<bool>(ret, *hearing);
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_BuildGameSessionManifest(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	//auto system = polyhook::GetArgument<IGameSystem*>(params, 0);
	auto msg = polyhook::GetArgument<EventBuildGameSessionManifest_t*>(params, 1);

	g_BuildGameSessionManifestListenerManager();

	// msg->m_pResourceManifest->AddResource(CS_SCRIPT_PATH);
	for (const auto& resource : g_Precached) {
		msg->m_pResourceManifest->AddResource(resource.c_str());
	}

	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_RegisterFunction(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	g_pScriptVM = polyhook::GetArgument<IScriptVM*>(params, 0);
	auto pBinding = polyhook::GetArgument<ScriptFunctionBinding_t*>(params, 1);
	vscript::RegisterFunction(pBinding);
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_RegisterScriptClass(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	g_pScriptVM = polyhook::GetArgument<IScriptVM*>(params, 0);
	auto classDesc = polyhook::GetArgument<ScriptClassDesc_t*>(params, 1);
	vscript::RegisterScriptClass(classDesc);
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_RegisterInstance(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	g_pScriptVM = polyhook::GetArgument<IScriptVM*>(params, 0);
	auto classDesc = polyhook::GetArgument<ScriptClassDesc_t*>(params, 1);
	auto instance = polyhook::GetArgument<void*>(params, 2);
	vscript::RegisterScriptClass(classDesc, instance);
	return polyhook::ResultType::Ignored;
}

#if defined (CS2)
polyhook::ResultType Hook_IsolateEnter(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto isolate = polyhook::GetArgument<v8::Isolate*>(params, 0);
	isolate->SetData(v8::Isolate::GetNumberOfDataSlots() - 2, new v8::Locker(isolate));
	return polyhook::ResultType::Ignored;
}

polyhook::ResultType Hook_IsolateExit(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	auto isolate = polyhook::GetArgument<v8::Isolate*>(params, 0);
	delete reinterpret_cast<v8::Locker*>(isolate->GetData(v8::Isolate::GetNumberOfDataSlots() - 2));
	isolate->SetData(v8::Isolate::GetNumberOfDataSlots() - 2, nullptr);
	return polyhook::ResultType::Ignored;
}
#endif

#if PLATFORM_WINDOWS
polyhook::ResultType Hook_PreloadLibrary(polyhook::HookHandle hook, polyhook::ParametersHandle params, int count, polyhook::ReturnHandle ret, polyhook::CallbackType type) {
	HMODULE hModule = (HMODULE) polyhook::GetArgument<void*>(params, 0);

	IMAGE_DOS_HEADER* pDOSHeader = reinterpret_cast<IMAGE_DOS_HEADER*>(hModule);
	IMAGE_NT_HEADERS* pNTHeaders = reinterpret_cast<IMAGE_NT_HEADERS*>(reinterpret_cast<uintptr_t>(hModule) + pDOSHeader->e_lfanew);
	IMAGE_OPTIONAL_HEADER* pOptionalHeader = &pNTHeaders->OptionalHeader;

	IMAGE_DATA_DIRECTORY clrRuntimeHeader = pOptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_COM_DESCRIPTOR];
	if (clrRuntimeHeader.VirtualAddress != 0 && clrRuntimeHeader.Size != 0) {
		return polyhook::ResultType::Supercede;
	}

	return polyhook::ResultType::Ignored;
}
#endif
}

#define STR(s) #s

// Detours the function a class keeps in a slot of its virtual table, so the hook covers every object of
// the class and needs no signature: the table is found by RTTI, the slot comes from the gamedata offsets.
template<typename Func>
Result<Memory> AddHookVTableSlot(std::string_view table, std::string_view name, int index, const HookManager::Callback& callback, std::initializer_list<HookManager::Type> types) {
	Memory vtable;
	UNWRAP(vtable, g_pGameConfig->GetVTable(table));
	return g_HookManager.AddHookDetourFunc<Func>(name, reinterpret_cast<uintptr_t>(vtable.As<void**>()[index]), callback, types);
}

Result<void> SetupHooks() {
	using enum polyhook::CallbackType;

	CHECK(g_HookManager.AddHookVTableFunc(STR(IGameEventManager2::FireEvent), &IGameEventManager2::FireEvent, g_pGameEventManager, Hook_FireEvent, {Pre, Post}));
	using PostEventAbstract = void(IGameEventSystem::*)(CSplitScreenSlot slot, bool localOnly, int clientCount, const uint64 *clients, INetworkMessageInternal *event, const CNetMessage *data, unsigned long size, NetChannelBufType_t bufType);
	CHECK(g_HookManager.AddHookVTableFunc<PostEventAbstract>(STR(IGameEventSystem::PostEventAbstract), &IGameEventSystem::PostEventAbstract, g_pGameEventSystem, Hook_PostEvent, {Pre, Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(INetworkMessages::SerializeAbstract), &INetworkMessages::SerializeAbstract, g_pNetworkMessages, Hook_Serialize, {Pre}));

#if PLATFORM_WINDOWS
	// The cast describes the hook's physical signature; it is never called as a member pointer.
	using CreateFakeClientAbi = CPlayerSlot*(IVEngineServer2::*)(CPlayerSlot*, const char*);
	CHECK(g_HookManager.AddHookVTableFunc(STR(IVEngineServer2::CreateFakeClient), reinterpret_cast<CreateFakeClientAbi>(&IVEngineServer2::CreateFakeClient), g_pEngineServer, Hook_CreateFakeClient, {Pre}));
#else
	CHECK(g_HookManager.AddHookVTableFunc(STR(IVEngineServer2::CreateFakeClient), &IVEngineServer2::CreateFakeClient, g_pEngineServer, Hook_CreateFakeClient, {Pre}));
#endif
	CHECK(g_HookManager.AddHookVTableFunc(STR(IServerGameClients::OnClientConnected), &IServerGameClients::OnClientConnected, g_pSource2GameClients, Hook_OnClientConnected, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(IServerGameClients::CanHLTVClientConnect), &IServerGameClients::CanHLTVClientConnect, g_pSource2GameClients, Hook_CanHLTVClientConnect, {Pre}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(IServerGameClients::ClientCommand), &IServerGameClients::ClientCommand, g_pSource2GameClients, Hook_ClientCommand, {Pre}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(IServerGameClients::ClientActive), &IServerGameClients::ClientActive, g_pSource2GameClients, Hook_ClientActive, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(IServerGameClients::ClientPutInServer), &IServerGameClients::ClientPutInServer, g_pSource2GameClients, Hook_ClientPutInServer, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(IServerGameClients::ClientDisconnect), &IServerGameClients::ClientDisconnect, g_pSource2GameClients, Hook_ClientDisconnect, {Pre}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(IServerGameClients::ClientSettingsChanged), &IServerGameClients::ClientSettingsChanged, g_pSource2GameClients, Hook_ClientSettingsChanged, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(INetworkServerService::StartupServer), &INetworkServerService::StartupServer, g_pNetworkServerService, Hook_StartupServer, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(INetworkServerService::DisconnectGameNow), &INetworkServerService::DisconnectGameNow, g_pNetworkServerService, Hook_DisconnectGameNow, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(ISource2Server::GameServerSteamAPIActivated), &ISource2Server::GameServerSteamAPIActivated, g_pSource2Server, Hook_GameServerSteamAPIActivated, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(ISource2Server::GameServerSteamAPIDeactivated), &ISource2Server::GameServerSteamAPIDeactivated, g_pSource2Server, Hook_GameServerSteamAPIDeactivated, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(ISource2Server::UpdateWhenNotInGame), &ISource2Server::UpdateWhenNotInGame, g_pSource2Server, Hook_UpdateWhenNotInGame, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(ISource2Server::PreWorldUpdate), &ISource2Server::PreWorldUpdate, g_pSource2Server, Hook_PreWorldUpdate, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(IServerGameDLL::GameFrame), &IServerGameDLL::GameFrame, g_pSource2Server, Hook_GameFrame, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(ICvar::DispatchConCommand), &ICvar::DispatchConCommand, g_pCVar, Hook_DispatchConCommand, {Pre, Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(ICvar::CallGlobalChangeCallbacks), &ICvar::CallGlobalChangeCallbacks, g_pCVar, Hook_CallGlobalChangeCallbacks, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(ISource2GameEntities::CheckTransmit), &ISource2GameEntities::CheckTransmit, g_pSource2GameEntities, Hook_CheckTransmit, {Post}));

	IEntityListener* pSource2GameEntitiesEntityListener = dynamic_cast<IEntityListener*>(g_pSource2GameEntities);

	CHECK(g_HookManager.AddHookVTableFunc(STR(IEntityListener::OnEntityCreated), &IEntityListener::OnEntityCreated, pSource2GameEntitiesEntityListener, Hook_OnEntityCreated, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(IEntityListener::OnEntitySpawned), &IEntityListener::OnEntitySpawned, pSource2GameEntitiesEntityListener, Hook_OnEntitySpawned, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(IEntityListener::OnEntityDeleted), &IEntityListener::OnEntityDeleted, pSource2GameEntitiesEntityListener, Hook_OnEntityDeleted, {Post}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(IEntityListener::OnEntityParentChanged), &IEntityListener::OnEntityParentChanged, pSource2GameEntitiesEntityListener, Hook_OnEntityParentChanged, {Post}));

	{
		// Always on: FilterConsoleCleaner and the OnLogFormat / OnLogMessage listeners. With neither in use the
		// hook returns after two empty checks.
		using LogDirect = LoggingResponse_t (*)(void* loggingSystem, LoggingChannelID_t channel, LoggingSeverity_t severity, const void* context, const char* message, va_list* args);
		if (auto result = g_HookManager.AddHookDetourFunc<LogDirect>("LogDirect", Hook_LogDirect, {Pre}); !result) {
			plg::print(LS_WARNING, "FilterConsoleCleaner and the log listeners are disabled: {}\n", result.error());
		}
	}

	static Memory CLuaVM;
	UNWRAP(CLuaVM, g_pGameConfig->GetVTable("CLuaVM"));
	CHECK(g_HookManager.AddHookVFuncFunc(STR(IScriptVM::RegisterFunction), &IScriptVM::RegisterFunction, CLuaVM, Hook_RegisterFunction, {Pre}));
	CHECK(g_HookManager.AddHookVFuncFunc(STR(IScriptVM::RegisterScriptClass), &IScriptVM::RegisterScriptClass, CLuaVM, Hook_RegisterScriptClass, {Pre}));
	using RegisterInstanceFn = HSCRIPT(IScriptVM::*)(ScriptClassDesc_t *desc, void *instance);
	CHECK(g_HookManager.AddHookVFuncFunc<RegisterInstanceFn>(STR(IScriptVM::RegisterInstance), &IScriptVM::RegisterInstance, CLuaVM, Hook_RegisterInstance, {Pre}));
	//using SetValueFn = bool(IScriptVM::*)(HSCRIPT hScope, const char *pszKey, const ScriptVariant_t STR(value);), &value);
	//CHECK(g_HookManager.AddHookVFuncFunc<SetValueFn>(STR(IScriptVM::SetValue), &IScriptVM::SetValue, STR(*table3), &*table3, Hook_SetValue, {Pre}));
	//CHECK(g_HookManager.AddHookVFuncFunc(STR(IScriptVM::LookupFunction), &IScriptVM::LookupFunction, STR(*table3), &*table3, Hook_LookupFunction, {Post}));
	//CHECK(g_HookManager.AddHookVFuncFunc(STR(IScriptVM::ReleaseFunction), &IScriptVM::ReleaseFunction, STR(*table3), &*table3, Hook_ReleaseFunction, {Pre}));
	//CHECK(g_HookManager.AddHookVFuncFunc(STR(IScriptVM::ExecuteFunction), &IScriptVM::ExecuteFunction, STR(*table3), &*table3, Hook_ExecuteFunction, {Pre}));

#if defined (CS2)
	using HostStateRequestFn = void* (*)(CHostStateMgr *manager, CHostStateRequest* request);
	CHECK(g_HookManager.AddHookDetourFunc<HostStateRequestFn>("CHostStateMgr::StartNewRequest", Hook_HostStateRequest, {Pre}));
	CHECK(g_HookManager.AddHookVTableFunc(STR(IEngineServiceMgr::SwitchToLoop), &IEngineServiceMgr::SwitchToLoop, g_pEngineServiceMgr, Hook_SwitchToLoop, {Pre}));
	using ReplyConnectionFn = void (*)(CNetworkGameServerBase *server, CServerSideClient* client);
	CHECK(g_HookManager.AddHookDetourFunc<ReplyConnectionFn>("CNetworkGameServer::ReplyConnection", Hook_ReplyConnection, {Pre, Post}));
	using FireOutputInternalFn = void(*)(CEntityIOOutput*, CEntityInstance*, CEntityInstance*, const CPulseArgumentPack*, float, const CPulseInputParamMap*, const CVariant*);
	CHECK(g_HookManager.AddHookDetourFunc<FireOutputInternalFn>("CEntityIOOutput::FireOutputInternal", Hook_FireOutputInternal, {Pre, Post}));

	static Memory CGameEntitySystem;
	UNWRAP(CGameEntitySystem, g_pGameConfig->GetVTable("CGameEntitySystem"));
	CHECK(g_HookManager.AddHookVFuncFunc(STR(CEntitySystem::Spawn), &CEntitySystem::Spawn, CGameEntitySystem, Hook_EntitySystemSpawn, {Pre}));

	static Memory CServerSideClient;
	UNWRAP(CServerSideClient, g_pGameConfig->GetVTable("CServerSideClient"));
	CHECK(g_HookManager.AddHookVFuncFunc(STR(CServerSideClientBase::ProcessRespondCvarValue), &CServerSideClientBase::ProcessRespondCvarValue, CServerSideClient, Hook_ProcessRespondCvarValue, {Pre}));
	CHECK(g_HookManager.AddHookVFuncFunc(STR(CServerSideClientBase::ProcessVoiceData), &CServerSideClientBase::ProcessVoiceData, CServerSideClient, Hook_ProcessVoiceData, {Pre}));
	CHECK(g_HookManager.AddHookVFuncFunc(STR(CServerSideClientBase::IsHearingClient), &CServerSideClientBase::IsHearingClient, CServerSideClient, Hook_IsHearingClient, {Pre}));
	CHECK(g_HookManager.AddHookVFuncFunc(STR(CServerSideClientBase::SendNetMessage), &CServerSideClientBase::SendNetMessage, CServerSideClient, Hook_SendNetMessage, {Pre}));
	CHECK(g_HookManager.AddHookVFuncFunc(STR(CServerSideClientBase::PerformDisconnection), &CServerSideClientBase::PerformDisconnection, CServerSideClient, Hook_PerformDisconnection, {Pre}));
	CHECK(g_HookManager.AddHookVFuncFunc(STR(CServerSideClientBase::Reactivate), &CServerSideClientBase::Reactivate, CServerSideClient, Hook_Reactivate, {Post}));
	CHECK(g_HookManager.AddHookVFuncFunc(STR(CServerSideClientBase::ProcessSignonStateMsg), &CServerSideClientBase::ProcessSignonStateMsg, CServerSideClient, Hook_ProcessSignonStateMsg, {Post}));

	static Memory CHLTVClient;
	UNWRAP(CHLTVClient, g_pGameConfig->GetVTable("CHLTVClient"));
	CHECK(g_HookManager.AddHookVFuncFunc(STR(CServerSideClientBase::SendNetMessage), &CServerSideClientBase::SendNetMessage, CHLTVClient, Hook_SendNetMessage_HLTVClient, {Pre}));

	static Memory CGameRulesGameSystem;
	UNWRAP(CGameRulesGameSystem, g_pGameConfig->GetVTable("CGameRulesGameSystem"));
	CHECK(g_HookManager.AddHookVFuncFunc(STR(IGameSystem::BuildGameSessionManifest), &IGameSystem::BuildGameSessionManifest, CGameRulesGameSystem, Hook_BuildGameSessionManifest, {Pre}));

	using TerminateRoundFn = void(*)(CGameRules*, float, uint32_t, uint64_t, uint32_t);
	CHECK(g_HookManager.AddHookDetourFunc<TerminateRoundFn>("CGameRules::TerminateRound", Hook_TerminateRound, {Pre}));

#if defined (CS2)
	static Memory CCSPlayerInventory;
	UNWRAP(CCSPlayerInventory, g_pGameConfig->GetVTable("CCSPlayerInventory"));
#if PLATFORM_WINDOWS
	using SOCacheSubscribedFn = void(GCSDK::ISharedObjectListener::*)(const GCSDK::SOID_t*, GCSDK::CGCClientSharedObjectCache*, GCSDK::ESOCacheEvent);
	using SOChangedFn = void(GCSDK::ISharedObjectListener::*)(const GCSDK::SOID_t*, const GCSDK::CSharedObject*, GCSDK::ESOCacheEvent);
#else
	using SOCacheSubscribedFn = void(GCSDK::ISharedObjectListener::*)(uint64, uint64, GCSDK::CGCClientSharedObjectCache*, GCSDK::ESOCacheEvent);
	using SOChangedFn = void(GCSDK::ISharedObjectListener::*)(uint64, uint64, const GCSDK::CSharedObject*, GCSDK::ESOCacheEvent);
#endif
	CHECK(g_HookManager.AddHookVFuncFunc<SOCacheSubscribedFn>(STR(GCSDK::ISharedObjectListener::SOCacheSubscribed), std::bit_cast<SOCacheSubscribedFn>(&GCSDK::ISharedObjectListener::SOCacheSubscribed), CCSPlayerInventory, Hook_SOCacheSubscribed, {Post}));
	CHECK(g_HookManager.AddHookVFuncFunc<SOCacheSubscribedFn>(STR(GCSDK::ISharedObjectListener::SOCacheUnsubscribed), std::bit_cast<SOCacheSubscribedFn>(&GCSDK::ISharedObjectListener::SOCacheUnsubscribed), CCSPlayerInventory, Hook_SOCacheUnsubscribed, {Pre}));
	CHECK(g_HookManager.AddHookVFuncFunc<SOChangedFn>(STR(GCSDK::ISharedObjectListener::SOCreated), std::bit_cast<SOChangedFn>(&GCSDK::ISharedObjectListener::SOCreated), CCSPlayerInventory, Hook_SOChanged, {Pre, Post}));
	CHECK(g_HookManager.AddHookVFuncFunc<SOChangedFn>(STR(GCSDK::ISharedObjectListener::SOUpdated), std::bit_cast<SOChangedFn>(&GCSDK::ISharedObjectListener::SOUpdated), CCSPlayerInventory, Hook_SOChanged, {Pre, Post}));
	CHECK(g_HookManager.AddHookVFuncFunc<SOChangedFn>(STR(GCSDK::ISharedObjectListener::SODestroyed), std::bit_cast<SOChangedFn>(&GCSDK::ISharedObjectListener::SODestroyed), CCSPlayerInventory, Hook_SOChanged, {Pre, Post}));

	using GiveNamedItemFn = CBaseEntity* (*)(CCSPlayer_ItemServices*, const char*, int, const CEconItemView*, bool, const Vector*);
	CHECK(g_HookManager.AddHookDetourFunc<GiveNamedItemFn>("CCSPlayer_ItemServices::GiveNamedItem", reinterpret_cast<uintptr_t>(addresses::CCSPlayer_ItemServices_GiveNamedItem), Hook_GiveNamedItem, {Pre, Post}));

	{
		// A missing signature only disables its listener. The prototypes are the ones the plugins
		// hooked these functions with, so a detour they share keeps the same calling convention.
		auto optional = [](const Result<Memory>& result) {
			if (!result) {
				plg::print(LS_WARNING, "{}\n", result.error());
			}
		};

		using TakeDamageOldFn = int64_t(*)(CBaseEntity*, CTakeDamageInfo*, void*);
		optional(g_HookManager.AddHookDetourFunc<TakeDamageOldFn>("CBaseEntity::TakeDamageOld", Hook_TakeDamageOld, {Pre, Post}));
		using AcceptInputFn = bool(*)(CEntityIdentity*, CUtlSymbolLarge*, CEntityInstance*, CEntityInstance*, variant_t*, void*, void*);
		optional(g_HookManager.AddHookDetourFunc<AcceptInputFn>("CEntityIdentity::AcceptInput", Hook_EntityIdentityAcceptInput, {Pre}));
		using CanAcquireFn = int8_t(*)(void*, CEconItemView*, int32_t, void*);
		optional(g_HookManager.AddHookDetourFunc<CanAcquireFn>("CCSPlayer_ItemServices::CanAcquire", Hook_CanAcquire, {Pre}));
		using ProcessUsercmdsFn = void*(*)(CBasePlayerController*, void*, int32_t, bool, float);
		optional(g_HookManager.AddHookDetourFunc<ProcessUsercmdsFn>("CBasePlayerController::ProcessUsercmds", Hook_ProcessUsercmds, {Pre}));
		using PostThinkFn = void*(*)(CBasePlayerPawn*, double, float);
		optional(AddHookVTableSlot<PostThinkFn>("CCSPlayerPawn", "CCSPlayerPawn::PostThink", vtable_slots::CBasePlayerPawn_PostThink(), Hook_PostThink, {Post}));
		using OnJumpFn = int64_t(*)(void*, CMoveData*);
		optional(g_HookManager.AddHookDetourFunc<OnJumpFn>("OnJumpModern", Hook_OnJump, {Pre, Post}));
		using ProcessMovementFn = void*(*)(void*, CMoveData*);
		optional(AddHookVTableSlot<ProcessMovementFn>("CCSPlayer_MovementServices", "CCSPlayer_MovementServices::ProcessMovement", vtable_slots::CCSPlayer_MovementServices_ProcessMovement(), Hook_ProcessMovement, {Pre, Post}));
		// void CCSPlayer_WeaponServices::DropWeapon(CCSPlayer_WeaponServices* this, CBasePlayerWeapon* weapon, Vector* target, Vector* velocity):
		// every drop ends here (WeaponDrop calls it after splitting a stack), sdk slot in the CCSPlayer_WeaponServices table.
		using DropWeaponFn = void(*)(void*, void*, void*, void*);
		optional(AddHookVTableSlot<DropWeaponFn>("CCSPlayer_WeaponServices", "CCSPlayer_WeaponServices::DropWeapon", vtable_slots::CCSPlayer_WeaponServices_DropWeapon(), Hook_WeaponDrop, {Pre}));
		using BumpWeaponFn = int32_t(*)(void*, CBasePlayerWeapon*);
		optional(AddHookVTableSlot<BumpWeaponFn>("CCSPlayer_WeaponServices", "CCSPlayer_WeaponServices::BumpWeapon", vtable_slots::CCSPlayer_WeaponServices_BumpWeapon(), Hook_BumpWeapon, {Pre}));
		using GiveDefaultItemsFn = void*(*)(void*);
		optional(g_HookManager.AddHookDetourFunc<GiveDefaultItemsFn>("CCSPlayer_ItemServices::GiveDefaultItems", Hook_GiveDefaultItems, {Post}));
		using ReloadFn = int8_t(*)(void*);
		// CCSWeaponBaseGun::Reload: slot of CCSWeaponBase::Reload (sdk) in the CCSWeaponBaseGun table;
		// the guns share it, shotguns, grenades and items override Reload themselves.
		optional(AddHookVTableSlot<ReloadFn>("CCSWeaponBaseGun", "CCSWeaponBaseGun::Reload", vtable_slots::CCSWeaponBase_Reload(), Hook_WeaponReload, {Post}));
		using ReloadActionFn = int64_t(*)(void*, void*);
		optional(g_HookManager.AddHookDetourFunc<ReloadActionFn>("CCSWeaponBase::ItemPostFrame_ProcessReloadAction", Hook_WeaponReloadAction, {Post}));
		using GoToIntermissionFn = int64_t(*)(void*, bool);
		optional(AddHookVTableSlot<GoToIntermissionFn>("CCSGameRules", "CCSGameRules::GoToIntermission", vtable_slots::CCSGameRules_GoToIntermission(), Hook_GoToIntermission, {Pre}));
	}
#endif

	using ScriptGetAddonFn = uint64(*)();
	CHECK(g_HookManager.AddHookDetourFunc<ScriptGetAddonFn>("ScriptGetAddon", Hook_ScriptGetAddon, {Pre}));

#if 1
	using v8IsolateFn = void(*)(v8::Isolate*);

	uint8_t* v8IsolateEnterPtr;
	uint8_t* v8IsolateExitPtr;

	UNWRAP(v8IsolateEnterPtr, g_pGameConfig->GetAddress("v8::Isolate::Enter"));
	UNWRAP(v8IsolateExitPtr, g_pGameConfig->GetAddress("v8::Isolate::Exit"));

#if PLATFORM_WINDOWS
	const uint8_t fix = 0;
#else
	const uint8_t fix = 6; // skip plt staff
#endif

	CHECK(g_HookManager.AddHookDetourFunc<v8IsolateFn>("v8::Isolate::Enter", reinterpret_cast<uintptr_t>(v8IsolateEnterPtr + fix), Hook_IsolateEnter, {Pre}));
	CHECK(g_HookManager.AddHookDetourFunc<v8IsolateFn>("v8::Isolate::Exit", reinterpret_cast<uintptr_t>(v8IsolateExitPtr + fix), Hook_IsolateExit, {Post}));

	using SetModuleResolverFn = void(*)(v8::Module::ResolveModuleCallback);
	if (auto resolve = ModuleLookup::FindSymbolAs<SetModuleResolverFn>(S2SDK_LIBRARY_PREFIX "plugify-module-v8" S2SDK_LIBRARY_SUFFIX, "SetModuleResolver")) {
		resolve(addresses::CSScript_ResolveModule);
	}
#endif
#endif

#if PLATFORM_WINDOWS
	using PreloadLibrary = void(*)(void*);
	CHECK(g_HookManager.AddHookDetourFunc<PreloadLibrary>("PreloadLibrary", Hook_PreloadLibrary, {Pre}));
#endif

	return {};
}

Result<void> ServerStartup() {
	using enum polyhook::CallbackType;

	g_pNetworkGameServer = g_pNetworkServerService->GetIGameServer();
	if (g_pNetworkGameServer != nullptr) {
		gpGlobals = g_pNetworkGameServer->GetGlobals();
		// The engine allocates a new server on every startup, possibly at the same address, so hook the class vtable instead of the object
		void* pNetworkGameServer = *reinterpret_cast<void**>(g_pNetworkGameServer);
		CHECK(g_HookManager.AddHookVFuncFunc(STR(CNetworkGameServerBase::ActivateServer), &CNetworkGameServerBase::ActivateServer, pNetworkGameServer, Hook_ActivateServer, {Post}));
		CHECK(g_HookManager.AddHookVFuncFunc(STR(CNetworkGameServerBase::SpawnServer), &CNetworkGameServerBase::SpawnServer, pNetworkGameServer, Hook_SpawnServer, {Post}));
		CHECK(g_HookManager.AddHookVFuncFunc(STR(CNetworkGameServerBase::ConnectClient), &CNetworkGameServerBase::ConnectClient, pNetworkGameServer, Hook_ConnectClient, {Pre}));
	}

	g_pGameEntitySystem = GameEntitySystem();
	if (g_pGameEntitySystem != nullptr) {
		g_pEntityNetworkSerializerInfo = g_pGameEntitySystem->FindClassByName("CBaseEntity")->m_pNetworkSerializerInfo->m_pDatabase;
	}

#if defined (CS2)
	g_MultiAddonManager.OnStartupServer();
#endif

	RegisterEventListeners();

	return {};
}

plg::PluginResult Source2SDK::OnPluginStart() {
	plg::print(LS_DETAILED, "[OnPluginStart] - Source2SDK!\n");

	{
		auto name = GetName();
		auto result = globals::Initialize({
		   { "base", GetLocation() + "/" + name + "." },
		   { "configs", plg::GetConfigsDir() + "/" + name + "/" + name + "." },
		   { "data", plg::GetDataDir() + "/" + name + "/" + name + "." },
	   });
		if (!result) {
			return plg::PluginResult{ result.error() };
		}
	}

#if defined (CS2)
	g_MultiAddonManager.OnPluginStart();
#endif

	{
		auto result = SetupHooks();
		if (!result) {
			return plg::PluginResult{ result.error() };
		}
	}

	{
		auto result = ServerStartup();
		if (!result) {
			return plg::PluginResult{ result.error() };
		}
	}

	const char* map = gpGlobals ? gpGlobals->mapname.ToCStr() : nullptr;
	bool lateLoad = map && *map;

#if defined (CS2)
	if (lateLoad) {
		g_MultiAddonManager.RestoreCurrentWorkshopMap(map);
	}
#endif

	if (g_pEngineServer->IsDedicatedServer() && SteamGameServer()) {
		OnSteamAPIActivated(false);
	}

	if (lateLoad) {
		plg::print(LS_MESSAGE, "Plugin loaded in the middle of a map, reloading map {}\n", map);
#if defined (CS2)
		g_MultiAddonManager.ReloadMap();
#else
		g_pEngineServer->ServerCommand(std::format("changelevel {}", map).c_str());
#endif
	}

	return{};
}

plg::PluginResult Source2SDK::OnPluginEnd() {
#if defined (CS2)
	inventory::Shutdown();
#endif
	g_HookManager.UnhookAll();
	g_PlayerManager.OnSteamAPIDeactivated();
#if defined (CS2)
	g_MultiAddonManager.OnPluginEnd();
#endif
	UnregisterEventListeners();
	g_pGameEventManager->RemoveListener(&g_EventManager);
	globals::Terminate();

	plg::print(LS_DETAILED, "[OnPluginEnd] = Source2SDK!\n");

	return {};
}
