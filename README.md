# Contact Management System (C)

A console-based Contact Management System written in C.

The project demonstrates practical use of dynamic memory management, file I/O, modular programming, and basic data management through a simple command-line interface.

---

## Features

- Add contacts
- Update existing contacts
- Delete contacts
- Search by name
- Search by phone number
- List all contacts
- Save contacts to a file
- Load contacts from a file

---

## Concepts Demonstrated

- Dynamic memory allocation (`malloc`, `realloc`, `free`)
- File handling
- Structures
- Modular programming
- Input validation
- CRUD operations

---

## Project Structure

```text
CMS/
├── include/
│   ├── contact.h
│   └── utils.h
├── src/
│   ├── contact.c
│   ├── utils.c
│   └── main.c
├── CMS.sln
├── CMS.vcxproj
└── README.md
```

---

## Build

### Visual Studio

Open `CMS.sln` and build the project.

### GCC

```bash
gcc -o cms main.c contact.c utils.c
./cms
```

---

## Purpose

This project was built to strengthen core C programming skills by implementing a complete CRUD application with persistent storage and dynamic memory management.
