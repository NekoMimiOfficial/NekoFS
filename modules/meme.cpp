#include "virtual_file.hpp"
#include "http.hpp"
#include <cstring>
#include <algorithm>
#include <string>
#include <memory>

class QuoteFile : public VirtualFile {
private:
    std::string cached_content;
    bool fetched = false;

    void ensure_fetched() {
        if (!fetched) {
            cached_content = http_get("https://v2.jokeapi.dev/joke/Programming?format=txt");
            if (cached_content.empty()) {
                cached_content = "error\n";
            } else if (cached_content.back() != '\n') {
                cached_content += '\n';
            }
            fetched = true;
        }
    }

public:
    int getattr(struct stat* stbuf) override {
        ensure_fetched();
        memset(stbuf, 0, sizeof(struct stat));
        stbuf->st_mode = S_IFREG | 0444;
        stbuf->st_nlink = 1;
        stbuf->st_size = cached_content.size();
        return 0;
    }

    int read(char* buf, size_t size, off_t offset) override {
        ensure_fetched();

        if (offset >= (off_t)cached_content.size())
            return 0;

        size_t available = cached_content.size() - (size_t)offset;
        size_t len = std::min(size, available);

        memcpy(buf, cached_content.c_str() + offset, len);
        return len;
    }

    int release() override {
        fetched = false;
        cached_content.clear();
        return 0;
    }
};

std::shared_ptr<VirtualFile> create_meme() {
    return std::make_shared<QuoteFile>();
}
