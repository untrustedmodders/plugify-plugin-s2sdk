#pragma once

// Virtual slots of game classes, taken from the sourcesdk *VTable classes
// (game/server, game/shared) instead of gamedata offsets.
//
// X(name, sdk class, method): the member pointer is built in vtable_slots_sdk.cpp,
// the slot index is resolved by polyhook in vtable_slots.cpp.
#define S2SDK_VTABLE_SLOTS(X) \
	X(CBaseEntity_CollisionRulesChanged, CBaseEntityVTable, CollisionRulesChanged) \
	X(CBaseEntity_IsWeapon, CBaseEntityVTable, IsWeapon) \
	X(CBaseEntity_Teleport, CBaseEntityVTable, Teleport) \
	X(CBasePlayerPawn_PostThink, CBasePlayerPawnVTable<>, PostThink) \
	X(CCSPlayerPawn_RoundRespawn, CCSPlayerPawnBaseVTable<>, RoundRespawn) \
	X(CCSPlayerController_ChangeTeam, CCSPlayerControllerVTable<>, ChangeTeam) \
	X(CCSPlayerController_Respawn, CCSPlayerControllerVTable<>, Respawn) \
	X(CCSGameRules_GoToIntermission, CCSGameRulesVTable<>, GoToIntermission) \
	X(CCSPlayer_ItemServices_GiveNamedItem, CCSPlayer_ItemServicesVTable<>, GiveNamedItem) \
	X(CCSPlayer_ItemServices_RemoveAllItems, CCSPlayer_ItemServicesVTable<>, RemoveAllItems) \
	X(CCSPlayer_MovementServices_ProcessMovement, CCSPlayer_MovementServicesVTable<>, ProcessMovement) \
	X(CCSPlayer_WeaponServices_SetActiveWeapon, CCSPlayer_WeaponServicesVTable<>, SetActiveWeapon) \
	X(CCSPlayer_WeaponServices_CanUse, CCSPlayer_WeaponServicesVTable<>, CanUse) \
	X(CCSPlayer_WeaponServices_DropWeapon, CCSPlayer_WeaponServicesVTable<>, DropWeapon) \
	X(CCSPlayer_WeaponServices_BumpWeapon, CCSPlayer_WeaponServicesVTable<>, BumpWeapon) \
	X(CCSPlayer_WeaponServices_SelectItem, CCSPlayer_WeaponServicesVTable<>, SelectItem) \
	X(CCSWeaponBase_Reload, CCSWeaponBaseVTable<>, Reload) \
	X(CPlayer_ObserverServices_SetObserverTarget, CPlayer_ObserverServicesVTable<>, SetObserverTarget) \
	X(CPlayer_ObserverServices_SetObserverMode, CPlayer_ObserverServicesVTable<>, SetObserverMode)

namespace vtable_slots {
	namespace detail {
		// First word of the sdk member pointer (what polyhook::GetVirtualIndex decodes).
#define S2SDK_VTABLE_SLOT_RAW(name, cls, method) void* name();
		S2SDK_VTABLE_SLOTS(S2SDK_VTABLE_SLOT_RAW)
		void* CBasePlayerPawn_CommitSuicide();
#undef S2SDK_VTABLE_SLOT_RAW
	}

#define S2SDK_VTABLE_SLOT_INDEX(name, cls, method) int name();
	S2SDK_VTABLE_SLOTS(S2SDK_VTABLE_SLOT_INDEX)
	// void CommitSuicide(bool bExplode, bool bForce), the overload without a force vector
	int CBasePlayerPawn_CommitSuicide();
#undef S2SDK_VTABLE_SLOT_INDEX
} // namespace vtable_slots
