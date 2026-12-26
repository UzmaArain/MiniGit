#include "minigit.h"
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

// ---------- minigit restore <commit> <file> ----------
void cmdRestore(const std::string& id, const std::string& rawPath) {
    // 1. Load the commit. A wrong ID must give an error, not a crash.
    Commit c;
    try {
        c = loadCommit(id);
    } catch (...) {
        c = Commit();
    }
    if (c.id.empty() && c.files.empty()) {
        std::cerr << "Error: commit not found: " << id << "\n";
        return;
    }

    // 2. Find the file inside that commit.
    std::string path = fs::path(rawPath).lexically_normal().generic_string();
    auto it = c.files.find(path);
    if (it == c.files.end()) {
        std::cerr << "Error: " << path << " is not in commit " << id << "\n";
        return;
    }

    // 3. Find the saved content.
    std::string objectPath = ".minigit/objects/" + it->second;
    if (!fs::exists(objectPath)) {
        std::cerr << "Error: saved content is missing for " << path << "\n";
        return;
    }

    // 4. Warn if we are about to overwrite different content.
    if (fs::exists(path) && hashContent(readFile(path)) != it->second) {
        std::cout << "Warning: " << path
                  << " has unsaved changes. They will be overwritten.\n";
    }

    // 5. Copy the old version back (create folders if needed).
    fs::path parent = fs::path(path).parent_path();
    if (!parent.empty()) fs::create_directories(parent);
    writeFile(path, readFile(objectPath));

    std::cout << "Restored " << path << " from commit " << id << "\n";
}