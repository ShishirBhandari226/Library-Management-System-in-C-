# 📚 Library Management System

A fully functional **console-based Library Management System** built in **C++17** demonstrating core Object-Oriented Programming principles and persistent file handling — no external libraries or databases required.

---

## ✨ Features

### 📖 Catalog Management
- Add **Books** (title, author, ISBN, year, number of copies)
- Add **Magazines** (title, publisher, issue date)
- List all items with availability status
- Search by title, author, or item ID
- Delete items (with active-borrow safety check)

### 👤 Member Management
- Register members with name, phone, and email
- Auto-generated unique Member IDs
- View all registered members
- Delete members (blocked if they have unreturned items)

### 🔄 Circulation
- **Borrow** items with a 14-day due date
- **Return** items by Record ID
- Borrow limit of 5 items per member
- Multi-copy support for books
- Full borrow/return history with timestamps

### 📊 Live Dashboard
- Displays total items, available items, members, and active borrows every time the main menu loads

### 💾 Persistent Storage
All data is saved automatically to plain-text files after every operation — no data is lost between sessions.

| File | Contents |
|------|----------|
| `books.dat` | Serialized book and magazine records |
| `members.dat` | Member profiles |
| `records.dat` | Full borrow/return transaction log |

---

## 🏗️ OOP Design

```
Item  (Abstract Base Class)
 ├── Book      (Inheritance + Polymorphism)
 └── Magazine  (Inheritance + Polymorphism)

Member          (Encapsulation)
BorrowRecord    (Data model)
FileHandler     (Encapsulated I/O layer)
Library         (Core business logic, aggregates all classes)
```

### Key OOP Concepts Applied

| Concept | Where Used |
|---|---|
| **Encapsulation** | All classes expose only public getters/setters; internal state is private |
| **Inheritance** | `Book` and `Magazine` extend abstract `Item` |
| **Polymorphism** | `Library` stores `Item*` pointers; `display()` and `serialize()` dispatch correctly at runtime |
| **Abstraction** | `Item` defines a pure-virtual interface (`display`, `serialize`, `getExtraInfo`) |
| **RAII** | `Library` destructor frees all heap-allocated `Item*` objects |

---

## 🛠️ Build & Run

### Prerequisites
- g++ with C++17 support (`g++ --version` should be ≥ 7)

### Using Make (recommended)

```bash
# Build
make

# Build and run in one step
make run

# Build with debug symbols
make debug

# Remove binary and data files
make clean
```

### Manual Compile

```bash
g++ -std=c++17 -Wall -Wextra -o library_management library_management.cpp
./library_management
```

---

## 🗂️ Project Structure

```
library-management-system/
├── library_management.cpp   # Full source (single-file project)
├── Makefile                 # Build automation
├── .gitignore               # Ignores binary and .dat files
└── README.md

# Generated at runtime (not tracked by git):
├── books.dat
├── members.dat
└── records.dat
```

---

## 🚀 Usage Walkthrough

```
Main Menu
├── 1. Catalog Management
│   ├── Add Book / Magazine
│   ├── List All Items
│   ├── Search Items
│   └── Delete Item
├── 2. Member Management
│   ├── Register Member
│   ├── List Members
│   └── Delete Member
└── 3. Circulation
    ├── Borrow Item   → enter Member ID + Item ID
    ├── Return Item   → enter Record ID
    └── View Records  → all or active only
```

**Example flow:**
1. Add a book → get an `ITMxxxx` ID
2. Register a member → get an `MBRxxxx` ID
3. Borrow the book → get a `RECxxxx` Record ID + due date
4. Return it later using the Record ID

---

## 🧠 What I Learned / Applied

- Designed a multi-class OOP system from scratch with a clean inheritance hierarchy
- Used **abstract base classes** and **runtime polymorphism** (`virtual` / `dynamic_cast`) to handle mixed item types uniformly
- Implemented a **custom serialization/deserialization** layer using `fstream` and `istringstream` — no external libraries
- Managed heap memory manually with `new`/`delete` and ensured cleanup via destructor
- Applied defensive programming: input validation, borrow-limit enforcement, deletion safety checks

---

## 📌 Possible Extensions

- [ ] Fine calculation for overdue returns
- [ ] Admin login with password protection
- [ ] Export reports to `.csv`
- [ ] Binary file format for faster I/O
- [ ] Unit tests with a C++ testing framework (e.g., Catch2)

---

## 👤 Author

Shishir Bhandari
