#include "virtual_file.hpp"
#include "registry.hpp"
#include <string>
#include <cstring>
#include <cstdlib>
#include <algorithm>
#include <memory>
#include <iostream>
#include <unordered_map>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

static size_t write_callback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

static std::string upload_data(const std::string& data, const std::string& filename) {
    CURL* curl = curl_easy_init();
    std::string response;
    std::string final_url = "";

    if (!curl) return "";

    const std::string upload_url = "https://uguu.se/upload.php";

    curl_mime* mime = curl_mime_init(curl);
    curl_mimepart* part = curl_mime_addpart(mime);

    curl_mime_name(part, "files[]");

    curl_mime_data(part, data.data(), data.size());
    curl_mime_filename(part, filename.c_str());

    struct curl_slist* headers = NULL;
    headers = curl_slist_append(headers, "User-Agent: Mozilla/5.0 (FUSE-Filesystem/1.0)");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    curl_easy_setopt(curl, CURLOPT_URL, upload_url.c_str());
    curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    CURLcode res = curl_easy_perform(curl);

    if (res == CURLE_OK) {
        try {
            auto j = json::parse(response);

            if (j.value("success", false) && j.contains("files") && !j["files"].empty()) {
                final_url = j["files"][0].value("url", "");
            }
        } catch (json::parse_error& e) {}
    }

    curl_mime_free(mime);
    curl_easy_cleanup(curl);

    std::cout << final_url << std::endl;

    if (final_url.empty()) return "https://nekomimi.tilde.team/res/misc/nIRCirc.png";

    if (final_url.back() != '\n')
        final_url += '\n';

    return final_url;
}

struct SharedUploadState {
    std::string buffer;
    std::string url;
    bool uploaded = false;
};

class TransferFile : public VirtualFile {
private:
    std::shared_ptr<SharedUploadState> state;
    std::string filename;
    bool is_meta;

public:
    TransferFile(std::shared_ptr<SharedUploadState> s, const std::string& name, bool meta)
    : state(s), filename(name), is_meta(meta) {}

    int getattr(struct stat* stbuf) override {
        memset(stbuf, 0, sizeof(struct stat));
        stbuf->st_mode = S_IFREG | 0666;
        stbuf->st_nlink = 1;

        if (is_meta && state->uploaded) {
            stbuf->st_size = state->url.size();
        } else {
            stbuf->st_size = state->buffer.size();
        }
        return 0;
    }

    int write(const char* buf, size_t size, off_t offset) override {
        if (state->uploaded) return -EACCES;

        if (offset + size > state->buffer.size())
            state->buffer.resize(offset + size);

        memcpy(&state->buffer[offset], buf, size);
        return size;
    }

    int read(char* buf, size_t size, off_t offset) override {
        const std::string& data = (is_meta && state->uploaded) ? state->url : state->buffer;

        if (offset >= (off_t)data.size()) return 0;
        size_t len = std::min(size, data.size() - (size_t)offset);
        memcpy(buf, data.data() + offset, len);
        return len;
    }

    int release() override {
        if (state->buffer.empty() || state->uploaded) return 0;

        std::string result = upload_data(state->buffer, filename);

        if (!result.empty()) {
            state->url = result;

            notify("Upload", "File uploaded:\n" + result);
        } else {
            state->url = "error\n";
        }

        state->uploaded = true;
        state->buffer.shrink_to_fit();
        return 0;
    }
};

std::shared_ptr<VirtualFile> uguu_create(const std::string& path, std::string& out_final_path) {
    auto state = std::make_shared<SharedUploadState>();

    size_t last_slash = path.find_last_of('/');
    std::string short_name = (last_slash == std::string::npos) ? path : path.substr(last_slash + 1);

    std::string meta_path;
    size_t last_dot = path.find_last_of('.');
    if (last_dot != std::string::npos && last_dot > last_slash) {
        meta_path = path.substr(0, last_dot) + "_meta.txt";
    } else {
        meta_path = path + "_meta.txt";
    }

    files[meta_path] = std::make_shared<TransferFile>(state, short_name, true);

    out_final_path = path;
    return std::make_shared<TransferFile>(state, short_name, false);
}
