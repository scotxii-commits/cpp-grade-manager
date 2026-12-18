# Student Grade Manager (C++)

A small C++17 console application for managing student grade records.
This is a self-made portfolio sample with invented sample data — it is not
client work.

## Features

- Add a student with a unique positive ID, name, and grade (0–100)
- List all students sorted by ID, with letter grades (A/B/C/D/F)
- Search for a student by ID
- Update a student's grade
- Delete a student record
- Class average summary
- Input validation with re-prompts: duplicate IDs are rejected, names cannot
  be empty, and grades must be numbers between 0 and 100
- Clean exit on end-of-input (EOF), so scripted runs work reliably

## Build

```bash
g++ -std=c++17 -Wall -Wextra -O2 -o grade_manager main.cpp
```

## Run

Interactive:

```bash
./grade_manager
```

Scripted sample run:

```bash
./grade_manager < sample_input.txt
```

## Files

| File | Purpose |
| --- | --- |
| `main.cpp` | Complete source code (single file, standard library only) |
| `sample_input.txt` | Scripted input: adds 3 students, tries a duplicate ID, lists, searches, updates a grade, shows the class average, deletes a record |
| `sample_transcript.txt` | Actual output of the scripted sample run |
| `run_tests.sh` | Compiles with warnings enabled and checks key output lines |

## Tests

```bash
./run_tests.sh
```

The script compiles the program, runs the sample input, and verifies the
expected output (student added, duplicate rejected, listing format, grade
update, class average 87.33, deletion, clean exit). All checks must pass.

## Design notes

- Records are stored in a `std::vector<Student>`; lookup is a simple linear
  search, which is appropriate for a small in-memory sample.
- Input helpers (`readInt`, `readGrade`, `readLine`) centralize validation
  and EOF handling so the menu logic stays readable.
- No external dependencies — only the C++ standard library.
