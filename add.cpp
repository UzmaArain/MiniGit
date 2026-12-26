#include "minigit.h"
#include <filesystem>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

// loadIndex() and saveIndex() live in utils.cpp, so they are not repeated here.

// ---------- minigit add <file> ----------
void cmdAdd(const std::string& rawPath) {
    if (!fs::exists(rawPath)) {
        std::cerr << "Error: file not found: " << rawPath << "\n";
        return;
    }
    if (fs::is_directory(rawPath)) {
        std::cerr << "Error: " << rawPath << " is a folder. Add files one by one.\n";
        return;
    }

    // "./a.txt" and "a.txt" must be the same key everywhere.
    std::string path = fs::path(rawPath).lexically_normal().generic_string();
    if (path == ".minigit" || path.rfind(".minigit/", 0) == 0) {
        std::cerr << "Error: cannot add files from inside .minigit\n";
        return;
    }

    std::string content = readFile(path);
    std::string hash = hashContent(content);

    // Save the content, named by its hash.
    writeFile(".minigit/objects/" + hash, content);

    FileMap index = loadIndex();

    // What did the last commit have for this file?
    std::string head = readHead();
    FileMap committed;
    if (!head.empty()) committed = loadCommit(head).files;

    auto it = committed.find(path);
    if (it != committed.end() && it->second == hash) {
        // Same as the last commit: nothing to stage (and unstage if needed).
        index.erase(path);
        std::cout << path << " is unchanged since the last commit. Not staged.\n";
    } else {
        index[path] = hash;
        std::cout << "Staged: " << path << "\n";
    }

    saveIndex(index);
}