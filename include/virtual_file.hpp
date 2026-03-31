#pragma once
#include <sys/stat.h>
#include <cstddef>
#include <cerrno>
#include <string>

void notify(std::string title, std::string msg);

class VirtualFile {
public:
    virtual ~VirtualFile() = default;
    virtual int getattr(struct stat* stbuf) = 0;
    virtual int read(char* buf, size_t size, off_t offset) { return -ENOSYS; }
    virtual int write(const char* buf, size_t size, off_t offset) { return -ENOSYS; }
    virtual int release() { return 0; }
};
