#include "virtual_file.hpp"
#include <cstdlib>
#include <string>

class ToastFile : public VirtualFile {
public:
    int getattr(struct stat* stbuf) override {
        stbuf->st_mode = S_IFREG | 0222;
        stbuf->st_nlink = 1;
        return 0;
    }

    int write(const char* buf, size_t size, off_t) override {
        std::string msg(buf, size);
        notify("Toast", msg);
        return size;
    }
};

#include <memory>
std::shared_ptr<VirtualFile> create_toast() {
    return std::make_shared<ToastFile>();
}
