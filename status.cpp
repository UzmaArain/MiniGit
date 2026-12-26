#include "minigit.h"
#include <filesystem>
#include <iostream>
#include <set>
#include <vector>

namespace fs = std::filesystem;

// Collect every regular file in the working folder, skipping .minigit.
static void collectWorkingFiles(std::set<std::string>& out) {
    fs::recursive_directory_iterator it(".", fs::directory_options::skip_permission_denied);
    fs::recursive_directory_iterator end;
    for (; it != end; ++it) {
        if (it->path().filename() == ".minigit") {
            it.disable_recursion_pending();
            continue;
        }
        if (it->is_regular_file()) {
            out.insert(it->path().lexically_normal().generic_string());
        }
    }
}

static void printSection(const std::string& title, const std::vector<std::string>& names) {
    if (names.empty()) return;
    std::cout << title << ":\n";
    for (const auto& n : names) std::cout << "    " << n << "\n";
    std::cout << "\n";
}

// ---------- minigit status ----------
void cmdStatus() {
    FileMap index = loadIndex();

    std::string head = readHead();
    FileMap committed;
    if (!head.empty()) committed = loadCommit(head).files;

    std::set<std::string> working;
    collectWorkingFiles(working);

    // One sorted set with every file name we know about.
    std::set<std::string> all;
    for (const auto& e : index) all.insert(e.first);
    for (const auto& e : committed) all.insert(e.first);
    for (const auto& n : working) all.insert(n);

    std::vector<std::string> staged, modified, untracked, deleted;

    for (const auto& name : all) {
        auto inIndex = index.find(name);
        auto inCommit = committed.find(name);
        bool isStaged = (inIndex != index.end());
        bool isTracked = isStaged || (inCommit != committed.end());
        bool exists = working.count(name) > 0;

        if (isStaged) staged.push_back(name);

        if (!isTracked) {
            if (exists) untracked.push_back(name);
            continue;
        }
        if (!exists) {
            deleted.push_back(name);
            continue;
        }

        // Compare with the staged hash if there is one, else the committed hash.
        std::string current = hashContent(readFile(name));
        const std::string& expected = isStaged ? inIndex->second : inCommit->second;
        if (current != expected) modified.push_back(name);
    }

    if (staged.empty() && modified.empty() && untracked.empty() && deleted.empty()) {
        std::cout << "Nothing to report. Working folder is clean.\n";
        return;
    }

    printSection("Staged (will be in the next commit)", staged);
    printSection("Modified (changed since last add/commit)", modified);
    printSection("Deleted (tracked but missing)", deleted);
    printSection("Untracked (not added yet)", untracked);
}