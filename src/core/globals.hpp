#pragma once

#include <playerslot.h>
#include <steam_api.h>
#include <tier0/platform.h>
#include <tier0/utlstring.h>
#include <v8.h>
#include <variant.h>

constexpr auto MaxPlayers = 64;
constexpr auto MaxEdicts = 32768;

class CAppSystemDict;
class CTier2Application;
class IAppSystem;
class IGameEventSystem;
class IGameEventManager2;
class CNetworkGameServerBase;
class CGlobalVars;
class CGameEntitySystem;
class CNetworkSerializerCodeGenDatabase;
class IGameEventListener2;
class IEconItemSystem;
class CCSInventoryManager;
class IScriptVM;
class CEntitySystem;

class CEntityInstance;
class CBasePlayerController;
class CBaseEntity;
class CHostStateMgr;
struct CHostStateRequest;
class CGameRules;
class CTeam;
enum class CSTeam;
#if defined(CS2)
class CCSGameRules;
class CCSGameRulesProxy;
using CBaseGameRules = CCSGameRules;
using CBaseGameRulesProxy = CCSGameRulesProxy;
#elif defined(DEADLOCK)
class CCitadelGameRules;
class CCitadelGameRulesProxy;
using CBaseGameRules = CCitadelGameRules;
using CBaseGameRulesProxy = CCitadelGameRulesProxy;
#endif

inline IGameEventSystem* g_pGameEventSystem = nullptr;
inline IGameEventManager2* g_pGameEventManager = nullptr;
inline CUtlVector<void*>* g_pScripts = nullptr;
inline IEconItemSystem** g_ppItemSystem = nullptr;
inline CCSInventoryManager* g_pInventoryManager = nullptr;
inline CNetworkGameServerBase* g_pNetworkGameServer = nullptr;
inline CGlobalVars* gpGlobals = nullptr;
inline CGameEntitySystem* g_pGameEntitySystem = nullptr;
inline CNetworkSerializerCodeGenDatabase* g_pEntityNetworkSerializerInfo = nullptr;
inline CBaseGameRules* g_pGameRules = nullptr;
inline CBaseGameRulesProxy* g_pGameRulesProxy = nullptr;
inline CBaseEntity* g_pPointScript = nullptr;
inline IScriptVM* g_pScriptVM = nullptr;
inline plg::flat_map<CSTeam, CTeam*> g_TeamManagers;
inline ISteamUGC* g_pSteamUGC = nullptr;
inline ISteamGameServer* g_pSteam = nullptr;
inline plg::flat_hash_set<plg::string> g_Precached;

class CoreConfig;
class GameConfig;

extern CoreConfig* g_pCoreConfig;
extern GameConfig* g_pGameConfig;

namespace globals {
	Result<void> Initialize(plg::flat_map<plg::string, plg::string> paths);
	void Terminate();
}// namespace globals

class CPlayer_WeaponServices;
class IEntityFindFilter;
class IRecipientFilter;
struct EmitSound_t;
struct StartSoundEventInfo;
class CEntityKeyValues;
class CBaseModelEntity;
class CTakeDamageInfo;
class INetworkStringTable;
class CBasePlayerPawn;
class CBasePlayerWeapon;
class CServerSideClient;
class CServerSideClientBase;
class CNetMessage;
class CCSWeaponBaseVData;
class CCLCMsg_RespondCvarValue_t;
class CCSPlayer_ItemServices;
class CEconItemView;
class CPlayer_ObserverServices;
class CAttributeList;

namespace addresses {
	inline IGameEventListener2* (*GetLegacyGameEventListener)(CPlayerSlot slot);

	inline void (*CBasePlayerController_SetPawn)(CBasePlayerController* controller, CBasePlayerPawn* pawn, bool, bool, bool);

	inline CEntityInstance* (*CreateEntityByName)(const char* className, int forceEdictIndex);

	inline void (*DispatchSpawn)(CEntityInstance* entity, CEntityKeyValues* entityKeyValues);

	inline void (*CEntityInstance_AcceptInput)(CEntityInstance* self, const char* inputName, CEntityInstance* activator, CEntityInstance* caller, variant_t* value, int outputID, void*);

	inline StartSoundEventInfo (FASTCALL* CBaseEntity_EmitSoundFilter)(IRecipientFilter& filter, CEntityIndex ent, const EmitSound_t& params);

	inline void (*CBaseEntity_SetMoveType)(CBaseEntity* self, MoveType_t moveType, MoveCollide_t moveCollide);

	// cs go

	inline void (*CCSPlayer_WeaponServices_RemoveItem)(CPlayer_WeaponServices* player, CBasePlayerWeapon* weapon);

	inline void (*CCSPlayerController_SwitchTeam)(CBasePlayerController* controller, CSTeam team);

	inline void (*CGameRules_TerminateRound)(CGameRules* gameRules, float delay, unsigned int reason, int64 a4);

	inline CCSWeaponBaseVData* (*GetCSWeaponDataFromKey)(int, const char*);

	inline CBaseEntity* (*CCSPlayer_ItemServices_GiveNamedItem)(CCSPlayer_ItemServices* services, const char* name, int subType, const CEconItemView* item, bool force, const Vector* origin);

	inline v8::MaybeLocal<v8::Module> (*CSScript_ResolveModule)(v8::Local<v8::Context> context, v8::Local<v8::String> specifier, v8::Local<v8::FixedArray> import_assertions, v8::Local<v8::Module> referrer);

	// Optional: loaded without failing the plugin, the exports check them before the call

	inline void (*CCSPlayer_WeaponServices_Weapon_Equip)(CPlayer_WeaponServices* services, CBasePlayerWeapon* weapon);

	// HSequence CBaseAnimGraph::LookupSequence(this, name): the sequence, then the activity of that name, -1 if none
	inline int (*CBaseAnimGraph_LookupSequence)(CEntityInstance* entity, const char* name);

}// namespace addresses

namespace entities {
	CEntityInstance* CreateEntityByName(const char* className);
	CEntityInstance* FindEntityByName(CEntityInstance* startEntity, const char* name);
	CEntityInstance* FindEntityByClassName(CEntityInstance* startEntity, const char* name);
	CEntityInstance* FindEntityByName(CEntityInstance* startEntity, const char* name);
	CEntityInstance* FindByNameNearest(const char* name, const Vector& origin, float maxRadius);
	CEntityInstance* FindByNameWithin(CEntityInstance* startEntity, const char* name, const Vector& origin, float maxRadius);
	CEntityInstance* FindEntityByClassName(CEntityInstance* startEntity, const char* name);
	CEntityInstance* FindEntityByClassNameNearest(const char* name, const Vector& origin, float maxRadius);
	CEntityInstance* FindEntityByClassNameWithin(CEntityInstance* startEntity, const char* name, const Vector& origin, float maxRadius);
	CEntityInstance* FindByModel(CEntityInstance* startEntity, const char* name);
	CEntityInstance* FindByModel(CEntityInstance* startEntity, const char* name, const Vector& origin, float maxRadius);
	CEntityInstance* FindByTarget(CEntityInstance* startEntity, const char* name);
	CEntityInstance* FindInSphere(CEntityInstance* startEntity, const Vector& origin, float maxRadius);
}// namespace entities

inline Color NewColor(const plg::vec4& color) {
	return Color(static_cast<uint8>(color.x), static_cast<uint8>(color.y), static_cast<uint8>(color.z), static_cast<uint8>(color.w));
}

inline Color NewColor(const plg::vec3& color) {
	return Color(static_cast<uint8>(color.x), static_cast<uint8>(color.y), static_cast<uint8>(color.z), 255);
}

inline std::string NewStr(std::string_view str) {
	if (str.empty()) {
		std::string s(1, '\0');
		// clear() calls _M_mutate in place; since refcount==1
		// (unshared), it does NOT revert to _S_empty_rep
		s.clear();
		return s;
	}
	return std::string(str);
}