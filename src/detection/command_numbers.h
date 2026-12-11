#pragma once

#include <algorithm>
#include <limits>

namespace detection
{
	class CommandNumbers
	{
	public:
		template<typename Queue>
		bool Contains(const Queue &commands, int number) const
		{
			// A new high-water mark cannot match an entry in the history.
			// Retransmitted and out-of-order commands still search the live entries.
			return number <= highest
				   && std::any_of(commands.rbegin(), commands.rend(), [number](const auto &command) { return command.commandNumber == number; });
		}

		void Record(int number)
		{
			highest = (std::max)(number, highest);
		}

	private:
		int highest {(std::numeric_limits<int>::min)()};
	};
} // namespace detection
