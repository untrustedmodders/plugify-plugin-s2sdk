#include "vtable_slots.hpp"

#include <polyhook/polyhook.hpp>

namespace vtable_slots {
#define S2SDK_VTABLE_SLOT_INDEX(name, cls, method) \
	int name() { \
		static const int index = polyhook::GetVirtualIndex(detail::name()); \
		return index; \
	}
	S2SDK_VTABLE_SLOTS(S2SDK_VTABLE_SLOT_INDEX)
	S2SDK_VTABLE_SLOT_INDEX(CBasePlayerPawn_CommitSuicide, , )
#undef S2SDK_VTABLE_SLOT_INDEX
} // namespace vtable_slots
