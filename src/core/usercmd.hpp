#pragma once

// The SDK user command and move data clash with the s2sdk entity headers (CInButtonState),
// so only the movement export unit includes them and the hooks reach them through here.

class CUserCmd;
class CMoveData;

namespace usercmd {
	// The game passes the commands of a tick as one array.
	plg::vector<CUserCmd*> FromArray(CUserCmd* cmds, int count);
}// namespace usercmd
