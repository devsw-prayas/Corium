#pragma once
#include "Corium.h"
#include "ThreadUtils.h"
#include "CoriumMemory.h"

// Enum <-> raw value conversions, centralized here so no Public header ever
// needs to see OS types. Definitions live in InternalUtils.cpp
// (behind ALLOW_SYSCALL) - never inline these in the header.
namespace Corium::Internal {
	int32_t toWin32Priority(Core::ThreadPriority v_Priority);
	Memory::MemState fromWin32MemState(uint32_t v_State);
}

