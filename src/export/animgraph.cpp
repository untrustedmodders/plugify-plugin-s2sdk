// Only SDK headers here: its animation classes clash with the s2sdk entity headers.
#include <animgraphcontroller.h>
#include <animlib/graph/animgraph_instance.h>
#include <baseanimgraph.h>
#include <entity2/entitysystem.h>
#include <mathlib/mathlib.h>
#include <mathlib/transform.h>
#include <shareddefs.h>

#include <core/globals.hpp>
#include <core/sdk/schema.hpp>

namespace {
	bool IsDerivedFrom(CEntityInstance* entity, std::string_view className) {
		for (auto* cls = entity->Schema_DynamicBinding().Get(); cls; cls = cls->GetParent()) {
			if (cls->m_pszName == className)
				return true;
		}
		return false;
	}

	CEntityInstance* GetAnimGraphEntity(int entityHandle) {
		auto* entitySystem = GameEntitySystem();
		if (!entitySystem)
			return nullptr;

		auto* entity = entitySystem->GetEntityInstance(CEntityHandle(static_cast<uint32>(entityHandle)));
		if (!entity || !IsDerivedFrom(entity, "CBaseAnimGraph")) {
			plg::print(LS_WARNING, "Cannot execute animation function on invalid or not animated entity: {}\n", entityHandle);
			return nullptr;
		}

		return entity;
	}

	// The animation controller is embedded in the body component of every CBaseAnimGraph
	CBaseAnimGraphController* GetController(CEntityInstance* entity) {
		static const auto body = schema::FindOffset("CBaseEntity", "m_CBodyComponent");
		static const auto controller = schema::FindOffset("CBodyComponentBaseAnimGraph", "m_animationController");
		if (!entity || !body || !controller)
			return nullptr;

		auto* component = *reinterpret_cast<uint8**>(reinterpret_cast<uint8*>(entity) + body.offset);
		if (!component)
			return nullptr;

		return reinterpret_cast<CBaseAnimGraphController*>(component + controller.offset);
	}

	CBaseAnimGraphController* GetController(int entityHandle) {
		return GetController(GetAnimGraphEntity(entityHandle));
	}

	// A schema field of the animation controller
	template<typename T>
	T* ControllerField(CBaseAnimGraphController* controller, const SchemaKey& key) {
		if (!controller || !key)
			return nullptr;
		return reinterpret_cast<T*>(reinterpret_cast<uint8*>(controller) + key.offset);
	}

	// Writes a networked field of the controller and marks it changed the way the game does: the
	// controller passes the change to the body component, which passes it to the entity
	template<typename T>
	bool SetControllerField(CBaseAnimGraphController* controller, const SchemaKey& key, T value) {
		T* field = ControllerField<T>(controller, key);
		if (!field)
			return false;
		if (*field != value) {
			controller->NetworkStateChanged(NetworkStateChanged_t(static_cast<uint32>(key.offset)));
			*field = value;
		}
		return true;
	}

	const SchemaKey& SeqStartTimeKey() {
		static const auto key = schema::FindOffset("CBaseAnimGraphController", "m_flSeqStartTime");
		return key;
	}

	const SchemaKey& SeqFixedCycleKey() {
		static const auto key = schema::FindOffset("CBaseAnimGraphController", "m_flSeqFixedCycle");
		return key;
	}

	const SchemaKey& AnimLoopModeKey() {
		static const auto key = schema::FindOffset("CBaseAnimGraphController", "m_nAnimLoopMode");
		return key;
	}

	// The cycles per second of the current sequence, cached by the controller (not in the schema;
	// it follows m_flPlaybackRate, the distance between them comes from the SDK layout)
	float CachedCycleRate(CBaseAnimGraphController* controller) {
		static const auto playbackRate = schema::FindOffset("CBaseAnimGraphController", "m_flPlaybackRate");
		static constexpr ptrdiff_t delta = offsetof(CBaseAnimGraphController, m_flCachedSequenceCycleRate) - offsetof(CBaseAnimGraphController, m_flPlaybackRate);
		static_assert(delta == sizeof(CNetworkedQuantizedFloat));
		if (!playbackRate)
			return 0.0f;
		return *reinterpret_cast<float*>(reinterpret_cast<uint8*>(controller) + playbackRate.offset + delta);
	}

	// The time the controller advances the sequence to: the tick of its last update, not earlier
	// than the start of the sequence
	float AnimTime(CBaseAnimGraphController* controller) {
		static const auto prevTick = schema::FindOffset("CBaseAnimGraphController", "m_nPrevAnimUpdateTick");
		float time = 0.0f;
		if (auto* tick = ControllerField<int32>(controller, prevTick))
			time = static_cast<float>(*tick) * TICK_INTERVAL;
		if (controller->GetAnimationAlgorithm() == AnimationAlgorithm_t::eSequence) {
			if (auto* start = ControllerField<float>(controller, SeqStartTimeKey()); start && *start > time)
				time = *start;
		}
		return time;
	}

	// The graph instance exists only while the entity runs an AnimGraph2 graph
	CNmGraphInstance* GetGraphInstance(int entityHandle) {
		static const auto instance = schema::FindOffset("CBaseAnimGraphController", "m_pGraphInstanceAG2");
		auto* controller = GetController(entityHandle);
		if (!controller || !instance)
			return nullptr;

		auto& pointer = *reinterpret_cast<CAnimGraph2InstancePtr*>(reinterpret_cast<uint8*>(controller) + instance.offset);
		return pointer.Get();
	}

	// Finds a control parameter by name. Global symbols compare case-insensitively; compared as
	// text, so an unknown name does not create a symbol (tier0 exports no plain lookup the game uses)
	int16 FindParameter(CNmGraphInstance* graph, const plg::string& name) {
		if (!graph)
			return -1;

		int count = graph->GetNumControlParameters();
		for (int16 i = 0; i < count; ++i) {
			std::string_view id = graph->GetControlParameterID(i).String();
			if (id.size() == name.size() && std::equal(id.begin(), id.end(), name.begin(), [](char a, char b) {
				return std::tolower(static_cast<unsigned char>(a)) == std::tolower(static_cast<unsigned char>(b));
			})) {
				return i;
			}
		}
		return -1;
	}

	template<typename T>
	bool SetParameter(int entityHandle, const plg::string& name, const T& value) {
		auto* graph = GetGraphInstance(entityHandle);
		int16 index = FindParameter(graph, name);
		return index != -1 && graph->SetControlParameterValue(index, value);
	}

	template<typename T>
	bool GetParameter(int entityHandle, const plg::string& name, T& value) {
		auto* graph = GetGraphInstance(entityHandle);
		int16 index = FindParameter(graph, name);
		return index != -1 && graph->GetControlParameterValue(index, value);
	}

	void TransformToVectors(const CTransform& transform, plg::vec3& position, plg::vec3& angles) {
		QAngle qangles;
		QuaternionAngles(transform.m_orientation, qangles);
		position = {transform.m_vPosition.x, transform.m_vPosition.y, transform.m_vPosition.z};
		angles = std::bit_cast<plg::vec3>(qangles);
	}
}// namespace

PLUGIFY_WARN_PUSH()

PLUGIFY_LINKAGE()

/**
 * @brief Finds a sequence of the entity's model by name.
 *
 * Looks the name up as a sequence, then as an activity.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the sequence or activity.
 * @return The sequence index, or -1 if the model has no such sequence or the entity is invalid.
 */
extern "C" PLUGIN_API int LookupEntitySequence(int entityHandle, const plg::string& name) {
	if (!addresses::CBaseAnimGraph_LookupSequence) return -1;
	auto* entity = GetAnimGraphEntity(entityHandle);
	if (!entity) return -1;
	return addresses::CBaseAnimGraph_LookupSequence(entity, name.c_str());
}

/**
 * @brief Retrieves the sequence an entity plays.
 *
 * @param entityHandle The handle of the animated entity.
 * @return The sequence index, or -1 if the entity plays no sequence or is invalid.
 */
extern "C" PLUGIN_API int GetEntitySequence(int entityHandle) {
	auto* controller = GetController(entityHandle);
	if (!controller) return -1;
	return controller->GetSequence().m_Value;
}

/**
 * @brief Makes an entity play a sequence from its start.
 *
 * The entity must animate by sequences (GetEntityAnimationAlgorithm returns Sequence), e.g. a
 * prop_dynamic without its animation graph; a graph overrides the sequence.
 *
 * @param entityHandle The handle of the animated entity.
 * @param sequence The sequence index, e.g. from LookupEntitySequence.
 * @param loopMode Whether the sequence loops.
 * @return True if the sequence was set, false if the entity or the sequence is invalid.
 */
extern "C" PLUGIN_API bool SetEntitySequence(int entityHandle, int sequence, AnimLoopMode_t loopMode) {
	auto* controller = GetController(entityHandle);
	if (!controller || sequence < 0) return false;
	controller->SetSequence(HSequence{sequence}, loopMode, 0);
	return true;
}

/**
 * @brief Makes an entity play a sequence found by name, from its start.
 *
 * Unlike the SetAnimation input, it reports a missing sequence instead of printing an error.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the sequence or activity.
 * @param loopMode Whether the sequence loops.
 * @return True if the sequence was found and set.
 */
extern "C" PLUGIN_API bool PlayEntitySequence(int entityHandle, const plg::string& name, AnimLoopMode_t loopMode) {
	int sequence = LookupEntitySequence(entityHandle, name);
	return sequence >= 0 && SetEntitySequence(entityHandle, sequence, loopMode);
}

/**
 * @brief Retrieves the duration of a sequence of the entity's model at the normal playback rate.
 *
 * @param entityHandle The handle of the animated entity.
 * @param sequence The sequence index.
 * @return The duration in seconds, or 0 if the entity or the sequence is invalid.
 */
extern "C" PLUGIN_API float GetEntitySequenceDuration(int entityHandle, int sequence) {
	auto* controller = GetController(entityHandle);
	if (!controller || sequence < 0) return 0.0f;
	return controller->SequenceDuration(HSequence{sequence});
}

/**
 * @brief Retrieves the bounds of the sequence an entity plays, relative to the entity.
 *
 * @param entityHandle The handle of the animated entity.
 * @param mins Receives the minimum corner.
 * @param maxs Receives the maximum corner.
 * @return True if the bounds were retrieved, false if the entity is invalid.
 */
extern "C" PLUGIN_API bool GetEntitySequenceBounds(int entityHandle, plg::vec3& mins, plg::vec3& maxs) {
	auto* controller = GetController(entityHandle);
	if (!controller) return false;
	Vector vMins(0.0f, 0.0f, 0.0f), vMaxs(0.0f, 0.0f, 0.0f);
	controller->GetSequenceBounds(&vMins, &vMaxs);
	mins = std::bit_cast<plg::vec3>(vMins);
	maxs = std::bit_cast<plg::vec3>(vMaxs);
	return true;
}

/**
 * @brief Checks whether the sequence an entity plays has finished.
 *
 * A looping sequence never finishes.
 *
 * @param entityHandle The handle of the animated entity.
 * @return True if the sequence finished, false while it plays or if the entity is invalid.
 */
extern "C" PLUGIN_API bool IsEntitySequenceFinished(int entityHandle) {
	auto* controller = GetController(entityHandle);
	if (!controller) return false;
	return controller->IsSequenceFinished();
}

/**
 * @brief Retrieves whether the sequence an entity plays loops.
 *
 * @param entityHandle The handle of the animated entity.
 * @return The loop mode, or Invalid if the entity is invalid.
 */
extern "C" PLUGIN_API AnimLoopMode_t GetEntityAnimLoopMode(int entityHandle) {
	auto* controller = GetController(entityHandle);
	if (!controller) return ANIM_LOOP_MODE_INVALID;
	return controller->GetAnimLoopMode();
}

/**
 * @brief Changes whether the sequence an entity plays loops, without restarting it.
 *
 * @param entityHandle The handle of the animated entity.
 * @param loopMode The new loop mode.
 * @return True if the loop mode was set, false if the entity or the mode is invalid.
 */
extern "C" PLUGIN_API bool SetEntityAnimLoopMode(int entityHandle, AnimLoopMode_t loopMode) {
	if (loopMode < ANIM_LOOP_MODE_NOT_LOOPING || loopMode >= ANIM_LOOP_MODE_COUNT) return false;
	return SetControllerField(GetController(entityHandle), AnimLoopModeKey(), loopMode);
}

/**
 * @brief Retrieves the playback rate of an entity's animation.
 *
 * @param entityHandle The handle of the animated entity.
 * @return The playback rate, 1 being the normal speed, or 0 if the entity is invalid.
 */
extern "C" PLUGIN_API float GetEntityPlaybackRate(int entityHandle) {
	auto* controller = GetController(entityHandle);
	if (!controller) return 0.0f;
	return controller->GetPlaybackRate();
}

/**
 * @brief Sets the playback rate of an entity's animation.
 *
 * The current position in the sequence is kept.
 *
 * @param entityHandle The handle of the animated entity.
 * @param rate The playback rate, 1 being the normal speed, 0 to freeze; negative plays backwards.
 */
extern "C" PLUGIN_API void SetEntityPlaybackRate(int entityHandle, float rate) {
	auto* controller = GetController(entityHandle);
	if (!controller) return;
	controller->SetPlaybackRate(rate);
}

/**
 * @brief Retrieves how far the sequence an entity plays is, the way the controller computes it.
 *
 * With loop mode "use sequence settings" a sequence that did not finish is treated as looping.
 *
 * @param entityHandle The handle of the animated entity.
 * @return The cycle from 0 (start) to 1 (end), or 0 if the entity does not animate by sequences.
 */
extern "C" PLUGIN_API float GetEntitySequenceCycle(int entityHandle) {
	auto* controller = GetController(entityHandle);
	if (!controller || controller->GetAnimationAlgorithm() != AnimationAlgorithm_t::eSequence) return 0.0f;

	float rate = controller->GetPlaybackRate();
	float cycle;
	if (rate == 0.0f) {
		auto* fixed = ControllerField<float>(controller, SeqFixedCycleKey());
		cycle = fixed ? *fixed : 0.0f;
	} else {
		auto* start = ControllerField<float>(controller, SeqStartTimeKey());
		cycle = CachedCycleRate(controller) * (AnimTime(controller) - (start ? *start : 0.0f)) * rate;
		if (rate < 0.0f)
			cycle += 1.0f;
	}

	AnimLoopMode_t loopMode = controller->GetAnimLoopMode();
	bool loops = loopMode == ANIM_LOOP_MODE_LOOPING || (loopMode == ANIM_LOOP_MODE_USE_SEQUENCE_SETTINGS && !controller->IsSequenceFinished());
	if (loops)
		return cycle - std::floor(cycle);
	return std::clamp(cycle, 0.0f, 1.0f);
}

/**
 * @brief Moves the sequence an entity plays to a cycle, keeping the playback rate.
 *
 * Done the way the controller keeps the cycle when the playback rate changes: the start time of
 * the sequence is moved, or with a zero rate the fixed cycle is set.
 *
 * @param entityHandle The handle of the animated entity.
 * @param cycle The cycle from 0 (start) to 1 (end).
 * @return True if the cycle was set, false if the entity does not animate by sequences.
 */
extern "C" PLUGIN_API bool SetEntitySequenceCycle(int entityHandle, float cycle) {
	auto* controller = GetController(entityHandle);
	if (!controller || controller->GetAnimationAlgorithm() != AnimationAlgorithm_t::eSequence) return false;

	float rate = controller->GetPlaybackRate();
	if (rate == 0.0f)
		return SetControllerField(controller, SeqFixedCycleKey(), cycle);

	if (!SetControllerField(controller, SeqFixedCycleKey(), 0.0f))
		return false;

	float time = AnimTime(controller);
	float speed = CachedCycleRate(controller) * rate;
	if (speed != 0.0f) {
		if (rate < 0.0f)
			cycle -= 1.0f;
		time -= cycle / speed;
	}
	return SetControllerField(controller, SeqStartTimeKey(), time);
}

/**
 * @brief Retrieves the game time the sequence an entity plays started at.
 *
 * @param entityHandle The handle of the animated entity.
 * @return The start time, or 0 if the entity is invalid.
 */
extern "C" PLUGIN_API float GetEntitySequenceStartTime(int entityHandle) {
	auto* start = ControllerField<float>(GetController(entityHandle), SeqStartTimeKey());
	return start ? *start : 0.0f;
}

/**
 * @brief Sets the game time the sequence an entity plays started at.
 *
 * @param entityHandle The handle of the animated entity.
 * @param time The start time.
 * @return True if the time was set, false if the entity is invalid.
 */
extern "C" PLUGIN_API bool SetEntitySequenceStartTime(int entityHandle, float time) {
	return SetControllerField(GetController(entityHandle), SeqStartTimeKey(), time);
}

/**
 * @brief Retrieves how an entity animates: by sequences or by an AnimGraph2 graph.
 *
 * @param entityHandle The handle of the animated entity.
 * @return The animation algorithm, or Invalid if the entity is invalid.
 */
extern "C" PLUGIN_API AnimationAlgorithm_t GetEntityAnimationAlgorithm(int entityHandle) {
	auto* controller = GetController(entityHandle);
	if (!controller) return AnimationAlgorithm_t::eInvalid;
	return controller->GetAnimationAlgorithm();
}

/**
 * @brief Retrieves the handles of the secondary skeletons an entity's graph drives.
 *
 * @param entityHandle The handle of the animated entity.
 * @return The entity handles, or an empty array.
 */
extern "C" PLUGIN_API plg::vector<int> GetEntitySecondarySkeletons(int entityHandle) {
	static const auto key = schema::FindOffset("CBaseAnimGraphController", "m_vecSecondarySkeletons");
	plg::vector<int> handles;
	auto* skeletons = ControllerField<CUtlVector<CEntityHandle>>(GetController(entityHandle), key);
	if (!skeletons) return handles;

	handles.reserve(static_cast<size_t>(skeletons->Count()));
	for (const auto& handle : *skeletons) {
		handles.push_back(static_cast<int>(handle.ToInt()));
	}
	return handles;
}

/**
 * @brief Retrieves the world position of an attachment or a bone of an entity.
 *
 * Looks the name up as an attachment first, then as a bone.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the attachment or bone.
 * @return The position, or the origin of the entity if the model has neither.
 */
extern "C" PLUGIN_API plg::vec3 GetEntityAttachmentOrBonePosition(int entityHandle, const plg::string& name) {
	auto* entity = GetAnimGraphEntity(entityHandle);
	if (!entity) return {};
	Vector position = reinterpret_cast<CBaseAnimGraphVTable<>*>(entity)->GetAttachmentOrBonePosition(name.c_str());
	return std::bit_cast<plg::vec3>(position);
}

/**
 * @brief Checks whether the animation graph of an entity is updated every tick.
 *
 * @param entityHandle The handle of the animated entity.
 * @return True if the graph is updated, false if it is frozen or the entity is invalid.
 */
extern "C" PLUGIN_API bool GetEntityAnimGraphUpdateEnabled(int entityHandle) {
	static const auto key = schema::FindOffset("CBaseAnimGraph", "m_bAnimGraphUpdateEnabled");
	auto* entity = GetAnimGraphEntity(entityHandle);
	if (!entity || !key) return false;
	return *(reinterpret_cast<bool*>(reinterpret_cast<uint8*>(entity) + key.offset));
}

/**
 * @brief Freezes or resumes the updates of an entity's animation graph.
 *
 * @param entityHandle The handle of the animated entity.
 * @param enabled False to freeze the graph in its current pose.
 * @return True if the flag was set, false if the entity is invalid.
 */
extern "C" PLUGIN_API bool SetEntityAnimGraphUpdateEnabled(int entityHandle, bool enabled) {
	static const auto key = schema::FindOffset("CBaseAnimGraph", "m_bAnimGraphUpdateEnabled");
	auto* entity = GetAnimGraphEntity(entityHandle);
	if (!entity || !key) return false;
	auto* field = reinterpret_cast<bool*>(reinterpret_cast<uint8*>(entity) + key.offset);
	if (*field != enabled) {
		if (key.networked)
			EntityNetworkStateChanged(reinterpret_cast<uintptr_t>(entity), static_cast<uint32>(key.offset));
		*field = enabled;
	}
	return true;
}

/**
 * @brief Checks whether an entity runs an AnimGraph2 graph whose parameters can be read and set.
 *
 * @param entityHandle The handle of the animated entity.
 * @return True if the entity has a graph instance.
 */
extern "C" PLUGIN_API bool HasEntityAnimGraph(int entityHandle) {
	return GetGraphInstance(entityHandle) != nullptr;
}

/**
 * @brief Retrieves the identifier of the AnimGraph2 graph an entity runs.
 *
 * @param entityHandle The handle of the animated entity.
 * @return The identifier, or an empty string if the entity has none.
 */
extern "C" PLUGIN_API plg::string GetEntityAnimGraphIdentifier(int entityHandle) {
	static const auto key = schema::FindOffset("CBaseAnimGraphController", "m_sAnimGraph2Identifier");
	auto* id = ControllerField<CGlobalSymbol>(GetController(entityHandle), key);
	return id ? plg::string(id->String()) : plg::string();
}

/**
 * @brief Retrieves the variation of the AnimGraph2 graph an entity runs.
 *
 * @param entityHandle The handle of the animated entity.
 * @return The variation ID, or an empty string if the entity runs no graph.
 */
extern "C" PLUGIN_API plg::string GetEntityAnimGraphVariation(int entityHandle) {
	auto* graph = GetGraphInstance(entityHandle);
	const CNmGraphDefinition* definition = graph ? graph->GetGraphDefinition() : nullptr;
	return definition ? plg::string(definition->m_variationID.String()) : plg::string();
}

/**
 * @brief Retrieves the root motion the entity's graph produced in its last update.
 *
 * @param entityHandle The handle of the animated entity.
 * @param position Receives the movement, relative to the entity.
 * @param angles Receives the rotation (pitch, yaw, roll).
 * @return True if the entity runs a graph.
 */
extern "C" PLUGIN_API bool GetEntityAnimGraphRootMotion(int entityHandle, plg::vec3& position, plg::vec3& angles) {
	auto* graph = GetGraphInstance(entityHandle);
	if (!graph) return false;
	TransformToVectors(graph->GetRootMotionDeltaForLastUpdate(), position, angles);
	return true;
}

/**
 * @brief Retrieves the names of the control parameters of the entity's animation graph.
 *
 * @param entityHandle The handle of the animated entity.
 * @return The parameter names, or an empty array if the entity runs no AnimGraph2 graph.
 */
extern "C" PLUGIN_API plg::vector<plg::string> GetEntityAnimGraphParams(int entityHandle) {
	plg::vector<plg::string> names;
	auto* graph = GetGraphInstance(entityHandle);
	if (!graph) return names;

	int count = graph->GetNumControlParameters();
	names.reserve(static_cast<size_t>(count));
	for (int i = 0; i < count; ++i) {
		names.emplace_back(graph->GetControlParameterID(static_cast<int16>(i)).String());
	}
	return names;
}

/**
 * @brief Retrieves the value type of a control parameter of the entity's animation graph.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the parameter.
 * @return The value type, or Unknown if the graph has no such parameter.
 */
extern "C" PLUGIN_API NmGraphValueType_t GetEntityAnimGraphParamType(int entityHandle, const plg::string& name) {
	auto* graph = GetGraphInstance(entityHandle);
	int16 index = FindParameter(graph, name);
	return index != -1 ? graph->GetControlParameterType(index) : NmGraphValueType_t::Unknown;
}

/**
 * @brief Sets a bool control parameter of the entity's animation graph.
 *
 * Parameters the game sets itself (e.g. the movement of a player) are overwritten on its next update.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the parameter.
 * @param value The new value.
 * @return True if the graph has a bool parameter of that name.
 */
extern "C" PLUGIN_API bool SetEntityAnimGraphParamBool(int entityHandle, const plg::string& name, bool value) {
	return SetParameter(entityHandle, name, value);
}

/**
 * @brief Sets a float control parameter of the entity's animation graph.
 *
 * Parameters the game sets itself (e.g. the movement of a player) are overwritten on its next update.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the parameter.
 * @param value The new value.
 * @return True if the graph has a float parameter of that name.
 */
extern "C" PLUGIN_API bool SetEntityAnimGraphParamFloat(int entityHandle, const plg::string& name, float value) {
	return SetParameter(entityHandle, name, value);
}

/**
 * @brief Sets an ID (enum) control parameter of the entity's animation graph.
 *
 * Parameters the game sets itself (e.g. the movement of a player) are overwritten on its next update.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the parameter.
 * @param value The new value, one of the IDs the graph knows.
 * @return True if the graph has an ID parameter of that name.
 */
extern "C" PLUGIN_API bool SetEntityAnimGraphParamID(int entityHandle, const plg::string& name, const plg::string& value) {
	return SetParameter(entityHandle, name, MakeGlobalSymbol(value.c_str()));
}

/**
 * @brief Sets a vector control parameter of the entity's animation graph.
 *
 * Parameters the game sets itself (e.g. the movement of a player) are overwritten on its next update.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the parameter.
 * @param value The new value.
 * @return True if the graph has a vector parameter of that name.
 */
extern "C" PLUGIN_API bool SetEntityAnimGraphParamVector(int entityHandle, const plg::string& name, const plg::vec3& value) {
	return SetParameter(entityHandle, name, std::bit_cast<Vector>(value));
}

/**
 * @brief Sets a target control parameter of the entity's animation graph to a world transform.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the parameter.
 * @param position The target position.
 * @param angles The target orientation (pitch, yaw, roll).
 * @return True if the graph has a target parameter of that name.
 */
extern "C" PLUGIN_API bool SetEntityAnimGraphParamTarget(int entityHandle, const plg::string& name, const plg::vec3& position, const plg::vec3& angles) {
	return SetParameter(entityHandle, name, CTransform(std::bit_cast<Vector>(position), std::bit_cast<QAngle>(angles)));
}

/**
 * @brief Sets a target control parameter of the entity's animation graph to a bone.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the parameter.
 * @param bone The name of the bone.
 * @return True if the graph has a target parameter of that name.
 */
extern "C" PLUGIN_API bool SetEntityAnimGraphParamBoneTarget(int entityHandle, const plg::string& name, const plg::string& bone) {
	CNmTarget target;
	target.m_transform = CTransform(Vector(0.0f, 0.0f, 0.0f), Quaternion(0.0f, 0.0f, 0.0f, 1.0f));
	target.m_transform.m_vPosition.w = 1.0f;
	target.m_boneID = MakeGlobalSymbol(bone.c_str());
	target.m_bIsBoneTarget = true;
	target.m_bIsUsingBoneSpaceOffsets = false;
	target.m_bHasOffsets = false;
	target.m_bIsSet = true;
	return SetParameter(entityHandle, name, target);
}

/**
 * @brief Clears a target control parameter of the entity's animation graph.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the parameter.
 * @return True if the graph has a target parameter of that name.
 */
extern "C" PLUGIN_API bool ClearEntityAnimGraphParamTarget(int entityHandle, const plg::string& name) {
	CNmTarget target;
	target.m_transform = CTransform(Vector(0.0f, 0.0f, 0.0f), Quaternion(0.0f, 0.0f, 0.0f, 1.0f));
	target.m_transform.m_vPosition.w = 1.0f;
	target.m_boneID = CGlobalSymbol();
	target.m_bIsBoneTarget = false;
	target.m_bIsUsingBoneSpaceOffsets = false;
	target.m_bHasOffsets = false;
	target.m_bIsSet = false;
	return SetParameter(entityHandle, name, target);
}

/**
 * @brief Retrieves a bool control parameter of the entity's animation graph.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the parameter.
 * @return The value, or false if the graph has no bool parameter of that name.
 */
extern "C" PLUGIN_API bool GetEntityAnimGraphParamBool(int entityHandle, const plg::string& name) {
	bool value = false;
	GetParameter(entityHandle, name, value);
	return value;
}

/**
 * @brief Retrieves a float control parameter of the entity's animation graph.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the parameter.
 * @return The value, or 0 if the graph has no float parameter of that name.
 */
extern "C" PLUGIN_API float GetEntityAnimGraphParamFloat(int entityHandle, const plg::string& name) {
	float value = 0.0f;
	GetParameter(entityHandle, name, value);
	return value;
}

/**
 * @brief Retrieves an ID (enum) control parameter of the entity's animation graph.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the parameter.
 * @return The value, or an empty string if the graph has no ID parameter of that name.
 */
extern "C" PLUGIN_API plg::string GetEntityAnimGraphParamID(int entityHandle, const plg::string& name) {
	CGlobalSymbol value;
	GetParameter(entityHandle, name, value);
	return value.String();
}

/**
 * @brief Retrieves a vector control parameter of the entity's animation graph.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the parameter.
 * @return The value, or a zero vector if the graph has no vector parameter of that name.
 */
extern "C" PLUGIN_API plg::vec3 GetEntityAnimGraphParamVector(int entityHandle, const plg::string& name) {
	Vector value(0.0f, 0.0f, 0.0f);
	GetParameter(entityHandle, name, value);
	return std::bit_cast<plg::vec3>(value);
}

/**
 * @brief Retrieves a target control parameter of the entity's animation graph.
 *
 * @param entityHandle The handle of the animated entity.
 * @param name The name of the parameter.
 * @param position Receives the target position (the offset from the bone for a bone target).
 * @param angles Receives the target orientation (pitch, yaw, roll).
 * @param bone Receives the bone name of a bone target, empty for a transform target.
 * @return True if the graph has a target parameter of that name and the target is set.
 */
extern "C" PLUGIN_API bool GetEntityAnimGraphParamTarget(int entityHandle, const plg::string& name, plg::vec3& position, plg::vec3& angles, plg::string& bone) {
	CNmTarget target{};
	if (!GetParameter(entityHandle, name, target) || !target.m_bIsSet) {
		position = {};
		angles = {};
		bone.clear();
		return false;
	}
	TransformToVectors(target.m_transform, position, angles);
	bone = target.m_bIsBoneTarget ? plg::string(target.m_boneID.String()) : plg::string();
	return true;
}

PLUGIFY_WARN_POP()
