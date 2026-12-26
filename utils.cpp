// utils.cpp
// Helper functions used by every command:
// hashing, reading/writing files, and loading/saving the index, HEAD and commits.

#include "minigit.h"
#include <iomanip>   // setw, setfill (for printing the hash)

// ---------------------------------------------------------------
// hashContent: turns any text into a 16-character hash.
// Uses FNV-1a (a simple, well-known hash):
//   start with a big constant, then for every character
//   XOR it in and multiply by a prime number.
// Same text -> same hash. Different text -> (almost always) different hash.
// ---------------------------------------------------------------
string hashContent(const string& data) {
    unsigned long long h = 14695981039346656037ULL;   // FNV offset basis
    for (unsigned char c : data) {
        h ^= c;                    // mix the character in
        h *= 1099511628211ULL;     // FNV prime
    }
    stringstream ss;
    ss << hex << setw(16) << setfill('0') << h;       // print as 16 hex digits
    return ss.str();
}

// ---------------------------------------------------------------
// readFile: returns the whole content of a file as one string.
// Returns "" if the file cannot be opened.
// ---------------------------------------------------------------
string readFile(const string& path) {
    ifstream in(path, ios::binary);
    if (!in) return "";
    stringstream ss;
    ss << in.rdbuf();              // copy the entire file into the stream
    return ss.str();
}

// ---------------------------------------------------------------
// writeFile: writes a string into a file (replaces old content).
// Creates the folder first if it does not exist.
// ---------------------------------------------------------------
void writeFile(const string& path, const string& data) {
    fs::path p(path);
    if (p.has_parent_path()) {
        fs::create_directories(p.parent_path());
    }
    ofstream out(path, ios::binary);
    out << data;
}

// ---------------------------------------------------------------
// loadIndex: reads .minigit/index into a FileMap.
// Each line in the file looks like:   <hash> <path>
// ---------------------------------------------------------------
FileMap loadIndex() {
    FileMap index;
    ifstream in(".minigit/index");
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        size_t space = line.find(' ');              // first space splits hash and path
        if (space == string::npos) continue;        // bad line, skip it
        string hash = line.substr(0, space);
        string path = line.substr(space + 1);       // path may contain spaces
        index[path] = hash;
    }
    return index;
}

// ---------------------------------------------------------------
// saveIndex: writes a FileMap to .minigit/index (one "<hash> <path>" per line).
// ---------------------------------------------------------------
void saveIndex(const FileMap& index) {
    string data;
    for (const auto& entry : index) {               // entry.first = path, entry.second = hash
        data += entry.second + " " + entry.first + "\n";
    }
    writeFile(".minigit/index", data);
}

// ---------------------------------------------------------------
// readHead: returns the ID of the latest commit.
// Returns "" if there are no commits yet.
// ---------------------------------------------------------------
string readHead() {
    string head = readFile(".minigit/HEAD");
    // remove trailing newline / spaces
    while (!head.empty() && (head.back() == '\n' || head.back() == '\r' || head.back() == ' ')) {
        head.pop_back();
    }
    return head;
}

// ---------------------------------------------------------------
// Commit file format (.minigit/commits/<id>):
//   line 1: parent commit ID (empty line for the first commit)
//   line 2: time
//   line 3: message
//   line 4 onwards: <hash> <path>   (one per tracked file)
// ---------------------------------------------------------------

// saveCommit: writes a Commit struct to .minigit/commits/<id>
void saveCommit(const Commit& c) {
    string data;
    data += c.parent + "\n";
    data += c.time + "\n";
    data += c.message + "\n";
    for (const auto& entry : c.files) {
        data += entry.second + " " + entry.first + "\n";
    }
    writeFile(".minigit/commits/" + c.id, data);
}

// loadCommit: reads .minigit/commits/<id> back into a Commit struct.
Commit loadCommit(const string& id) {
    Commit c;
    c.id = id;
    ifstream in(".minigit/commits/" + id);
    if (!in) {
        c.id = "";                  // empty id means "commit not found"
        return c;
    }
    getline(in, c.parent);
    getline(in, c.time);
    getline(in, c.message);

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        size_t space = line.find(' ');
        if (space == string::npos) continue;
        c.files[line.substr(space + 1)] = line.substr(0, space);
    }
    return c;
}