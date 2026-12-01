/**
 * =============================================================================
 * s2sdk
 * Copyright (C) 2023-2025 untrustedmodders
 * =============================================================================
 *
 * This program is free software; you can redistribute it and/or modify it under
 * the terms of the GNU General Public License, version 3.0, as published by the
 * Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more
 * details.
 *
 * You should have received a copy of the GNU General Public License along with
 * this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#include "ehandle.h"
#include <platform.h>
#include <tier0/utlleanvector.h>

#include <cstddef>

enum DamageTypes_t : uint32_t {
	DMG_GENERIC = 0x0,
	DMG_CRUSH = 0x1,
	DMG_BULLET = 0x2,
	DMG_SLASH = 0x4,
	DMG_BURN = 0x8,
	DMG_VEHICLE = 0x10,
	DMG_FALL = 0x20,
	DMG_BLAST = 0x40,
	DMG_CLUB = 0x80,
	DMG_SHOCK = 0x100,
	DMG_SONIC = 0x200,
	DMG_ENERGYBEAM = 0x400,
	DMG_DROWN = 0x4000,
	DMG_POISON = 0x8000,
	DMG_RADIATION = 0x10000,
	DMG_DROWNRECOVER = 0x20000,
	DMG_ACID = 0x40000,
	DMG_PHYSGUN = 0x100000,
	DMG_DISSOLVE = 0x200000,
	DMG_BLAST_SURFACE = 0x400000,
	DMG_BUCKSHOT = 0x1000000,
	DMG_LASTGENERICFLAG = 0x1000000,
	DMG_HEADSHOT = 0x2000000,
	DMG_DANGERZONE = 0x4000000,
};

enum TakeDamageFlags_t : uint32_t {
	DFLAG_NONE = 0x0,
	DFLAG_SUPPRESS_HEALTH_CHANGES = 0x1,
	DFLAG_SUPPRESS_PHYSICS_FORCE = 0x2,
	DFLAG_SUPPRESS_EFFECTS = 0x4,
	DFLAG_PREVENT_DEATH = 0x8,
	DFLAG_FORCE_DEATH = 0x10,
	DFLAG_ALWAYS_GIB = 0x20,
	DFLAG_NEVER_GIB = 0x40,
	DFLAG_REMOVE_NO_RAGDOLL = 0x80,
	DFLAG_SUPPRESS_DAMAGE_MODIFICATION = 0x100,
	DFLAG_ALWAYS_FIRE_DAMAGE_EVENTS = 0x200,
	DFLAG_RADIUS_DMG = 0x400,
	DMG_LASTDFLAG = 0x400,
	DFLAG_IGNORE_ARMOR = 0x800,
};

// No idea what this is meant to have, but OnTakeDamage_Alive expects this and we only care about pInfo
struct CTakeDamageInfoContainer {
	CTakeDamageInfo* info;
};

class CTakeDamage {
public:
	DECLARE_VSCRIPT_CLASS2(CTakeDamage)

	using handle = HSCRIPT;
	VSCRIPT_GLOBAL_FUNCTION(CreateDamageInfo, handle, handle, handle, Vector, Vector, float, int)
	VSCRIPT_GLOBAL_FUNCTION(DestroyDamageInfo, void, handle);
};

// Who caused the damage, filled by the game from m_hAttacker (CS2Fixes cs2_sdk/entity/ctakedamageinfo.h)
struct AttackerInfo_t {
	bool m_bNeedInit;
	bool m_bIsPawn;
	bool m_bIsWorld;
	CHandle<CBaseEntity> m_hAttackerPawn;
	int32_t m_nAttackerPlayerSlot;
	int m_iTeamChecked;
	int m_nTeam;
};
static_assert(sizeof(AttackerInfo_t) == 20);

class CGameTrace;

// Layout of CS2Fixes, checked against the schema of libserver 30.11.2026: every field the schema
// lists sits where the static_asserts below say (m_vecDamageForce 8 ... m_bInTakeDamageFlow 272).
// m_hScriptInstance and m_AttackerInfo are not in the schema.
class CTakeDamageInfo {
private:
	[[maybe_unused]] int (**_vptr_CTakeDamageInfo)(...);

public:
	Vector m_vecDamageForce;
	Vector m_vecDamagePosition;
	Vector m_vecReportedPosition;
	Vector m_vecDamageDirection;
	CHandle<CBaseEntity> m_hInflictor;
	CHandle<CBaseEntity> m_hAttacker;
	CHandle<CBaseEntity> m_hAbility;
	float m_flDamage;
	float m_flTotalledDamage;
	DamageTypes_t m_bitsDamageType;
	int32_t m_iDamageCustom;
	uint8_t m_iAmmoType;

private:
	[[maybe_unused]] uint8_t __pad0055[0xb];

public:
	float m_flOriginalDamage;
	bool m_bShouldBleed;
	bool m_bShouldSpark;

private:
	[[maybe_unused]] uint8_t __pad0066[0x2];

public:
	CGameTrace* m_pTrace;
	TakeDamageFlags_t m_nDamageFlags;

private:
	[[maybe_unused]] uint32_t __pad0074;

public:
	int32_t m_iHitGroupId;
	int32_t m_nNumObjectsPenetrated;
	float m_flFriendlyFireDamageReductionRatio;
	bool m_bStoppedBullet;

private:
	[[maybe_unused]] uint8_t __pad0085[0x5b];

public:
	HSCRIPT m_hScriptInstance;
	AttackerInfo_t m_AttackerInfo;

private:
	[[maybe_unused]] uint32_t __pad00fc;

public:
	// CUtlLeanVector< DestructiblePartDamageRequest_t >, owned by the engine
	CUtlLeanVector< int > m_DestructibleHitGroupRequests;
	bool m_bInTakeDamageFlow;

private:
	[[maybe_unused]] uint8_t __pad0111[0x7];
};

static_assert(offsetof(CTakeDamageInfo, m_vecDamageForce) == 8);
static_assert(offsetof(CTakeDamageInfo, m_hInflictor) == 56);
static_assert(offsetof(CTakeDamageInfo, m_flDamage) == 68);
static_assert(offsetof(CTakeDamageInfo, m_iAmmoType) == 84);
static_assert(offsetof(CTakeDamageInfo, m_flOriginalDamage) == 96);
static_assert(offsetof(CTakeDamageInfo, m_pTrace) == 104);
static_assert(offsetof(CTakeDamageInfo, m_nDamageFlags) == 112);
static_assert(offsetof(CTakeDamageInfo, m_iHitGroupId) == 120);
static_assert(offsetof(CTakeDamageInfo, m_bStoppedBullet) == 132);
static_assert(offsetof(CTakeDamageInfo, m_hScriptInstance) == 224);
static_assert(offsetof(CTakeDamageInfo, m_AttackerInfo) == 232);
static_assert(offsetof(CTakeDamageInfo, m_DestructibleHitGroupRequests) == 256);
static_assert(offsetof(CTakeDamageInfo, m_bInTakeDamageFlow) == 272);
static_assert(sizeof(CTakeDamageInfo) == 280);
