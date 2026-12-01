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

#include "cbaseentity.h"

#include <entity2/entityio.h>

// math_counter (CS2Fixes cs2_sdk/entity/cmathcounter.h)
class CMathCounter : public CBaseEntity {
public:
	DECLARE_SCHEMA_CLASS(CMathCounter);

	SCHEMA_FIELD(float, m_flMin)
	SCHEMA_FIELD(float, m_flMax)
	SCHEMA_FIELD(bool, m_bHitMin)
	SCHEMA_FIELD(bool, m_bHitMax)
	SCHEMA_FIELD(bool, m_bDisabled)
	// The current value lives in the output: CEntityOutputTemplate< float32 >::m_Value (sourcesdk entity2/entityio.h)
	SCHEMA_FIELD_POINTER(CEntityOutputTemplate<float>, m_OutValue)

	float GetCounterValue() { return m_OutValue->Get(); }
};
