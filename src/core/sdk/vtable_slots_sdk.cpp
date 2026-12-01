// Built as C++17 without the precompiled header (see CMakeLists.txt):
// game/server/ai_speech.h, pulled in by cs_player_pawn_base.h, names parameters
// "concept", which is a keyword since C++20.

#include "vtable_slots.hpp"

#include <cstring>

#include <baseentity.h>
#include <baseplayerpawn.h>
#include <cstrike15/cs_gamerules.h>
#include <cstrike15/cs_player_controller.h>
#include <cstrike15/cs_player_itemservices.h>
#include <cstrike15/cs_player_movementservices.h>
#include <cstrike15/cs_player_pawn_base.h>
#include <cstrike15/cs_player_weaponservices.h>
#include <cstrike15/weapon_csbase.h>
#include <player_observerservices.h>

namespace {
	template<typename Func>
	void* FirstWord(Func func) {
		void* raw;
		std::memcpy(&raw, &func, sizeof(raw));
		return raw;
	}
}

namespace vtable_slots::detail {
#define S2SDK_VTABLE_SLOT_RAW(name, cls, method) \
	void* name() { return FirstWord(&cls::method); }
	S2SDK_VTABLE_SLOTS(S2SDK_VTABLE_SLOT_RAW)
#undef S2SDK_VTABLE_SLOT_RAW

	void* CBasePlayerPawn_CommitSuicide() {
		return FirstWord(static_cast<void (CBasePlayerPawnVTable<>::*)(bool, bool)>(&CBasePlayerPawnVTable<>::CommitSuicide));
	}
} // namespace vtable_slots::detail
