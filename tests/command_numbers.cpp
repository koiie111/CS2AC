#include "../src/detection/command_numbers.h"

#include <cstdlib>
#include <deque>
#include <random>

int main()
{
	struct Command
	{
		int commandNumber;
	};

	std::mt19937 random(500);
	detection::CommandNumbers numbers;
	std::deque<Command> commands;
	auto add = [&](int number)
	{
		const bool duplicate =
			std::any_of(commands.begin(), commands.end(), [number](const Command &command) { return command.commandNumber == number; });
		if (numbers.Contains(commands, number) != duplicate)
		{
			std::abort();
		}
		if (!duplicate)
		{
			commands.push_back({number});
			numbers.Record(number);
			if (commands.size() > 128)
			{
				commands.pop_front();
			}
		}
	};

	for (int i = 0; i < 10000; ++i)
	{
		add(i);
		add(i);
		add(i - int(random() % 192));
		if (i % 31 == 0 && !commands.empty())
		{
			commands.pop_back();
		}
		if (i % 431 == 0)
		{
			commands.clear();
			numbers = {};
		}
	}
	add((std::numeric_limits<int>::max)());
	add((std::numeric_limits<int>::min)());
	add((std::numeric_limits<int>::min)());
	add(0);
}
