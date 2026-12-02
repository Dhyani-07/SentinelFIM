#include <spdlog/spdlog.h>

#include <filesystem>
#include <iostream>
#include <string>

#include "baseline.hpp"
#include "comparer.hpp"
#include "scanner.hpp"

namespace fs = std::filesystem;

static void print_usage() {
    std::cout << "SentinelFIM\n"
                 "Usage:\n"
                 "  sentinel baseline <folder> [baseline.json]\n"
                 "  sentinel check    <folder> [baseline.json]\n";
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        print_usage();
        return 1;
    }

    const std::string command = argv[1];
    const fs::path folder = argv[2];
    const fs::path baseline_file =
        (argc >= 4) ? fs::path(argv[3]) : fs::path("baseline.json");

    std::error_code ec;
    if (!fs::is_directory(folder, ec)) {
        spdlog::error("Not a folder: {}", folder.string());
        return 1;
    }

    try {
        if (command == "baseline") {
            spdlog::info("Scanning {} ...", folder.string());
            const auto snapshot = sentinel::scan_directory(folder);
            sentinel::save_baseline(snapshot, folder, baseline_file);
            spdlog::info("Hashed {} files -> {}", snapshot.size(),
                         baseline_file.string());
            return 0;
        }

        if (command == "check") {
            const auto trusted = sentinel::load_baseline(baseline_file);
            spdlog::info("Loaded baseline: {} files", trusted.size());

            const auto current = sentinel::scan_directory(folder);
            const auto changes = sentinel::compare(trusted, current);

            if (changes.empty()) {
                spdlog::info("OK: no changes detected.");
                return 0;
            }
            for (const auto& c : changes) {
                spdlog::warn("[{}] {}", sentinel::to_string(c.type), c.path);
            }
            spdlog::warn("{} change(s) detected.", changes.size());
            return 3;
        }

        print_usage();
        return 1;
    } catch (const std::exception& e) {
        spdlog::error("Fatal: {}", e.what());
        return 2;
    }
}