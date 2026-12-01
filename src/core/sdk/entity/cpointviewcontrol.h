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

// point_viewcontrol: the spawn flags and the field reuse of CS2Fixes cs2_sdk/entity/cpointviewcontrol.h
class CPointViewControl : public CBaseEntity {
public:
	DECLARE_SCHEMA_CLASS(CPointViewControl);

	static constexpr int SF_POINT_VIEWCONTROL_FROZEN = 1 << 5;
	static constexpr int SF_POINT_VIEWCONTROL_FOV = 1 << 6;
	static constexpr int SF_POINT_VIEWCONTROL_DISARM = 1 << 7;
};
