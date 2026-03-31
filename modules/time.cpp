#include "virtual_file.hpp"
#include <ctime>
#include <string>
#include <cstring>
#include <algorithm>
#include <memory>

class TimeFile : public VirtualFile {
public:
    int getattr(struct stat* stbuf) override {
        std::string content = get_time();
        stbuf->st_mode = S_IFREG | 0444;
        stbuf->st_nlink = 1;
        stbuf->st_size = content.size();
        return 0;
    }

    int read(char* buf, size_t size, off_t offset) override {
        std::string content = get_time();

        if (offset >= content.size()) return 0;

        size_t len = std::min(size, content.size() - offset);
        memcpy(buf, content.c_str() + offset, len);
        return len;
    }

private:
    std::string get_time() {
        std::time_t now = std::time(nullptr);
        std::string t = std::ctime(&now);
        return t;
    }
};

std::shared_ptr<VirtualFile> create_time() {
    return std::make_shared<TimeFile>();
}
