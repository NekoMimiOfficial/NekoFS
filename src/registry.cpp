#include "registry.hpp"

std::unordered_map<std::string, std::shared_ptr<VirtualFile>> files;
std::unordered_map<std::string, bool> directories;
std::unordered_map<std::string, ModuleCreator> module_handlers;
