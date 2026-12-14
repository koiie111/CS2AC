#pragma once

#include <cstddef>
#include <type_traits>
#include "engine2/isource2server.h"
#include "networksystem/inetworkmessages.h"

// CS2 1.42.0.1 inserts a virtual before GameFrame. Require the upstream
// declaration so builds against an older SDK cannot register the wrong hook.
static_assert(std::is_member_function_pointer_v<decltype(&ISource2Server::GameResetStringTables)>);
static_assert(!std::is_polymorphic_v<NetMessageInfo_t>, "Network messages must use registration records");
static_assert(sizeof(NetMessageInfo_t) == 40, "Unexpected network descriptor size");
static_assert(offsetof(NetMessageInfo_t, m_pfnAllocateMessage) == 8, "Unexpected message allocator offset");
static_assert(offsetof(NetMessageInfo_t, m_MessageId) == 24, "Unexpected message ID offset");
