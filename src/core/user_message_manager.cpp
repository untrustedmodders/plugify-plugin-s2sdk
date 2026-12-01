#include "user_message_manager.hpp"
#include "user_message.hpp"

UserMessageManager UserMessageManager::instance;

bool UserMessageManager::HookUserMessage(int16_t messageId, UserMessageCallback callback, HookMode mode) {
	std::scoped_lock lock(m_mutex);

	if (messageId == 0) {
		return m_global.callbacks[mode].Register(callback);
	}

	std::shared_ptr<UserMessageHook> hook;
	{
		auto it = m_hookMap.find(messageId);
		if (it != m_hookMap.end()) {
			hook = it->second;
		} else {
			hook = std::make_shared<UserMessageHook>();
			m_hookMap.emplace(messageId, hook);
		}
	}
	return hook->callbacks[mode].Register(callback);
}

bool UserMessageManager::UnhookUserMessage(int16_t messageId, UserMessageCallback callback, HookMode mode) {
	std::scoped_lock lock(m_mutex);

	if (messageId == 0) {
		return m_global.callbacks[mode].Unregister(callback);
	}

	auto it = m_hookMap.find(messageId);
	if (it != m_hookMap.end()) {
		auto hook = it->second;
		auto status = hook->callbacks[mode].Unregister(callback);
		if (hook->callbacks[HookMode::Pre].Empty() && hook->callbacks[HookMode::Post].Empty()) {
			m_hookMap.erase(it);
		}
		return status;
	}

	return false;
}

bool UserMessageManager::HookSendNetMessage(SendNetMessageHookCallback callback) {
	return m_sendNetMessageHooks.Register(callback);
}

bool UserMessageManager::UnhookSendNetMessage(SendNetMessageHookCallback callback) {
	return m_sendNetMessageHooks.Unregister(callback);
}

bool UserMessageManager::HasSendNetMessageHooks() const {
	return !m_sendNetMessageHooks.Empty();
}

bool UserMessageManager::HookClientNetMessage(int16_t messageId, SendNetMessageHookCallback callback) {
	std::unique_lock lock(m_clientNetMessageMutex);

	auto& hooks = m_clientNetMessageHooks[messageId];
	if (!hooks) {
		hooks = std::make_shared<SendNetMessageHooks>();
	}

	if (!hooks->Register(callback)) {
		return false;
	}

	m_clientNetMessageHookCount.fetch_add(1, std::memory_order_release);
	return true;
}

bool UserMessageManager::UnhookClientNetMessage(int16_t messageId, SendNetMessageHookCallback callback) {
	std::unique_lock lock(m_clientNetMessageMutex);

	auto it = m_clientNetMessageHooks.find(messageId);
	if (it == m_clientNetMessageHooks.end() || !it->second->Unregister(callback)) {
		return false;
	}

	if (it->second->Empty()) {
		m_clientNetMessageHooks.erase(it);
	}

	m_clientNetMessageHookCount.fetch_sub(1, std::memory_order_release);
	return true;
}

bool UserMessageManager::HasClientNetMessageHooks(int16_t messageId) const {
	if (m_clientNetMessageHookCount.load(std::memory_order_acquire) == 0) {
		return false;
	}

	std::shared_lock lock(m_clientNetMessageMutex);
	return m_clientNetMessageHooks.contains(messageId);
}

ResultType UserMessageManager::ExecuteSendNetMessageCallbacks(int playerSlot, UserMessage* message) {
	ResultType result = ResultType::Continue;
	if (auto funcs = m_sendNetMessageHooks.Get()) {
		for (const auto& func : funcs->handlers) {
			result = std::max(result, func(playerSlot, message));
			if (result >= ResultType::Stop) {
				return result;
			}
		}
	}

	// Then the hooks of this message type
	if (m_clientNetMessageHookCount.load(std::memory_order_acquire) == 0) {
		return result;
	}

	std::shared_ptr<SendNetMessageHooks> hooks;
	{
		std::shared_lock lock(m_clientNetMessageMutex);
		auto it = m_clientNetMessageHooks.find(message->GetMessageID());
		if (it != m_clientNetMessageHooks.end()) {
			hooks = it->second;
		}
	}

	if (hooks) {
		if (auto funcs = hooks->Get()) {
			for (const auto& func : funcs->handlers) {
				result = std::max(result, func(playerSlot, message));
				if (result >= ResultType::Stop) {
					break;
				}
			}
		}
	}
	return result;
}

bool UserMessageManager::HookClientVoiceData(ClientVoiceDataHookCallback callback) {
	return m_clientVoiceDataHooks.Register(callback);
}

bool UserMessageManager::UnhookClientVoiceData(ClientVoiceDataHookCallback callback) {
	return m_clientVoiceDataHooks.Unregister(callback);
}

ResultType UserMessageManager::ExecuteClientVoiceDataCallbacks(int playerSlot, CCLCMsg_VoiceData* voiceData) {
	ResultType result = ResultType::Continue;
	if (auto funcs = m_clientVoiceDataHooks.Get()) {
		for (const auto& func : funcs->handlers) {
			result = std::max(result, func(playerSlot, voiceData));
			if (result >= ResultType::Stop) {
				break;
			}
		}
	}
	return result;
}

ResultType UserMessageManager::ExecuteMessageCallbacks(INetworkMessageInternal* msgSerializable, const CNetMessage* msgData, uint64_t* clients, HookMode mode) {
	std::scoped_lock lock(m_mutex);

	if (m_global.callbacks[mode].Empty() && m_hookMap.empty()) {
		return ResultType::Continue;
	}

	UserMessage message(msgSerializable, msgData, *clients);

	int16_t messageId = message.GetMessageID();
	
	//plg::print(LS_DETAILED, "[CUserMessageManager::ExecuteMessageCallbacks][{}] Pushing user message `{}` pointer: %p\n", mode == HookMode::Pre ? "Pre" : "Post",
	//	messageId, static_cast<const void*>(msgSerializable));

	ResultType result = ResultType::Continue;

	{
		if (auto funcs = m_global.callbacks[mode].Get()) {
			for (const auto& func : funcs->handlers) {
				auto thisResult = func(&message);
				if (thisResult >= ResultType::Stop) {
					if (mode == HookMode::Pre) {
						auto base = message.GetRecipientFilter().GetRecipients().Base();
						*clients = static_cast<uint64_t>(base[0]) | (static_cast<uint64_t>(base[1]) << 32);
						return ResultType::Stop;
					}
					result = thisResult;
					break;
				}

				if (thisResult >= ResultType::Handled) {
					result = thisResult;
				}
			}
		}
	}

	auto it = m_hookMap.find(messageId);
	if (it != m_hookMap.end()) {
		auto hook = it->second;
		if (auto funcs = hook->callbacks[mode].Get()) {
			for (const auto& func : funcs->handlers) {
				auto thisResult = func(&message);
				if (thisResult >= ResultType::Handled) {
					if (mode == HookMode::Pre) {
						auto base = message.GetRecipientFilter().GetRecipients().Base();
						*clients = static_cast<uint64_t>(base[0]) | (static_cast<uint64_t>(base[1]) << 32);
					}
					return thisResult;
				} else if (thisResult > result) {
					result = thisResult;
				}
			}
		}
	}

	if (mode == HookMode::Pre) {
		auto base = message.GetRecipientFilter().GetRecipients().Base();
		*clients = static_cast<uint64_t>(base[0]) | (static_cast<uint64_t>(base[1]) << 32);
	}

	return result;
}
