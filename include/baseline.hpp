#pragma once
#include <filesystem>

#include "scanner.hpp"

namespace sentinel {

void save_baseline(const Snapshot& snap, const std::filesystem::path& root,
                   const std::filesystem::path& out_file);

// Reads a baseline file back into a Snapshot.
// Throws std::runtime_error if the file is missing or malformed.
Snapshot load_baseline(const std::filesystem::path& in_file);

}  // namespace sentinel