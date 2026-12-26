# Mini Git

A simple command-line version control system written in C++17 for a Data Structures and Algorithms project.
It supports init, add, commit, status, log, diff and restore, using hashing, hash maps, linked lists and LCS dynamic programming.

Mini Git is a learning project. It is not meant to replace Git.

## Commands

| Command | What it does |
| --- | --- |
| `minigit init` | Creates a new repository in the current folder |
| `minigit add <file>` | Stages a file for the next commit |
| `minigit commit "message"` | Saves the staged files as a snapshot |
| `minigit status` | Shows staged, modified, deleted and untracked files |
| `minigit log` | Lists previous commits, newest first |
| `minigit diff <file>` | Shows removed (`-`) and added (`+`) lines |
| `minigit restore <commit_id> <file>` | Brings back a file from a commit |

## Requirements

- A C++17 compiler such as g++ 8 or higher (needed for `std::filesystem`)

## Build

From the project folder:

```
g++ -std=c++17 main.cpp init.cpp add.cpp commit.cpp status.cpp log.cpp diff.cpp restore.cpp utils.cpp -o minigit
```

Do not build with `*.cpp`, because `test_b.cpp` has its own `main()`.

## Usage

Run Mini Git from a separate project folder, not from the source code folder. Otherwise `status` will list the source files as untracked.

```
mkdir myproject
cd myproject
..\minigit init
echo hello > a.txt
..\minigit status
..\minigit add a.txt
..\minigit commit "first commit"
..\minigit log
```

After editing `a.txt`:

```
..\minigit diff a.txt
..\minigit add a.txt
..\minigit commit "second commit"
..\minigit restore <commit_id> a.txt
```

Use the commit ID printed by `commit` or shown by `log`. On Linux or macOS, use `../minigit` instead of `..\minigit`.

`demo.sh` runs a full example in a new `demo_project` folder (run `bash demo.sh` from the folder containing the `minigit` program).

## How it works

Everything is stored in a hidden `.minigit` folder:

```
.minigit/
  objects/    saved file contents, named by their hash
  commits/    one text file per commit
  index       the staging area, one "hash path" per line
  HEAD        ID of the latest commit
```

| Concept | Used for |
| --- | --- |
| Hashing (FNV-1a, 64-bit) | Detecting changed files and creating commit IDs |
| Hash map (`unordered_map`) | The staging area and the file list of each commit |
| Linked list | Commit history: each commit stores its parent's ID |
| Set (`set`) | Collecting file names once, in sorted order, for `status` |
| Dynamic programming (LCS) | Finding changed lines in `diff` |

## Project structure

| File | Purpose |
| --- | --- |
| `main.cpp` | Reads the command and calls the matching function |
| `minigit.h` | Shared types and function declarations |
| `utils.cpp` | Hashing, file reading and writing, index, HEAD, commit load and save |
| `init.cpp` | `init` |
| `add.cpp` | `add` |
| `commit.cpp` | `commit` |
| `status.cpp` | `status` |
| `log.cpp` | `log` |
| `diff.cpp` | `diff` |
| `restore.cpp` | `restore` |
| `test_b.cpp` | Separate test program for `utils.cpp`, `commit.cpp`, `log.cpp` and `diff.cpp` |
| `demo.sh` | Demo script |

To build and run the test program:

```
g++ -std=c++17 test_b.cpp utils.cpp commit.cpp log.cpp diff.cpp -o test_b
./test_b
```

## Limitations

- No branches, merging or remote repositories
- Commits are written as `minigit commit "message"`; the `-m` option is not supported
- Deleting a file cannot be staged
- Files are stored without compression
- `diff` is only useful for text files
- The hash is a simple non-cryptographic 64-bit hash, so a collision is very unlikely but possible

## Future work

- Branching and merging
- An ignore file
- File compression
- A faster diff algorithm

## Authors

- Member A: `main.cpp`, `init.cpp`, `add.cpp`, `status.cpp`, `restore.cpp`
- Member B: `minigit.h`, `utils.cpp`, `commit.cpp`, `log.cpp`, `diff.cpp`, report and demo
