// log.cpp
// minigit log : prints the commit history, newest first.
//
// Commits form a linked list: each commit stores its parent's ID.
// We start at HEAD (the newest commit) and keep following "parent"
// until the parent is empty (the first commit).

#include "minigit.h"
#include <algorithm>   // sort

void cmdLog() {
    string id = readHead();

    if (id.empty()) {
        cout << "No commits yet.\n";
        return;
    }

    while (!id.empty()) {
        Commit c = loadCommit(id);
        if (c.id.empty()) {                    // commit file missing, stop safely
            cout << "Error: commit " << id << " not found.\n";
            break;
        }

        cout << "commit  " << c.id << "\n";
        cout << "Date:   " << c.time << "\n";
        cout << "Message: " << c.message << "\n";

        // List the files in this snapshot, sorted by name.
        vector<string> names;
        for (const auto& entry : c.files) {
            names.push_back(entry.first);
        }
        sort(names.begin(), names.end());

        cout << "Files:  ";
        for (size_t i = 0; i < names.size(); i++) {
            cout << (i ? ", " : "") << names[i];
        }
        cout << "\n\n";

        id = c.parent;                         // move to the previous commit
    }
}
