#pragma once
#include <unordered_map>
#include <memory>
#include <string>
#include "virtual_file.hpp"

typedef std::shared_ptr<VirtualFile> (*ModuleCreator)(const std::string& path, std::string& out_final_path);

extern std::unordered_map<std::string, std::shared_ptr<VirtualFile>> files;
extern std::unordered_map<std::string, bool> directories;
extern std::unordered_map<std::string, ModuleCreator> module_handlers;
