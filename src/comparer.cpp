#include "comparer.hpp"

namespace sentinel {

const char* to_string(ChangeType t) {
    switch (t) {
        case ChangeType::Modified: return "MODIFIED";
        case ChangeType::New:      return "NEW";
        case ChangeType::Deleted:  return "DELETED";
    }
    return "UNKNOWN";
}

std::vector<Change> compare(const Snapshot& baseline, const Snapshot& current) {
    std::vector<Change> changes;

    // Pass 1: everything in the current state
    for (const auto& [path, rec] : current) {
        auto it = baseline.find(path);
        if (it == baseline.end()) {
            changes.push_back({ChangeType::New, path});
        } else if (it->second.sha256 != rec.sha256) {
            changes.push_back({ChangeType::Modified, path});
        }
    }

    // Pass 2: anything in the baseline that is no longer there
    for (const auto& [path, rec] : baseline) {
        if (current.find(path) == current.end()) {
            changes.push_back({ChangeType::Deleted, path});
        }
    }
    return changes;
}

}  // namespace sentinel