# Library Book Management System (LBMS) - Login Edition

**Mini Hackathon - Problem 2 | C Programming**

## Team
- Abhinav Kumar - SAP 590040710
- Aryan Rana - SAP 590040787

## Problem statement
Maintain a library of at least ten books, display/search books by ID, issue and return books, and prevent duplicate issuing.

## Additional features
- Admin login and admin-only book management.
- Student registration with a unique nine-digit SAP ID.
- Student login, personal borrowing history (currently borrowed books), and password change.
- Books and student accounts persist across runs in local text files.
- Three login attempts per session and input validation.

## Demo admin credentials
- Username: `admin`
- Password: `Admin@123`

**Security note:** This is an educational console prototype, not a production authentication system. Passwords are stored in plaintext in `users_data.txt`, and the admin credentials are embedded in the source. Do not use real passwords or sensitive student data. A production system needs password hashing, secure access control and safer storage.

## Build and run
From the project directory:

```bash
gcc -std=c11 -Wall -Wextra -pedantic library_management.c -o library_management
./library_management
```

On Windows, compile with `-o library_management.exe` and run `library_management.exe`.

## Roles and program flow
1. Choose Admin Login, Student Login, Student Registration, or Exit.
2. Register a student using a unique nine-digit SAP ID, name, and password.
3. Student logs in to search and view their borrowed books.
4. Admin logs in to add, issue and return books, inspect reports, and view registered students.
5. Book inventory is saved to `library_data.txt`; student accounts to `users_data.txt`.

## Algorithm (pseudocode)
```
load books (or create 10 sample books)
load student accounts
repeat:
  display login menu
  if register: validate SAP, check uniqueness, save account
  if student login: check credentials (up to 3 attempts), show student menu
  if admin login: check credentials (up to 3 attempts), show admin menu
  if exit: save books and stop
admin issue: find book -> ensure available -> verify registered SAP -> mark issued -> save
admin return: find book -> ensure issued -> verify borrower SAP -> mark available -> save
```

## C concepts
Structures, arrays, strings, functions, loops, conditions, file handling, and input validation.

## Testing
See [TEST_CASES.md](TEST_CASES.md) for sample inputs and expected results. Run the executable from its project folder to keep data files in one place.

## Team responsibilities
- Abhinav: C implementation, testing, GitHub repository and explanation.
- Aryan: PowerPoint presentation and shared code review/demonstration.

Both members should understand the full code. Faculty approval of the topic and two-member team should be confirmed.

## Updated login behavior

- At the SAP ID or admin username prompt, enter `0` to return to the main menu.
- After an incorrect login, choose `1` to retry or `0` to return immediately.
- Each login session allows at most three incorrect attempts.
- Register a student using option 3 before trying student login.
- Data files `users_data.txt` and `library_data.txt` are created in the current working directory.
- Demo passwords are stored in plaintext; use only dummy credentials.
