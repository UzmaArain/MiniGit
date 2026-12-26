// test_b.cpp
// Tests ONLY Member B's files: utils.cpp, commit.cpp, log.cpp, diff.cpp.
// It has its own main(), and it does the job of "add" by hand using utils functions,
// so you do not need any of Member A's files.
//
// Build:  g++ -std=c++17 test_b.cpp utils.cpp commit.cpp log.cpp diff.cpp -o test_b
// Run:    ./test_b
// (It works inside a folder called test_area, which it deletes and recreates.)

#include "minigit.h"

int passed = 0, failed = 0;

void check(bool condition, const string& name) {
    if (condition) { cout << "  PASS  " << name << "\n"; passed++; }
    else           { cout << "  FAIL  " << name << "\n"; failed++; }
}

// Stands in for "minigit add": saves the file content as an object and puts it in the index.
void fakeAdd(const string& path) {
    string content = readFile(path);
    string hash = hashContent(content);
    writeFile(".minigit/objects/" + hash, content);
    FileMap index = loadIndex();
    index[path] = hash;
    saveIndex(index);
}

int main() {
    // ---- set up an empty test repository ----
    fs::remove_all("test_area");
    fs::create_directories("test_area");
    fs::current_path("test_area");
    fs::create_directories(".minigit/objects");
    fs::create_directories(".minigit/commits");
    writeFile(".minigit/index", "");
    writeFile(".minigit/HEAD", "");

    cout << "\n--- utils.cpp ---\n";
    check(hashContent("hello") == hashContent("hello"), "same text gives same hash");
    check(hashContent("hello") != hashContent("hellO"), "different text gives different hash");
    check(hashContent("hello").size() == 16, "hash is 16 characters");

    writeFile("a.txt", "one\ntwo\n");
    check(readFile("a.txt") == "one\ntwo\n", "writeFile then readFile gives same text");
    check(readFile("missing.txt") == "", "readFile on missing file gives empty string");

    FileMap m;
    m["a.txt"] = "1111";
    m["my notes.txt"] = "2222";                // path with a space
    saveIndex(m);
    FileMap back = loadIndex();
    check(back.size() == 2 && back["a.txt"] == "1111" && back["my notes.txt"] == "2222",
          "saveIndex then loadIndex keeps all entries (even a path with a space)");
    saveIndex(FileMap());
    check(readHead() == "", "HEAD is empty before first commit");

    cout << "\n--- commit.cpp ---\n";
    cout << "(commit with nothing staged should print a message:)\n  ";
    cmdCommit("empty");
    check(readHead() == "", "nothing staged -> no commit created");

    writeFile("a.txt", "line one\nline two\nline three\n");
    fakeAdd("a.txt");
    cmdCommit("first commit");
    string id1 = readHead();
    check(!id1.empty(), "HEAD points to the first commit");
    check(loadIndex().empty(), "index is empty after commit");

    Commit c1 = loadCommit(id1);
    check(c1.id == id1 && c1.message == "first commit", "commit saved with correct id and message");
    check(c1.parent == "", "first commit has no parent");
    check(c1.files.count("a.txt") == 1, "first commit contains a.txt");

    writeFile("b.txt", "bee\n");
    fakeAdd("b.txt");
    cmdCommit("second commit");
    string id2 = readHead();
    Commit c2 = loadCommit(id2);
    check(id2 != id1, "second commit has a different id");
    check(c2.parent == id1, "second commit's parent is the first commit");
    check(c2.files.size() == 2, "second commit still tracks a.txt and adds b.txt");

    check(loadCommit("doesnotexist").id == "", "loading an unknown commit gives empty id");

    cout << "\n--- log.cpp (read the output yourself) ---\n";
    cmdLog();
    cout << "(expected: 'second commit' first, then 'first commit')\n";

    cout << "\n--- diff.cpp (read the output yourself) ---\n";
    writeFile("a.txt", "line one\nline 2 (edited)\nline three\nline four\n");
    cout << "Edited a.txt. Expected: '-line two', '+line 2 (edited)', '+line four'\n";
    cmdDiff("a.txt");

    cout << "\nUnchanged file. Expected: 'No changes.'\n";
    cmdDiff("b.txt");

    cout << "\nMissing file. Expected: error message\n";
    cmdDiff("nope.txt");

    // ---- summary ----
    cout << "\n=====================\n";
    cout << "Passed: " << passed << "   Failed: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}
