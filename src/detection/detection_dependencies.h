#pragma once

#include "settings.h"

namespace detection
{
	constexpr std::uint64_t DetectionBit(DetectionType type)
	{
		return std::uint64_t {1} << static_cast<unsigned>(type);
	}

	struct DetectionDependencies
	{
		bool positions {};
		bool shots {};
		bool network {};
	};

	constexpr DetectionDependencies GetDetectionDependencies(std::uint64_t mask)
	{
		using D = DetectionType;
		return {
			(mask & (DetectionBit(D::Aimbot) | DetectionBit(D::Aimlock) | DetectionBit(D::InhumanAccuracy))) != 0,
			(mask
			 & (DetectionBit(D::Aimbot) | DetectionBit(D::AntiAim) | DetectionBit(D::SilentAim) | DetectionBit(D::IrregularBehavior)
				| DetectionBit(D::InhumanAccuracy)))
				!= 0,
			(mask & (DetectionBit(D::Doubletap) | DetectionBit(D::AntiAim))) != 0,
		};
	}
} // namespace detection
