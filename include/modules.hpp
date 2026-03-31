#pragma once
#include <memory>
#include <string>
#include "virtual_file.hpp"

std::shared_ptr<VirtualFile> create_meme();
std::shared_ptr<VirtualFile> create_weather();
std::shared_ptr<VirtualFile> create_toast();
std::shared_ptr<VirtualFile> create_time();
std::shared_ptr<VirtualFile> uguu_create(const std::string& path, std::string& out_final_path);
std::shared_ptr<VirtualFile> media_convert_create(const std::string& path, std::string& out_final_path);
