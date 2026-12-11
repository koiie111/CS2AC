#include "../src/detection/detection_dependencies.h"

#include <array>
#include <cstdlib>

int main()
{
	using D = DetectionType;
	// Indexed in DetectionType declaration order.
	constexpr std::array<unsigned, static_cast<unsigned>(D::Count)> expected {
		3, 1, 6, 0, 0, 0, 0, 4, 0, 3, 0, 0, 2, 0, 0, 2, 0,
	};
	constexpr auto combinations = std::uint64_t {1} << expected.size();
	for (std::uint64_t mask = 0; mask < combinations; ++mask)
	{
		unsigned flags = 0;
		for (unsigned i = 0; i < expected.size(); ++i)
		{
			if ((mask >> i) & 1)
			{
				flags |= expected[i];
			}
		}
		const auto actual = detection::GetDetectionDependencies(mask);
		if (flags != (unsigned(actual.positions) | (unsigned(actual.shots) << 1) | (unsigned(actual.network) << 2)))
		{
			std::abort();
		}
	}
}
