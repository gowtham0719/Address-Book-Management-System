# Address Book Management System

A console-based **Address Book Management System** written in C that allows users to create, search, edit, delete, sort, and list contacts with strict input validation and persistent CSV file storage.

---

## Features

- **Create Contact:** Add new contacts (up to 100) with real-time validation and duplicate checks.
- **Search Contact:** Find contacts using partial or full matches by **Name**, **Phone**, or **Email**.
- **Edit Contact:** Search and update existing contact details with full re-validation.
- **Delete Contact:** Search, select, and delete contacts with a confirmation prompt (`y/n`).
- **List & Sort Contacts:** Display all saved contacts in a formatted table sorted by:
  1. Name
  2. Phone Number
  3. Email Address
- **Persistent Storage:** Automatically loads saved contacts from `contact.csv` on startup and saves changes to `contact.csv` on exit.

---

## Input Validation Rules

Each field allows up to **3 attempts** before returning to the menu:

- **Name:** Must contain alphabets only (`A-Z`, `a-z`) and be at least 3 characters long.
- **Phone Number:** Must be exactly 10 digits, start with `6–9`, contain no letters or symbols, and be unique.
- **Email:** Must be lowercase with no spaces, contain exactly one `@`, have a valid domain ending with `.com`, and be unique.

---

## Project Structure

```text
Address-Book-Management-System/
├── main.c          # Entry point and interactive menu loop
├── contact.h       # Contact & AddressBook structs and function prototypes
├── contact.c       # Core CRUD operations, sorting, and input validation
├── file.h          # File I/O function declarations
├── file.c          # Save/load contacts to and from contact.csv
├── populate.h      # Dummy data initializer header
├── populate.c      # Optional sample contacts for testing
└── contact.csv     # CSV database file storing saved contacts
