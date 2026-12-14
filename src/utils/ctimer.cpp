#include "ctimer.h"

std::vector<std::shared_ptr<CTimerBase>> g_NonPersistentTimers;
std::vector<std::shared_ptr<CTimerBase>> g_PersistentTimers;

static void ClearTimerList(std::vector<std::shared_ptr<CTimerBase>> &timers)
{
	for (const auto &timer : timers)
	{
		timer->active = false;
	}
	timers.clear();
}

using TimerList = std::vector<std::shared_ptr<CTimerBase>>;

static void ProcessTimerList(TimerList &timers, TimerList &snapshot)
{
	if (timers.empty() || !g_pCS2ACUtils)
	{
		return;
	}
	const auto *globals = g_pCS2ACUtils->GetGlobals();
	if (!globals)
	{
		return;
	}
	// A callback may cancel timers or append another one. Keep the current
	// invocation alive and visit only the timers present at the start.
	snapshot.assign(timers.begin(), timers.end());
	for (auto it = snapshot.rbegin(); it != snapshot.rend(); ++it)
	{
		const auto &timer = *it;
		if (!timer->active)
		{
			continue;
		}
		const f64 now = timer->useRealTime ? globals->realtime : globals->curtime;
		if (timer->lastExecute == -1)
		{
			timer->lastExecute = now;
		}
		if (timer->lastExecute + timer->interval > now)
		{
			continue;
		}
		const bool repeat = timer->Execute();
		if (repeat && timer->active)
		{
			timer->lastExecute = now;
		}
		else
		{
			timer->active = false;
			timers.erase(std::remove(timers.begin(), timers.end(), timer), timers.end());
		}
		// A callback can change the active server. Reacquire globals before
		// reading its clocks again.
		globals = g_pCS2ACUtils ? g_pCS2ACUtils->GetGlobals() : nullptr;
		if (!globals)
		{
			break;
		}
	}
	snapshot.clear();
}

void ProcessTimers()
{
	static TimerList snapshot;
	static bool processing = false;
	if (processing)
	{
		TimerList nestedSnapshot;
		ProcessTimerList(g_PersistentTimers, nestedSnapshot);
		ProcessTimerList(g_NonPersistentTimers, nestedSnapshot);
		return;
	}
	processing = true;
	ProcessTimerList(g_PersistentTimers, snapshot);
	ProcessTimerList(g_NonPersistentTimers, snapshot);
	processing = false;
}

void RemoveNonPersistentTimers()
{
	ClearTimerList(g_NonPersistentTimers);
}

void RemoveAllTimers()
{
	ClearTimerList(g_NonPersistentTimers);
	ClearTimerList(g_PersistentTimers);
}
