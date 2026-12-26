// diff.cpp
// minigit diff <file> : shows which lines were removed (-) and added (+).
//
// Compares the file in your folder (NEW) with its saved version (OLD):
//   - the staged version if the file is staged,
//   - otherwise the version in the latest commit.
//
// Algorithm: Longest Common Subsequence (LCS) on lines, using dynamic programming.
// Lines in the LCS are unchanged; everything else is a removal or an addition.

#include "minigit.h"
#include <algorithm>   // max

// Splits text into a list of lines.
static vector<string> splitLines(const string& text) {
    vector<string> lines;
    stringstream ss(text);
    string line;
    while (getline(ss, line)) {
        lines.push_back(line);
    }
    return lines;
}

void cmdDiff(const string& path) {
    // 1. The current file must exist.
    if (!fs::exists(path)) {
        cout << "Error: file '" << path << "' does not exist.\n";
        return;
    }

    // 2. Find the OLD version: staged first, then latest commit.
    string oldHash;
    FileMap index = loadIndex();
    if (index.count(path)) {
        oldHash = index[path];
    } else {
        string head = readHead();
        if (!head.empty()) {
            Commit c = loadCommit(head);
            if (c.files.count(path)) {
                oldHash = c.files[path];
            }
        }
    }

    if (oldHash.empty()) {
        cout << "'" << path << "' is not tracked yet. Use: minigit add " << path << "\n";
        return;
    }

    // add.cpp saves each file's content as .minigit/objects/<hash>
    string oldText = readFile(".minigit/objects/" + oldHash);
    string newText = readFile(path);

    vector<string> a = splitLines(oldText);    // old lines
    vector<string> b = splitLines(newText);    // new lines
    int n = a.size();
    int m = b.size();

    // 3. Build the LCS table.
    //    dp[i][j] = length of the longest common subsequence of a[i..] and b[j..]
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = n - 1; i >= 0; i--) {
        for (int j = m - 1; j >= 0; j--) {
            if (a[i] == b[j]) {
                dp[i][j] = dp[i + 1][j + 1] + 1;           // lines match
            } else {
                dp[i][j] = max(dp[i + 1][j], dp[i][j + 1]); // skip one line
            }
        }
    }

    // 4. Walk through the table from the top-left and print the differences.
    cout << "diff " << path << "\n";
    int i = 0, j = 0;
    bool changed = false;

    while (i < n && j < m) {
        if (a[i] == b[j]) {
            cout << "  " << a[i] << "\n";                   // unchanged
            i++; j++;
        } else if (dp[i + 1][j] >= dp[i][j + 1]) {
            cout << "- " << a[i] << "\n";                   // only in old version
            i++;
            changed = true;
        } else {
            cout << "+ " << b[j] << "\n";                   // only in new version
            j++;
            changed = true;
        }
    }
    while (i < n) { cout << "- " << a[i++] << "\n"; changed = true; }  // leftover old lines
    while (j < m) { cout << "+ " << b[j++] << "\n"; changed = true; }  // leftover new lines

    if (!changed) {
        cout << "No changes.\n";
    }
}
