#pragma once
#include <string>
#include <vector>

#include "scanner.hpp"

namespace sentinel {

enum class ChangeType { Modified, New, Deleted };

struct Change {
    ChangeType type;
    std::string path;
};

// Compares the trusted baseline against the current state.
std::vector<Change> compare(const Snapshot& baseline, const Snapshot& current);

const char* to_string(ChangeType t);

}  // namespace sentinel