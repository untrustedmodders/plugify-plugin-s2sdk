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

#include "cbasetoggle.h"

#include <entity2/entityio.h>

// func_button and its relatives (CS2Fixes cs2_sdk/entity/cbasebutton.h)
class CBaseButton : public CBaseToggle {
public:
	DECLARE_SCHEMA_CLASS(CBaseButton);

	SCHEMA_FIELD(bool, m_bLocked)
	SCHEMA_FIELD(bool, m_bDisabled)
	SCHEMA_FIELD_POINTER(CEntityIOOutput, m_OnPressed)
};
