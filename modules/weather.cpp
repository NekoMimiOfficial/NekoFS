#include "virtual_file.hpp"
#include <cstring>
#include <string>
#include <algorithm>

std::string demo = "Weather stub\nThis module is still in development.\n";

class WeatherFile : public VirtualFile {
public:
    int getattr(struct stat* stbuf) override {
        std::string data = demo;
        stbuf->st_mode = S_IFREG | 0444;
        stbuf->st_nlink = 1;
        stbuf->st_size = data.size();
        return 0;
    }

    int read(char* buf, size_t size, off_t offset) override {
        std::string content = demo;
        if (offset >= content.size()) return 0;

        size_t len = std::min(size, content.size() - offset);
        memcpy(buf, content.c_str() + offset, len);
        return len;
    }
};

#include <memory>
std::shared_ptr<VirtualFile> create_weather() {
    return std::make_shared<WeatherFile>();
}
