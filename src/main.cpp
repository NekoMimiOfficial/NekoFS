#include "fs.hpp"
#include "registry.hpp"
#include "modules.hpp"
#include <curl/curl.h>

int main(int argc, char* argv[]) {
    curl_global_init(CURL_GLOBAL_DEFAULT);

    directories["/net"] = true;
    directories["/sys"] = true;
    directories["/net/upload"] = true;
    directories["/sys/convert"] = true;

    files["/net/meme"] = create_meme();

    files["/sys/weather"] = create_weather();
    files["/sys/toast"] = create_toast();
    files["/sys/time"] = create_time();

    module_handlers["/net/upload/"] = uguu_create;
    module_handlers["/sys/convert/"] = media_convert_create;

    return fuse_main(argc, argv, &ops, NULL);
}
