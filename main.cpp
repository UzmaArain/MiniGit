#include "minigit.h"
#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

static void printUsage() {
    std::cout << "Usage:\n"
              << "  minigit init\n"
              << "  minigit add <file>\n"
              << "  minigit commit \"message\"\n"
              << "  minigit status\n"
              << "  minigit log\n"
              << "  minigit diff <file>\n"
              << "  minigit restore <commit> <file>\n";
}

// Every command except init needs an existing repository.
static bool requireRepo() {
    if (!fs::exists(".minigit")) {
        std::cerr << "Error: not a minigit repository. Run 'minigit init' first.\n";
        return false;
    }
    return true;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }

    std::string cmd = argv[1];

    if (cmd == "init") {
        cmdInit();
        return 0;
    }

    if (cmd == "add" || cmd == "commit" || cmd == "status" || cmd == "log" ||
        cmd == "diff" || cmd == "restore") {
        if (!requireRepo()) return 1;
    }

    if (cmd == "add") {
        if (argc != 3) { std::cerr << "Usage: minigit add <file>\n"; return 1; }
        cmdAdd(argv[2]);
    } else if (cmd == "commit") {
        if (argc != 3) { std::cerr << "Usage: minigit commit \"message\"\n"; return 1; }
        cmdCommit(argv[2]);
    } else if (cmd == "status") {
        cmdStatus();
    } else if (cmd == "log") {
        cmdLog();
    } else if (cmd == "diff") {
        if (argc != 3) { std::cerr << "Usage: minigit diff <file>\n"; return 1; }
        cmdDiff(argv[2]);
    } else if (cmd == "restore") {
        if (argc != 4) { std::cerr << "Usage: minigit restore <commit> <file>\n"; return 1; }
        cmdRestore(argv[2], argv[3]);
    } else {
        std::cerr << "Unknown command: " << cmd << "\n";
        printUsage();
        return 1;
    }
    return 0;
}