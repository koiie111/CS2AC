#include "utils/module_file_linux.h"

#include <cassert>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

int main()
{
	const int fd = open("/proc/self/exe", O_RDONLY);
	assert(fd >= 0);
	const auto size = static_cast<std::size_t>(sysconf(_SC_PAGESIZE));
	void *image = mmap(nullptr, size, PROT_READ, MAP_PRIVATE, fd, 0);
	close(fd);
	assert(image != MAP_FAILED);

	const auto *code = reinterpret_cast<const void *>(&ModuleFileMatchesMapping);
	assert(ModuleFileMatchesMapping(code, image));
	assert(!ModuleFileMatchesMapping(image, image));
	assert(!ModuleFileMatchesMapping(nullptr, image));

	// A replacement file must not be accepted as the running executable.
	FILE *other = tmpfile();
	assert(other && ftruncate(fileno(other), size) == 0);
	void *different = mmap(nullptr, size, PROT_READ, MAP_PRIVATE, fileno(other), 0);
	assert(different != MAP_FAILED);
	assert(!ModuleFileMatchesMapping(code, different));
	fclose(other);
	munmap(different, size);
	munmap(image, size);
}
