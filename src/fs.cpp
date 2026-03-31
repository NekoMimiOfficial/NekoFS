#include "fs.hpp"
#include "registry.hpp"
#include "modules.hpp"
#include <cstring>

static int op_getattr(const char* path, struct stat* stbuf, struct fuse_file_info*) {
    memset(stbuf, 0, sizeof(struct stat));
    std::string p = path;

    if (p == "/" || directories.count(p)) {
        stbuf->st_mode = S_IFDIR | 0755;
        stbuf->st_nlink = 2;
        return 0;
    }

    auto it = files.find(p);
    if (it != files.end()) return it->second->getattr(stbuf);

    return -ENOENT;
}

static int op_readdir(const char* path, void* buf, fuse_fill_dir_t filler,
                      off_t, struct fuse_file_info*, enum fuse_readdir_flags) {
    filler(buf, ".", NULL, 0, (fuse_fill_dir_flags)0);
    filler(buf, "..", NULL, 0, (fuse_fill_dir_flags)0);

    std::string base = path;
    if (base.back() != '/') base += '/';

    for (auto const& [dir_path, exists] : directories) {
        if (dir_path.rfind(base, 0) == 0 && dir_path != path) {
            std::string name = dir_path.substr(base.length());
            if (name.find('/') == std::string::npos)
                filler(buf, name.c_str(), NULL, 0, (fuse_fill_dir_flags)0);
        }
    }

    for (auto const& [file_path, file_ptr] : files) {
        if (file_path.rfind(base, 0) == 0) {
            std::string name = file_path.substr(base.length());
            if (name.find('/') == std::string::npos)
                filler(buf, name.c_str(), NULL, 0, (fuse_fill_dir_flags)0);
        }
    }

    return 0;
}

static int op_read(const char* path, char* buf, size_t size, off_t offset, struct fuse_file_info*) {
    auto it = files.find(path);
    if (it != files.end()) return it->second->read(buf, size, offset);
    return -ENOENT;
}

static int op_write(const char* path, const char* buf, size_t size, off_t offset, struct fuse_file_info*) {
    auto it = files.find(path);
    if (it != files.end()) return it->second->write(buf, size, offset);
    return -ENOENT;
}

static int op_release(const char* path, struct fuse_file_info*) {
    auto it = files.find(path);
    if (it != files.end())
        return it->second->release();
    return 0;
}

static int op_create(const char* path, mode_t, struct fuse_file_info*) {
    std::string p(path);

    for (auto const& [prefix, create_fn] : module_handlers) {
        if (p.rfind(prefix, 0) == 0) {
            std::string final_path;
            auto file_ptr = create_fn(p, final_path);

            if (file_ptr) {
                files[final_path] = file_ptr;
                return 0;
            }
        }
    }

    return -ENOENT;
}

static int op_statfs(const char* path, struct statvfs* st) {
    st->f_bsize = 4096;
    st->f_frsize = 4096;
    st->f_blocks = 1024 * 1024 * 1024;
    st->f_bfree = 1024 * 1024 * 1024;
    st->f_bavail = 1024 * 1024 * 1024;
    st->f_files = 1000000;
    st->f_ffree = 1000000;
    st->f_favail = 1000000;
    st->f_fsid = 1234;
    st->f_flag = ST_NOSUID;
    st->f_namemax = 255;
    return 0;
}

const struct fuse_operations ops = []{
    struct fuse_operations o{};
    o.getattr = op_getattr;
    o.readdir = op_readdir;
    o.read = op_read;
    o.write = op_write;
    o.release = op_release;
    o.create = op_create;
    o.statfs = op_statfs;
    return o;
}();
