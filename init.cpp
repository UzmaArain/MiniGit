#include "minigit.h"
#include <filesystem>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

// minigit init: creates the .minigit repository structure.
void cmdInit() {
    if (fs::exists(".minigit")) {
        std::cout << "A minigit repository already exists here. Nothing changed.\n";
        return;
    }

    try {
        fs::create_directory(".minigit");
        fs::create_directory(".minigit/objects");
        fs::create_directory(".minigit/commits");

        // Empty index and empty HEAD (no commits yet).
        std::ofstream index(".minigit/index");
        std::ofstream head(".minigit/HEAD");
        if (!index || !head) {
            std::cerr << "Error: could not create index or HEAD file.\n";
            return;
        }
    } catch (const fs::filesystem_error& e) {
        std::cerr << "Error: could not create repository: " << e.what() << "\n";
        return;
    }

    std::cout << "Initialized empty minigit repository in .minigit/\n";
}