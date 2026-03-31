#include "virtual_file.hpp"
#include "registry.hpp"
#include <string>
#include <cstring>
#include <cstdlib>
#include <algorithm>
#include <memory>
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <unordered_map>
#include <vector>

static std::string convert_media(const std::string& input_data, const std::string& target_ext) {
    char in_tmpl[] = "/tmp/neko_in_XXXXXX";
    int fd = mkstemp(in_tmpl);
    if (fd == -1) return "";

    ::write(fd, input_data.data(), input_data.size());
    close(fd);

    std::string temp_in(in_tmpl);
    std::string temp_out = temp_in + target_ext;

    std::string cmd = "ffmpeg -i " + temp_in + " -y -hide_banner -loglevel error " + temp_out + " 2>/dev/null";
    system(cmd.c_str());

    std::string out_data;
    std::ifstream ifs(temp_out, std::ios::binary);
    if (ifs) {
        out_data.assign((std::istreambuf_iterator<char>(ifs)),
                        (std::istreambuf_iterator<char>()));
    }

    unlink(temp_in.c_str());
    unlink(temp_out.c_str());
    return out_data;
}

struct SharedConvertState {
    std::string original_buffer;
    std::unordered_map<std::string, std::string> converted_buffers;
    bool converted = false;
};

class ConvertFile : public VirtualFile {
private:
    std::shared_ptr<SharedConvertState> state;
    std::string my_ext;
    bool is_original;
    std::vector<std::string> target_formats;

public:
    ConvertFile(std::shared_ptr<SharedConvertState> s, const std::string& ext, bool orig, const std::vector<std::string>& formats)
    : state(s), my_ext(ext), is_original(orig), target_formats(formats) {}

    int getattr(struct stat* stbuf) override {
        memset(stbuf, 0, sizeof(struct stat));
        stbuf->st_mode = S_IFREG | (is_original ? 0666 : 0444);
        stbuf->st_nlink = 1;

        if (is_original) {
            stbuf->st_size = state->original_buffer.size();
        } else if (state->converted) {
            stbuf->st_size = state->converted_buffers[my_ext].size();
        } else {
            stbuf->st_size = 0;
        }
        return 0;
    }

    int write(const char* buf, size_t size, off_t offset) override {
        if (!is_original || state->converted) return -EACCES;
        if (offset + size > state->original_buffer.size())
            state->original_buffer.resize(offset + size);
        memcpy(&state->original_buffer[offset], buf, size);
        return size;
    }

    int read(char* buf, size_t size, off_t offset) override {
        const std::string* data_ptr = (is_original) ? &state->original_buffer : &state->converted_buffers[my_ext];
        if (!is_original && !state->converted) return 0;

        if (offset >= (off_t)data_ptr->size()) return 0;
        size_t len = std::min(size, data_ptr->size() - (size_t)offset);
        memcpy(buf, data_ptr->data() + offset, len);
        return len;
    }

    int release() override {
        if (!is_original || state->original_buffer.empty() || state->converted) return 0;

        for (const auto& target_ext : target_formats) {
            if (target_ext != my_ext) {
                state->converted_buffers[target_ext] = convert_media(state->original_buffer, target_ext);
            }
        }
        state->converted = true;

        notify("Convert", "Conversion jobs finished.");

        return 0;
    }
};

enum class MediaCategory { IMAGE, AUDIO, VIDEO, UNKNOWN };

MediaCategory get_category(const std::string& ext) {
    static std::unordered_map<std::string, MediaCategory> cat_map = {
        {".jpg", MediaCategory::IMAGE}, {".png", MediaCategory::IMAGE}, {".webp", MediaCategory::IMAGE}, {".gif", MediaCategory::IMAGE}, {".tiff", MediaCategory::IMAGE}, {".bmp", MediaCategory::IMAGE},
        {".mp3", MediaCategory::AUDIO}, {".wav", MediaCategory::AUDIO}, {".flac", MediaCategory::AUDIO}, {".ogg", MediaCategory::AUDIO},
        {".mp4", MediaCategory::VIDEO}, {".mkv", MediaCategory::VIDEO}, {".avi", MediaCategory::VIDEO}
    };
    return cat_map.count(ext) ? cat_map[ext] : MediaCategory::UNKNOWN;
}

std::shared_ptr<VirtualFile> media_convert_create(const std::string& path, std::string& out_final_path) {
    auto shared_state = std::make_shared<SharedConvertState>();

    size_t last_dot = path.find_last_of('.');
    std::string base_path = (last_dot != std::string::npos) ? path.substr(0, last_dot) : path;
    std::string orig_ext = (last_dot != std::string::npos) ? path.substr(last_dot) : "";
    std::transform(orig_ext.begin(), orig_ext.end(), orig_ext.begin(), ::tolower);

    std::vector<std::string> targets;
    MediaCategory cat = get_category(orig_ext);

    if (cat == MediaCategory::IMAGE) targets = {".webp", ".png", ".jpg", ".gif", ".tiff", ".bmp"};
    else if (cat == MediaCategory::AUDIO) targets = {".mp3", ".wav", ".ogg", ".flac"};
    else if (cat == MediaCategory::VIDEO) targets = {".mp4", ".mkv"};

    for (const auto& ext : targets) {
        if (ext != orig_ext) {
            files[base_path + ext] = std::make_shared<ConvertFile>(shared_state, ext, false, targets);
        }
    }

    out_final_path = path;
    return std::make_shared<ConvertFile>(shared_state, orig_ext, true, targets);
}
