// minigit.h
// Shared header: every .cpp file includes this one.
// It holds the includes, the data types and the function declarations,
// so both team members agree on the function names and parameters.

#pragma once            // stops this file being included twice

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;   // short name: fs::exists(...) instead of std::filesystem::exists(...)

// ---------------------------------------------------------------
// Data types
// ---------------------------------------------------------------

// Maps a file path to the hash of its content.
// Example: "notes.txt" -> "a3f9c21b..."
// Used for the index (staging area) and for each commit's snapshot.
// Hash map: average O(1) lookup by file name.
typedef unordered_map<string, string> FileMap;

// One saved snapshot (a node in the commit history).
struct Commit {
    string id;        // unique ID of this commit (a hash)
    string parent;    // ID of the previous commit ("" for the first commit)
    string time;      // when the commit was made
    string message;   // the message given with -m / commit "message"
    FileMap files;    // every tracked file and its hash at this moment
};

// ---------------------------------------------------------------
// Helper functions (utils.cpp)
// ---------------------------------------------------------------

string  hashContent(const string& data);                    // text -> hash string
string  readFile(const string& path);                       // whole file -> string
void    writeFile(const string& path, const string& data);  // string -> file

FileMap loadIndex();                      // read .minigit/index into a FileMap
void    saveIndex(const FileMap& index);  // write a FileMap to .minigit/index
string  readHead();                       // ID of the latest commit ("" if none)
Commit  loadCommit(const string& id);     // read .minigit/commits/<id> into a Commit ("" id if missing)
void    saveCommit(const Commit& c);      // write a Commit to .minigit/commits/<id>

// ---------------------------------------------------------------
// Commands (one .cpp file each)
// ---------------------------------------------------------------

void cmdInit();                                       // init.cpp
void cmdAdd(const string& path);                      // add.cpp
void cmdCommit(const string& message);                // commit.cpp
void cmdStatus();                                     // status.cpp
void cmdLog();                                        // log.cpp
void cmdDiff(const string& path);                     // diff.cpp
void cmdRestore(const string& id, const string& path); // restore.cpp