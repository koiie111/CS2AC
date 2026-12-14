#include "movement_events.h"

#include "sdk/serversideclient.h"

#include "movement_analysis/detection/movement_detection.h"

f64 MovementEventService::lastActiveCheckTime {};

void MovementEventService::OnJumpModern()
{
	preOutWishVel = player->currentMoveData->m_outWishVel;
}

void MovementEventService::OnJumpModernPost()
{
	if (preOutWishVel == player->currentMoveData->m_outWishVel)
	{
		return;
	}
	player->movementDetection->OnJump();
}

void MovementEventService::OnJumpLegacy()
{
	preOutWishVel = player->currentMoveData->m_outWishVel;
}

void MovementEventService::OnJumpLegacyPost()
{
	if (preOutWishVel == player->currentMoveData->m_outWishVel)
	{
		return;
	}
	player->movementDetection->OnJump();
}

void MovementEventService::ActiveCheck()
{
	auto *globals = g_pCS2ACUtils->GetServerGlobals();
	if (!globals)
	{
		return;
	}
	f64 duration = globals->realtime - lastActiveCheckTime;
	if (duration < 0.0 || duration > 1.0)
	{
		duration = 0.0;
	}
	for (u32 i = 1; i <= MAXPLAYERS; ++i)
	{
		auto *current = g_pCS2ACPlayerManager->ToPlayer(i);
		auto *client = current ? current->GetClient() : nullptr;
		if (client && client->IsActive() && !client->IsFakeClient() && !client->IsHLTV())
		{
			current->movementEvents->timeSpentInServer += duration;
		}
	}
	lastActiveCheckTime = globals->realtime;
}
