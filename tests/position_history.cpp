#include "../src/detection/position_history.h"

#include <array>
#include <cstdlib>
#include <deque>
#include <limits>
#include <random>

namespace
{
	struct Player
	{
		int value {};
		bool valid {};
	};

	struct Frame
	{
		int serverTick {};
		std::array<Player, 4> players;
	};

	constexpr std::size_t capacity = 128;

	void Require(bool condition)
	{
		if (!condition)
		{
			std::abort();
		}
	}
} // namespace

int main()
{
	detection::PositionHistory<Frame, capacity> actual;
	std::deque<Frame> expected;
	std::mt19937 random(4562);
	auto findExpected = [&](int tick) -> const Frame *
	{
		for (auto it = expected.rbegin(); it != expected.rend(); ++it)
		{
			if (it->serverTick == tick)
			{
				return &*it;
			}
			if (it->serverTick < tick)
			{
				break;
			}
		}
		return nullptr;
	};
	auto compare = [&](int tick)
	{
		const auto *reference = findExpected(tick);
		const auto *frame = actual.FindFrame(tick);
		Require(bool(reference) == bool(frame));
		if (reference)
		{
			Require(reference->serverTick == frame->serverTick);
			for (std::size_t i = 0; i < frame->players.size(); ++i)
			{
				Require(reference->players[i].valid == frame->players[i].valid);
				if (frame->players[i].valid)
				{
					Require(reference->players[i].value == frame->players[i].value);
				}
			}
		}
	};
	auto capture = [&](int tick, int index, int value)
	{
		Frame frame {};
		frame.serverTick = tick;
		frame.players[index] = {value, true};
		if (!expected.empty() && expected.back().serverTick == tick)
		{
			expected.back() = frame;
		}
		else
		{
			expected.push_back(frame);
			if (expected.size() > capacity)
			{
				expected.pop_front();
			}
		}
		actual.BeginFrame(tick).players[index] = {value, true};
	};

	compare(0);
	for (int tick = 0; tick < 1024; ++tick)
	{
		capture(tick, 1, tick);
		for (int seen = tick - 129; seen <= tick + 1; ++seen)
		{
			compare(seen);
		}
	}
	int tick = 1024;
	for (int sample = 0; sample < 2048; ++sample)
	{
		switch (random() % 13)
		{
			case 0:
				tick -= 31;
				break;
			case 1:
				tick += 33;
				break;
			case 2:
				break;
			default:
				++tick;
				break;
		}
		capture(tick, int(random() % 4), sample);
		if (random() % 19 == 0)
		{
			const int player = int(random() % 4);
			actual.InvalidatePlayer(player);
			for (auto &frame : expected)
			{
				frame.players[player] = {};
			}
		}
		for (const auto &frame : expected)
		{
			compare(frame.serverTick);
		}
		compare(tick + 1);
		compare(tick - 2);
	}
	capture(std::numeric_limits<int>::max(), 2, 1);
	capture(std::numeric_limits<int>::min(), 3, 2);
	compare(std::numeric_limits<int>::max());
	compare(std::numeric_limits<int>::min());
	actual.Clear();
	expected.clear();
	compare(tick);
	capture(0, 3, 3);
	compare(0);
}
