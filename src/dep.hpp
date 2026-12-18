#pragma once

#include "cmake-options.hpp"
#include <filesystem>
#include <variant>

namespace dip {

struct origin_git_repo           { std::pmr::string url; std::pmr::string commit; };
struct origin_git_tracked_branch { std::pmr::string url; std::pmr::string branch; std::pmr::string commit; };
struct origin_url                { std::pmr::string url; std::pmr::string md5; };
// A directory on this machine, from a 'path' key in a registry. `written` is the path as it appears in the registry
// (it can be relative, to the directory which contains the registry's .dip directory), and `resolved` is where it is.
struct origin_local_dir          { std::pmr::string written; std::filesystem::path resolved; };

using origin = std::variant<std::filesystem::path, origin_git_repo, origin_git_tracked_branch, origin_url, origin_local_dir>;

struct dep {
	std::pmr::string name;
	std::pmr::vector<std::pmr::string> package_names;
	dip::origin origin;
	dip::cmake_options cmake_options;
};

} // dip
