# Inverted Search Engine

An Inverted Search Engine implemented in C that indexes words from multiple text files into a hash-based linked list database, enabling fast word lookup with file name and occurrence count.

---

## Project Structure

```
Class_implementation/
├── main.c                  # Entry point, menu-driven interface
├── inverted_search.h       # Header file with structs, macros, and declarations
├── create_database.c       # Reads files and builds the inverted index
├── insert_at_last.c        # Inserts a new word node into the linked list
├── display_database.c      # Displays the full database in tabular format
├── search.c                # Searches for a word in the database
├── update_database.c       # Adds new files to an existing database
├── save_database.c         # Saves the database to a file
├── file_validation.c       # Validates input files (existence, empty, duplicate)
└── Makefile                # Build configuration
```

---

## Data Structures

```
Hash Table (Wlist *head[27])
    │
    └── Wlist (word node)
            ├── word[15]        → the indexed word
            ├── file_count      → number of files containing the word
            ├── Tlink ──────────→ Ltable (file node)
            │                           ├── file_name[15]
            │                           ├── word_count
            │                           └── table_link → next Ltable
            └── link → next Wlist
```

- Words are hashed by their first character (`tolower(word[0]) % 97`)
- Index 0–25 maps to letters a–z; index 26 handles special characters/digits

---

## Features

| Option | Description |
|--------|-------------|
| 1. Create Database  | Reads all input files and builds the inverted index |
| 2. Display Database | Prints the index in a formatted table |
| 3. Search Database  | Looks up a word and shows which files contain it |
| 4. Update Database  | Adds a new file to the existing database |
| 5. Save Database    | Saves the current database to a file |
| 6. Exit             | Exits the program |

---

## Build & Run

**Requirements:** GCC compiler on Windows

```bash
# Build
make

# Run
./a.exe file1.txt file2.txt file3.txt
```

**Clean build artifacts:**
```bash
make clean
```

---

## Example Output

```
+---------+--------------+--------------+--------------------+-----------+
| Index   | Words        | File Count   | File Name          | Word Count |
+---------+--------------+--------------+--------------------+-----------+
| 7       | hi           | 1            | file1.txt          | 1         |
| 7       | hello        | 1            | file1.txt          | 1         |
+---------+--------------+--------------+--------------------+-----------+
```

---

## File Validation

Before indexing, each input file is checked for:
- Existence on disk
- Empty content
- Duplicate entries in the file list
