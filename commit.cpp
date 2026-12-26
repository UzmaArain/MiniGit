// commit.cpp
// minigit commit "message" : saves the staged files as a new snapshot.
//
// A commit stores the FULL list of tracked files (path -> hash), not only the
// staged ones. So we copy the parent's list and then apply the staged files.

#include "minigit.h"
#include <ctime>

// Returns the current date and time as text, e.g. "2026-12-21 14:30:05"
static string currentTime() {
    time_t now = time(nullptr);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

void cmdCommit(const string& message) {
    // 1. Read the staging area. If it is empty there is nothing to save.
    FileMap index = loadIndex();
    if (index.empty()) {
        cout << "Nothing to commit (no staged files). Use: minigit add <file>\n";
        return;
    }

    // 2. Start the new commit from the previous one (if there is one).
    Commit c;
    c.parent  = readHead();                    // "" for the very first commit
    c.time    = currentTime();
    c.message = message;

    if (!c.parent.empty()) {
        Commit parent = loadCommit(c.parent);
        c.files = parent.files;                // copy every file the parent tracked
    }

    // 3. Apply the staged files on top (new files are added, changed files are replaced).
    for (const auto& entry : index) {
        c.files[entry.first] = entry.second;   // path -> hash
    }

    // 4. Make a unique ID by hashing everything about this commit.
    string all = c.parent + c.time + c.message;
    for (const auto& entry : c.files) {
        all += entry.first + entry.second;
    }
    c.id = hashContent(all);

    // 5. Save the commit, move HEAD to it, and empty the staging area.
    saveCommit(c);
    writeFile(".minigit/HEAD", c.id);
    saveIndex(FileMap());                      // empty map = empty index

    cout << "[" << c.id << "] " << c.message << "\n";
    cout << index.size() << " file(s) committed.\n";
}
