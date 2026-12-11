#pragma once

#include <cstdint>
#include <cstdio>

// OverlayFS can report a different device for fstat and /proc/self/maps.
// Compare both mappings in the same namespace, including the backing inode.
inline bool ModuleFileMatchesMapping(const void *address, const void *fileMapping)
{
	FILE *maps = fopen("/proc/self/maps", "r");
	if (!maps)
	{
		return false;
	}

	struct FileId
	{
		unsigned int majorId {};
		unsigned int minorId {};
		unsigned long inode {};
	};

	FileId executable, candidate;
	const auto target = reinterpret_cast<std::uintptr_t>(address);
	const auto image = reinterpret_cast<std::uintptr_t>(fileMapping);
	char line[1024];
	while (fgets(line, sizeof(line), maps))
	{
		unsigned long start = 0;
		unsigned long end = 0;
		unsigned long offset = 0;
		unsigned int deviceMajor = 0;
		unsigned int deviceMinor = 0;
		unsigned long inode = 0;
		char permissions[5] {};
		if (sscanf(line, "%lx-%lx %4s %lx %x:%x %lu", &start, &end, permissions, &offset, &deviceMajor, &deviceMinor, &inode) != 7)
		{
			continue;
		}
		if (target >= start && target < end && permissions[2] == 'x')
		{
			executable = {deviceMajor, deviceMinor, inode};
		}
		if (image == start && offset == 0)
		{
			candidate = {deviceMajor, deviceMinor, inode};
		}
		if (executable.inode && candidate.inode)
		{
			break;
		}
	}

	fclose(maps);
	return executable.inode && executable.inode == candidate.inode && executable.majorId == candidate.majorId
		   && executable.minorId == candidate.minorId;
}
