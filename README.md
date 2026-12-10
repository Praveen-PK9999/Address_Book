# Address Book Management System Using C

## Overview

The Address Book Management System is a menu-driven application developed in C to efficiently store, manage and retrieve contact information.

The project uses structures and file handling to organize contact details and maintain persistent storage using CSV files.

## Features

- Create new contacts.
- Search existing contacts.
- Edit contact information.
- Delete contacts.
- Display all saved contacts.
- Input validation.
- Persistent contact storage using CSV files.
- Menu-driven user interface.
- Modular programming.

## Technologies and Concepts Used

- C Programming
- Structures
- Arrays
- Strings
- Pointers
- Functions
- File Handling
- CSV File Processing
- Input Validation
- Modular Programming
- GCC Compiler

## Project Structure

| File | Description |
|---|---|
| main.c | Program entry point and menu handling |
| contact.c | Contact management operations |
| contact.h | Contact structures and function declarations |
| file.c | File storage and retrieval operations |
| file.h | File handling function declarations |
| contacts.csv | Contact information storage |

## Compilation

```bash
gcc main.c contact.c file.c -o addressbook
```

## Execution

```bash
./addressbook
```

## Working Principle

1. Load existing contact information from the CSV file.
2. Display the available contact management operations.
3. Accept and validate user input.
4. Perform the selected contact operation.
5. Save updated contact information to the CSV file.

## Learning Outcomes

- Practical implementation of structures and pointers.
- String manipulation and validation.
- File handling and persistent data storage.
- Developing menu-driven applications.
- Modular software development in C.
- Problem-solving and debugging.

## Future Enhancements

- Contact sorting.
- Duplicate contact detection improvements.
- Dynamic contact storage.
- Graphical user interface.
- Database integration.

## Author

Praveen (Praveen-PK9999)
