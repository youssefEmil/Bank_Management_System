# Bank Management System (C++ OOP)

A console-based **Bank Management System** built in C++ following Object-Oriented Programming (OOP) principles, featuring file-based persistence (`#//#` delimiter), masked password input, role/bitmask permissions, client management, financial transactions, and staff administration.

## Key Features

* **OOP Domain Modeling:** Core entity hierarchy (`cls_Person`, `cls_Client`, `cls_Employee`, `cls_Admin`) paired with input validation (`cls_Validation`).
* **Authentication & Session Logging:** ID + masked password login (`*` with `Backspace` support), failed-attempt protection, and login tracking (`cls_Authentication`, `cls_LoginRegister`).
* **Bitmask Permissions:** Fine-grained access control for operations such as listing/adding/updating/deleting clients, transactions, and employee management.
* **Client & Financial Operations:** Add, find, update, and delete clients, plus deposits, withdrawals (with minimum balance enforcement), and transfers persisted to text files.
* **Employee Management:** Create staff/admin accounts, assign permissions, update records, and remove accounts with disk persistence.

## Project Structure

* `core/` — Entity classes (`cls_Person`, `cls_Client`, `cls_Employee`, `cls_Admin`) and validation rules (`cls_Validation`).
* `data/` — Serialization/parsing (`cls_Parser`), file I/O (`cls_FileManager`), client management (`cls_ClientManager`), authentication, and login logs.
* `ui/` — Base screen layout (`cls_Screen`), input helpers (`cls_InputHelper`), login/register screens, and main menu.
* `storage/` — Text data files (`Clients.txt`, `Employees.txt`, `Admins.txt`).
* `tests/` — Standalone test suites covering system persistence, permissions, transactions, and employee management.

## Validation Rules Summary

* **Name:** 5–20 characters (letters and spaces).
* **Password:** 8–20 characters, including at least one uppercase letter, one lowercase letter, and one digit.
* **Phone:** 10–15 digits (or `+`).
* **Address:** 5–100 characters.
* **Client Balance:** Minimum `1500.0`.

## Build & Run

Using `g++` (C++17 or later) on Windows:

```bash
g++ -std=c++17 main.cpp -o bank_system.exe
.\bank_system.exe
