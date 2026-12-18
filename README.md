# addressbook-management-system

<div align="center">

# 📒 Address Book Management System

**A command-line address book written in C with persistent CSV storage and a modular multi-file design.**

![Language](https://img.shields.io/badge/language-C11-00599C?logo=c&logoColor=white)
![Build](https://img.shields.io/badge/build-GCC%20%2B%20Make-orange)
![Storage](https://img.shields.io/badge/storage-CSV-brightgreen)
![Capacity](https://img.shields.io/badge/capacity-100%20contacts-lightgrey)

*Create • Search • Edit • Delete • List • Save*

</div>

---

## ~ Table of Contents

- [Overview](#-overview)
- [Features](#-features)
- [System Architecture](#-system-architecture)
- [Project Structure](#-project-structure)
- [Getting Started](#-getting-started)
- [Usage](#-usage)
- [Data Storage Format](#-data-storage-format)
- [Module Reference](#-module-reference)
- [Known Limitations](#-known-limitations)
- [Future Improvements](#-future-improvements)
- [Concepts Demonstrated](#-concepts-demonstrated)
- [Author](#-author)

---

## ~ Overview

The **Address Book Management System** is a console application for managing contacts from the terminal. Contacts live in memory while the program runs and are written to a **CSV file** when you save, so your data is still there the next time you start it.

The code is split into small modules (console interface, contact operations, file persistence, sample data), which keeps it easy to read and extend.

---

## ~ Features

| Feature | Description |
|---|---|
| ~ **Create** | Add a contact with name, phone and email (all three fields are required) |
| ~ **Search** | Find a contact by name, phone or email (exact match) |
| ~ **Edit** | Look up a contact by name, then change its name, phone or email |
| ~ **Delete** | Remove a contact by name; the remaining entries shift up |
| ~ **List** | Show every contact in a formatted table |
| ~ **Save** | Save at any time and keep working, or save and exit |
| ~ **Auto-load** | Loads `Addressbook.csv` on startup; a missing file simply means an empty book |
| ~ **Safe input** | Line-based input (`fgets`) with length limits and menu-choice validation |
| ~ **Modular design** | Separate `.c` / `.h` files per responsibility, built with a `Makefile` |

---

## ~ System Architecture

How the source files depend on each other:

```mermaid
flowchart LR

    subgraph UI[Console Interface]
        MAIN[main.c - Menu Loop]
    end

    subgraph OPS[Contact Operations]
        CONTACT[contact.c - Create, Search, Edit, Delete, List]
    end

    subgraph STORE[Data Persistence]
        FILEC[file.c - Load and Save CSV]
        CSVF[(Addressbook.csv)]
    end

    subgraph EXTRAS[Utilities]
        POP[populate.c - Dummy Data]
    end

    HDR[contact.h - Structures and Prototypes]

    MAIN --> CONTACT
    MAIN -->|Save| FILEC
    CONTACT -->|Load on Startup| FILEC
    CONTACT -.-> POP
    FILEC <--> CSVF

    MAIN -.-> HDR
    CONTACT -.-> HDR
    FILEC -.-> HDR
    POP -.-> HDR

```


- **Solid arrows** are calls between modules; **dashed arrows** are header includes or optional links.
- On startup, `contact.c` (`initialize`) asks `file.c` to load the CSV. When you choose *Save* or *Save and exit*, `main.c` calls `file.c` directly to write it back.
- Changes stay in memory until you save.

---

## ~ Project Structure

```text
addressbook-management-system/
├── main.c            # Entry point: menu loop, input parsing, command routing
├── contact.c         # Contact operations and input helpers
├── contact.h         # Contact / AddressBook structs, constants, prototypes
├── file.c            # Load and save contacts to Addressbook.csv
├── file.h            # File-handling prototypes
├── populate.c        # Sample contacts (helper, not called by the menu yet)
├── populate.h        # Populate prototype
├── Makefile          # Build rules (gcc, strict warnings)
├── Addressbook.csv   # Saved contacts (created when you first save)
└── README.md
```

---

## ~ Getting Started

### Prerequisites

- **GCC** (or any C11 compiler)
- **Make**

### Build and run

```bash
# 1. Clone the repository
git clone https://github.com/kedarisuraj18/addressbook-management-system.git
cd addressbook-management-system

# 2. Build with Make
make

# 3. Run
./addressbook
```

To compile without Make:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c contact.c file.c populate.c -o addressbook
```

To remove build output:

```bash
make clean
```

> The Makefile builds with `-Wall -Wextra -Wpedantic -Werror -O2`, so any compiler warning stops the build.

The program reads and writes `Addressbook.csv` in the **current working directory**, so run it from the folder where you want your data kept.

---

## ~ Usage

On startup the program reports how many contacts were loaded, then shows the menu:

```text
Loaded 2 contact(s).

===== ADDRESS BOOK =====
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save contacts
7. Save and exit
Enter your choice:
```

| Option | What happens |
|---|---|
| **1** | Prompts for name, phone and email. Rejected if any field is empty or the book already holds 100 contacts |
| **2** | Choose *1 Name, 2 Phone, 3 Email, 4 Back*, then enter the exact value to find |
| **3** | Enter the contact's name, choose which field to change (or cancel), then enter the new value |
| **4** | Enter the contact's name to delete it |
| **5** | Prints all contacts, or "Address book is empty." |
| **6** | Saves to `Addressbook.csv` and returns to the menu |
| **7** | Saves to `Addressbook.csv` and exits |



### Sample output: List all contacts

```text
Name                      Phone Number         Email ID
----------------------------------------------------------------------------
Sai pawar                 9999988888           sai99@gmail.com
Om chippa                 8888877777           om@gmail.com
```

### Sample output: Search

```text
Name : Sai pawar
Phone: 9999988888
Email: sai99@gmail.com
```

---

## ~ Data Storage Format

Contacts are stored one per line in `Addressbook.csv` as `name,phone,email`:

```csv
Sai pawar,9999988888,sai99@gmail.com
Om chippa,8888877777,om@gmail.com
```

- The file uses a **simple comma-separated format with no quoting**, so keep commas out of field values.
- Rows that do not contain all three non-empty fields are **silently skipped** on load.
- Saving **overwrites** the whole file with the current in-memory contacts.

### Core data structures (`contact.h`)

```c
#define MAX_CONTACTS       100
#define CONTACT_FIELD_SIZE 50

typedef struct {
    char name[CONTACT_FIELD_SIZE];
    char phone[20];
    char email[CONTACT_FIELD_SIZE];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int     contactCount;
} AddressBook;
```

---

## ~ Module Reference

| Module | Responsibility |
|---|---|
| **`main.c`** | Calls `initialize()`, prints the menu, validates the choice with `getMenuChoice()` (integers 1 to 7 only) and dispatches with a `switch`. Exits cleanly on end of input |
| **`contact.c`** | `initialize`, `createContact`, `searchContact`, `editContact`, `deleteContact`, `listContacts`, plus the internal `readLine` and `readChoice` helpers that read whole lines, trim the newline and discard overlong input |
| **`file.c`** | `saveContactsToFile` writes the CSV and reports write or close errors; `loadContactsFromFile` parses rows with `strtok` and copies fields safely with `snprintf` |
| **`populate.c`** | `populateAddressBook` appends 10 dummy contacts (up to the 100 limit). It is compiled in but **not currently called** from the menu |
| **`contact.h` / `file.h` / `populate.h`** | Shared types, constants and function prototypes, protected by include guards |

---

## ~ Known Limitations

- Holds at most **100 contacts** (fixed-size array)
- Field lengths are capped (name 49, phone 19, email 49 characters); longer input is **truncated**
- Search is an **exact, case-sensitive** match and shows only the **first** match
- Edit and delete work **by name only** and act on the first matching contact
- Phone numbers and emails are **not format-checked**, and duplicates are allowed
- Commas inside a field break the CSV format
- Ending input (Ctrl+D) exits **without saving**
- `listContacts` accepts a `sortCriteria` argument, but sorting is not implemented yet

---

## ~ Future Improvements

- [ ] Validate phone numbers and email addresses; block duplicate entries
- [ ] Case-insensitive and partial-match search that lists all matches
- [ ] Sort contacts (the `sortCriteria` parameter is already in place)
- [ ] Add a menu option to load the sample data from `populate.c`
- [ ] Use dynamic memory (`malloc` / `realloc`) instead of a fixed array
- [ ] Proper CSV quoting so names can contain commas
- [ ] Warn about unsaved changes before exiting

---

## ~ Concepts Demonstrated

- Structures and arrays of structures
- Pointers and passing structs by reference
- Multi-file programs with header files and include guards
- File I/O (`fopen`, `fprintf`, `fgets`, `fclose`) and error reporting with `perror`
- String handling (`strcmp`, `strtok`, `snprintf`, `strtol`)
- Safe line-based input handling and validation
- Menu-driven design using `switch` and loops
- Build automation with a `Makefile`

---

## 👤 Author

**Suraj Kedari**
GitHub: [@kedarisuraj18](https://github.com/kedarisuraj18)

---

<div align="center">

⭐ If you found this project useful, consider giving it a star!

</div>
