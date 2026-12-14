#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>

namespace detection
{
	template<typename Frame, std::size_t Capacity>
	class PositionHistory
	{
		static_assert(Capacity > 0);

	public:
		Frame &BeginFrame(int tick)
		{
			if (!frames)
			{
				frames = std::make_unique<std::array<Frame, Capacity>>();
			}
			if (count == 0 || (*frames)[newest].serverTick != tick)
			{
				if (count != 0 && static_cast<std::int64_t>(tick) - (*frames)[newest].serverTick == 1)
				{
					consecutive = (std::min)(consecutive + 1, Capacity);
				}
				else
				{
					consecutive = 1;
				}
				newest = (newest + 1) % Capacity;
				count = (std::min)(count + 1, Capacity);
			}
			auto &frame = (*frames)[newest];
			frame.serverTick = tick;
			for (auto &player : frame.players)
			{
				player.valid = false;
			}
			return frame;
		}

		const Frame *FindFrame(int tick) const
		{
			if (count == 0)
			{
				return nullptr;
			}
			const auto age = static_cast<std::int64_t>((*frames)[newest].serverTick) - tick;
			if (age < 0)
			{
				return nullptr;
			}
			if (static_cast<std::uint64_t>(age) < consecutive)
			{
				const auto &frame = AtAge(static_cast<std::size_t>(age));
				return frame.serverTick == tick ? &frame : nullptr;
			}
			// A gap or a clock reset breaks the direct mapping. Keep the
			// same newest-first search and stopping point as before.
			for (std::size_t i = consecutive; i < count; ++i)
			{
				const auto &frame = AtAge(i);
				if (frame.serverTick == tick)
				{
					return &frame;
				}
				if (frame.serverTick < tick)
				{
					break;
				}
			}
			return nullptr;
		}

		void InvalidatePlayer(int index)
		{
			for (std::size_t i = 0; i < count; ++i)
			{
				(*frames)[IndexAtAge(i)].players[index].valid = false;
			}
		}

		void Clear()
		{
			count = 0;
			consecutive = 0;
		}

	private:
		std::size_t IndexAtAge(std::size_t age) const
		{
			return (newest + Capacity - age) % Capacity;
		}

		const Frame &AtAge(std::size_t age) const
		{
			return (*frames)[IndexAtAge(age)];
		}

		std::unique_ptr<std::array<Frame, Capacity>> frames;
		std::size_t newest {Capacity - 1};
		std::size_t count {};
		std::size_t consecutive {};
	};
} // namespace detection
