# 📚 Library Management System (C++)

A simple **Library Management System** implemented in C++ that allows users to **add**, **search**, **display**, **issue**, **return**, and **remove books**.  
Data is stored in a CSV file (`library_data.csv`) to maintain persistence between runs.

---

## ✨ Features

- ➕ **Add Book** — Store book details like ID, Title, and Author.
- 📋 **Display All Books** — View a complete list of books in the library.
- 🔍 **Search Books** — Search by **ID**, **Title**, or **Author**.
- 📖 **Issue Books** — Assign a book to a borrower with a due date.
- 🔄 **Return Books** — Mark an issued book as returned.
- ❌ **Remove Books** — Delete a book from the library (if not issued).
- 💾 **Persistent Storage** — All data is saved in `library_data.csv`.

---

## 🛠️ Installation & Compilation

1. Clone the repository:
   ```bash
   git clone https://github.com/your-username/library-management-system.git
   cd library-management-system
2. Compile the program:
   ```bash
   g++ -o library_system main.cpp

3. Run the program:
   ```bash
   ./library_system

