# 📒 Address Book Management System (C)

## 📌 Project Overview
A menu-driven console application developed using **C programming** to manage contact information. It allows users to add, search, edit, delete, and display contacts with proper input validation and file handling.

## ✨ Features
- Add new contacts.
- Search contacts by name, phone number, or email.
- Edit existing contact details.
- Delete contacts with confirmation.
- Display all saved contacts.
- Prevent duplicate phone numbers and email addresses.
- Validate user inputs.
- Store contact information using CSV file handling.

## 🛠️ Technologies & Concepts
- C Programming
- Structures and Arrays
- Pointers
- Functions and Modular Programming
- String Handling
- File Handling
- Input Validation

## 📂 Project Structure

```text
AddressBook/
│
├── include/
│   ├── contact.h
│   ├── operations.h
│   ├── file_handler.h
│   └── validation.h
│
├── src/
│   ├── main.c
│   ├── operations.c
│   ├── file_handler.c
│   └── validation.c
│
├── data/
│   └── contacts.csv
│
├── tests/
│   └── test_contacts.csv
│
├── Makefile
└── README.md
```

## ✅ Input Validations

- **Name:** Minimum 3 characters; alphabets and spaces only.
- **Phone:** Exactly 10 digits, starting with 6–9.
- **Email:** Valid format with lowercase letters and digits; duplicate emails are not allowed.
- **Menu:** Accepts only valid user choices.

## ⚙️ Compilation and Execution

**Using Makefile:**

```bash
make
./addressbook
make clean
```

**Using GCC:**

```bash
gcc src/*.c -I include -o addressbook
./addressbook
```

## 🎯 Learning Outcomes

- Practical understanding of C programming.
- Working with structures, arrays, and pointers.
- Implementing modular programming.
- File operations and data persistence.
- String manipulation and input validation.

## 👨‍💻 Author

**Siddharth Pillai**

B.Tech – Electronics and Communication Engineering

---

*Developed as a C Programming project to strengthen problem-solving and programming skills.*
