#include "virtual_file.hpp"
#include <string>

void notify(std::string title, std::string msg) {
    std::string cmd = "notify-send -a \"NekoFS\" \"" + title + "\" \"" + msg + "\"";
    system(cmd.c_str());
}
