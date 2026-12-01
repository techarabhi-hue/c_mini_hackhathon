#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_BOOKS 100
#define TITLE_LEN 80
#define AUTHOR_LEN 60
#define NAME_LEN 60
#define SAP_LEN 20
#define DATA_FILE "library_data.txt"
#define USER_FILE "users_data.txt"
#define MAX_USERS 100
#define PASSWORD_LEN 64

typedef struct {
    int id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int issued;
    char studentName[NAME_LEN];
    char sapId[SAP_LEN];
} Book;

static Book books[MAX_BOOKS];
static int bookCount = 0;
typedef struct { char sap[SAP_LEN]; char name[NAME_LEN]; char password[PASSWORD_LEN]; } Student;
static Student students[MAX_USERS];
static int studentCount = 0;
static const char *adminUser = "admin";
static const char *adminPassword = "Admin@123"; /* Classroom demo only; change before demonstration. */

static void removeNewline(char *s) {
    s[strcspn(s, "\n")] = '\0';
}

static void readLine(const char *prompt, char *buffer, size_t size) {
    int ch;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buffer, (int)size, stdin)) {
            puts("\nInput ended. Goodbye!");
            exit(0);
        }
        if (!strchr(buffer, '\n') && !feof(stdin)) {
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            puts("Input too long. Please try again.");
            continue;
        }
        removeNewline(buffer);
        if (buffer[0] == '\0') {
            puts("Input cannot be empty.");
            continue;
        }
        return;
    }
}

static int readInt(const char *prompt, int min, int max) {
    char input[80], extra;
    long value;
    for (;;) {
        readLine(prompt, input, sizeof(input));
        if (sscanf(input, "%ld %c", &value, &extra) == 1 &&
            value >= min && value <= max) return (int)value;
        printf("Please enter a whole number between %d and %d.\n", min, max);
    }
}

static int findBook(int id) {
    int i;
    for (i = 0; i < bookCount; i++) {
        if (books[i].id == id) return i;
    }
    return -1;
}

static void seedBooks(void) {
    const char *titles[] = {
        "The C Programming Language", "Let Us C", "Programming in ANSI C",
        "Data Structures in C", "Computer Fundamentals", "Clean Code",
        "Introduction to Algorithms", "Operating System Concepts",
        "Database System Concepts", "Computer Networks"
    };
    const char *authors[] = {
        "Kernighan and Ritchie", "Yashavant Kanetkar", "E Balagurusamy",
        "Reema Thareja", "P K Sinha", "Robert C Martin",
        "Cormen and others", "Silberschatz and others",
        "Korth and others", "Andrew S Tanenbaum"
    };
    int i;
    bookCount = 10;
    for (i = 0; i < bookCount; i++) {
        books[i].id = 101 + i;
        snprintf(books[i].title, TITLE_LEN, "%s", titles[i]);
        snprintf(books[i].author, AUTHOR_LEN, "%s", authors[i]);
        books[i].issued = 0;
        books[i].studentName[0] = '\0';
        books[i].sapId[0] = '\0';
    }
}

static void saveBooksSafe(void);

static void loadBooks(void) {
    FILE *fp = fopen(DATA_FILE, "r");
    char line[512];
    if (!fp) {
        seedBooks();
        saveBooksSafe();
        return;
    }
    while (fgets(line, sizeof(line), fp) && bookCount < MAX_BOOKS) {
        Book b = {0};
        char *parts[6], *p;
        int n = 0, valid = 1, i;
        removeNewline(line);
        p = strtok(line, "|");
        while (p && n < 6) {
            parts[n++] = p;
            p = strtok(NULL, "|");
        }
        /* Empty borrower fields are represented by a single dash in saved data. */
        if (n != 6 || p != NULL) continue;
        for (i = 0; i < n; i++) if (parts[i][0] == '\0') valid = 0;
        if (!valid || sscanf(parts[0], "%d", &b.id) != 1 ||
            sscanf(parts[3], "%d", &b.issued) != 1 ||
            b.id <= 0 || (b.issued != 0 && b.issued != 1) ||
            strlen(parts[1]) >= TITLE_LEN || strlen(parts[2]) >= AUTHOR_LEN ||
            strlen(parts[4]) >= NAME_LEN || strlen(parts[5]) >= SAP_LEN) continue;
        if (findBook(b.id) != -1) continue;
        strcpy(b.title, parts[1]);
        strcpy(b.author, parts[2]);
        strcpy(b.studentName, strcmp(parts[4], "-") == 0 ? "" : parts[4]);
        strcpy(b.sapId, strcmp(parts[5], "-") == 0 ? "" : parts[5]);
        books[bookCount++] = b;
    }
    fclose(fp);
    if (bookCount == 0) {
        puts("Data file empty or invalid. Loading sample books.");
        seedBooks();
        saveBooksSafe();
    }
}

static void saveBooksSafe(void) {
    FILE *fp = fopen(DATA_FILE, "w");
    int i;
    if (!fp) { puts("WARNING: Could not save library data."); return; }
    for (i = 0; i < bookCount; i++) {
        fprintf(fp, "%d|%s|%s|%d|%s|%s\n", books[i].id,
            books[i].title, books[i].author, books[i].issued,
            books[i].studentName[0] ? books[i].studentName : "-",
            books[i].sapId[0] ? books[i].sapId : "-");
    }
    if (fclose(fp) != 0) puts("WARNING: Could not finish saving data.");
}

static int findStudent(const char *sap) {
    int i;
    for (i = 0; i < studentCount; ++i)
        if (strcmp(students[i].sap, sap) == 0) return i;
    return -1;
}

static int validSap(const char *sap) {
    size_t i, n = strlen(sap);
    if (n != 9) return 0;
    for (i = 0; i < n; ++i) if (!isdigit((unsigned char)sap[i])) return 0;
    return 1;
}

static void saveStudents(void) {
    FILE *fp = fopen(USER_FILE, "w");
    int i;
    if (!fp) { puts("WARNING: Could not save student accounts."); return; }
    for (i = 0; i < studentCount; ++i)
        fprintf(fp, "%s|%s|%s\n", students[i].sap, students[i].name, students[i].password);
    if (fclose(fp) != 0) puts("WARNING: Student account save failed.");
}

static void loadStudents(void) {
    FILE *fp = fopen(USER_FILE, "r");
    char line[256];
    if (!fp) return;
    while (studentCount < MAX_USERS && fgets(line, sizeof(line), fp)) {
        char *sap, *name, *pass, *extra;
        Student st = {0};
        removeNewline(line);
        sap = strtok(line, "|"); name = strtok(NULL, "|");
        pass = strtok(NULL, "|"); extra = strtok(NULL, "|");
        if (!sap || !name || !pass || extra || !validSap(sap) ||
            strlen(name) >= NAME_LEN || strlen(pass) >= PASSWORD_LEN ||
            findStudent(sap) != -1) continue;
        strcpy(st.sap, sap); strcpy(st.name, name); strcpy(st.password, pass);
        students[studentCount++] = st;
    }
    fclose(fp);
}

static void registerStudent(void) {
    Student st = {0};
    char confirm[PASSWORD_LEN];
    if (studentCount >= MAX_USERS) { puts("Registration full."); return; }
    readLine("Enter 9-digit SAP ID: ", st.sap, sizeof(st.sap));
    if (!validSap(st.sap)) { puts("SAP ID must contain exactly 9 digits."); return; }
    if (findStudent(st.sap) != -1) { puts("SAP ID already registered."); return; }
    readLine("Enter full name: ", st.name, sizeof(st.name));
    if (strchr(st.name, '|')) { puts("Name cannot contain |."); return; }
    readLine("Create password (minimum 6 characters): ", st.password, sizeof(st.password));
    if (strlen(st.password) < 6 || strchr(st.password, '|')) {
        puts("Password must be at least 6 characters and cannot contain |."); return;
    }
    readLine("Confirm password: ", confirm, sizeof(confirm));
    if (strcmp(confirm, st.password) != 0) { puts("Passwords do not match."); return; }
    students[studentCount++] = st;
    saveStudents();
    puts("Registration successful. You may now log in.");
}

/* After a failed login, the user may retry or return to the main menu. */
static int retryLogin(int attemptsLeft) {
    int choice;
    if (attemptsLeft == 0) {
        puts("Maximum login attempts reached. Returning to main menu.");
        return 0;
    }
    printf("Attempts remaining: %d\n", attemptsLeft);
    puts("1. Try again\n0. Return to main menu");
    choice = readInt("Choice: ", 0, 1);
    return choice == 1;
}

static int studentLogin(void) {
    char sap[SAP_LEN], pass[PASSWORD_LEN];
    int i, attempts;
    for (attempts = 0; attempts < 3; ++attempts) {
        puts("\n=== STUDENT LOGIN ===");
        puts("Enter 0 as SAP ID to cancel login.");
        readLine("SAP ID: ", sap, sizeof(sap));
        if (strcmp(sap, "0") == 0) return -1;
        readLine("Password: ", pass, sizeof(pass));
        i = findStudent(sap);
        if (i >= 0 && strcmp(students[i].password, pass) == 0) {
            printf("Login successful. Welcome, %s!\n", students[i].name);
            return i;
        }
        puts("Invalid SAP ID or password.");
        if (!retryLogin(2 - attempts)) return -1;
    }
    return -1;
}

static int adminLogin(void) {
    char user[40], pass[PASSWORD_LEN];
    int attempts;
    for (attempts = 0; attempts < 3; ++attempts) {
        puts("\n=== ADMIN LOGIN ===");
        puts("Enter 0 as username to cancel login.");
        readLine("Admin username: ", user, sizeof(user));
        if (strcmp(user, "0") == 0) return 0;
        readLine("Admin password: ", pass, sizeof(pass));
        if (strcmp(user, adminUser) == 0 && strcmp(pass, adminPassword) == 0) {
            puts("Admin login successful.");
            return 1;
        }
        puts("Invalid admin username or password.");
        if (!retryLogin(2 - attempts)) return 0;
    }
    return 0;
}

static void printHeader(void) {
    printf("\n%-6s %-35s %-25s %-12s\n", "ID", "TITLE", "AUTHOR", "STATUS");
    puts("--------------------------------------------------------------------------------");
}

static void printBook(const Book *b) {
    printf("%-6d %-35.35s %-25.25s %-12s\n", b->id, b->title,
           b->author, b->issued ? "Issued" : "Available");
}

static void listBooks(int filter) {
    int i, count = 0;
    printHeader();
    for (i = 0; i < bookCount; i++) {
        if (filter == -1 || books[i].issued == filter) {
            printBook(&books[i]);
            count++;
        }
    }
    if (count == 0) puts("No matching books found.");
    printf("Books shown: %d\n", count);
}

static void searchBook(void) {
    int id = readInt("Enter book ID: ", 1, INT_MAX);
    int i = findBook(id);
    if (i == -1) { puts("Book not found."); return; }
    printHeader();
    printBook(&books[i]);
    if (books[i].issued) {
        printf("Issued to: %s (SAP ID: %s)\n", books[i].studentName, books[i].sapId);
    }
}

static int validText(const char *s) {
    return strchr(s, '|') == NULL;
}

static void readField(const char *prompt, char *out, size_t size) {
    for (;;) {
        readLine(prompt, out, size);
        if (validText(out) && strcmp(out, "-") != 0) return;
        puts("Please do not use the | character or a single dash.");
    }
}

static void issueBook(void) {
    int id = readInt("Enter book ID to issue: ", 1, INT_MAX);
    int i = findBook(id);
    if (i == -1) { puts("Book not found."); return; }
    if (books[i].issued) { puts("Cannot issue: this book is already issued."); return; }
    {
        char sap[SAP_LEN];
        int studentIndex;
        readField("Enter registered student SAP ID: ", sap, sizeof(sap));
        studentIndex = findStudent(sap);
        if (studentIndex < 0) { puts("Student not registered. Ask them to register first."); return; }
        strcpy(books[i].sapId, students[studentIndex].sap);
        strcpy(books[i].studentName, students[studentIndex].name);
    }
    books[i].issued = 1;
    saveBooksSafe();
    printf("SUCCESS: Book %d issued to %s (%s).\n", id,
           books[i].studentName, books[i].sapId);
}

static void returnBook(void) {
    int id = readInt("Enter book ID to return: ", 1, INT_MAX);
    int i = findBook(id);
    char sap[SAP_LEN];
    if (i == -1) { puts("Book not found."); return; }
    if (!books[i].issued) { puts("Cannot return: this book is not issued."); return; }
    readField("Enter borrower SAP ID for verification: ", sap, sizeof(sap));
    if (strcmp(sap, books[i].sapId) != 0) {
        puts("Return rejected: SAP ID does not match the borrower.");
        return;
    }
    books[i].issued = 0;
    books[i].studentName[0] = '\0';
    books[i].sapId[0] = '\0';
    saveBooksSafe();
    printf("SUCCESS: Book %d returned and is now available.\n", id);
}

static void addBook(void) {
    Book b = {0};
    if (bookCount >= MAX_BOOKS) { puts("Library capacity reached (100 books)."); return; }
    b.id = readInt("Enter new book ID: ", 1, INT_MAX);
    if (findBook(b.id) != -1) { puts("Book ID already exists."); return; }
    readField("Enter book title: ", b.title, TITLE_LEN);
    readField("Enter author name: ", b.author, AUTHOR_LEN);
    books[bookCount++] = b;
    saveBooksSafe();
    puts("SUCCESS: New book added.");
}

static void issuedReport(void) {
    int i, count = 0;
    puts("\nISSUED BOOK REPORT");
    for (i = 0; i < bookCount; i++) {
        if (books[i].issued) {
            printf("Book ID: %d | Title: %s | Student: %s | SAP: %s\n",
                   books[i].id, books[i].title, books[i].studentName, books[i].sapId);
            count++;
        }
    }
    if (!count) puts("No books are currently issued.");
    printf("Total issued: %d\n", count);
}

static void statistics(void) {
    int i, issued = 0;
    for (i = 0; i < bookCount; i++) issued += books[i].issued;
    printf("\nTotal books: %d | Available: %d | Issued: %d\n",
           bookCount, bookCount - issued, issued);
}

static void myBooks(int studentIndex) {
    int i, count = 0;
    printf("\nBooks borrowed by %s (%s):\n", students[studentIndex].name, students[studentIndex].sap);
    for (i = 0; i < bookCount; ++i)
        if (books[i].issued && strcmp(books[i].sapId, students[studentIndex].sap) == 0) {
            printBook(&books[i]); ++count;
        }
    if (!count) puts("No books currently borrowed.");
}

static void changePassword(int studentIndex) {
    char old[PASSWORD_LEN], next[PASSWORD_LEN], confirm[PASSWORD_LEN];
    readLine("Current password: ", old, sizeof(old));
    if (strcmp(old, students[studentIndex].password) != 0) {
        puts("Incorrect current password."); return;
    }
    readLine("New password (minimum 6 characters): ", next, sizeof(next));
    if (strlen(next) < 6 || strchr(next, '|')) {
        puts("Invalid new password."); return;
    }
    readLine("Confirm new password: ", confirm, sizeof(confirm));
    if (strcmp(next, confirm) != 0) { puts("Passwords do not match."); return; }
    strcpy(students[studentIndex].password, next);
    saveStudents();
    puts("Password updated.");
}

static void adminMenu(void) {
    int choice;
    for (;;) {
        puts("\n=== ADMIN MENU ===");
        puts("1. Display all books\n2. Search book by ID\n3. Issue book to registered student");
        puts("4. Return book\n5. Available books\n6. Issued books");
        puts("7. Add new book\n8. Issued book report\n9. Library statistics");
        puts("10. List registered students\n0. Logout");
        choice = readInt("Choice: ", 0, 10);
        switch (choice) {
            case 1: listBooks(-1); break;
            case 2: searchBook(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: listBooks(0); break;
            case 6: listBooks(1); break;
            case 7: addBook(); break;
            case 8: issuedReport(); break;
            case 9: statistics(); break;
            case 10: {
                int i;
                printf("Registered students: %d\n", studentCount);
                for (i = 0; i < studentCount; ++i)
                    printf("%s - %s\n", students[i].sap, students[i].name);
                break;
            }
            case 0: saveBooksSafe(); return;
        }
    }
}

static void studentMenu(int studentIndex) {
    int choice;
    for (;;) {
        printf("\n=== STUDENT MENU: %s ===\n", students[studentIndex].name);
        puts("1. View all books\n2. Search book\n3. Available books");
        puts("4. My borrowed books\n5. Change password\n0. Logout");
        choice = readInt("Choice: ", 0, 5);
        switch (choice) {
            case 1: listBooks(-1); break;
            case 2: {
                int id = readInt("Enter book ID: ", 1, INT_MAX);
                int i = findBook(id);
                if (i < 0) puts("Book not found.");
                else { printHeader(); printBook(&books[i]); }
                break;
            }
            case 3: listBooks(0); break;
            case 4: myBooks(studentIndex); break;
            case 5: changePassword(studentIndex); break;
            case 0: return;
        }
    }
}

int main(void) {
    int choice, studentIndex;
    loadBooks();
    loadStudents();
    puts("=============================================");
    puts("    LIBRARY BOOK MANAGEMENT SYSTEM - LOGIN");
    puts("=============================================");
    for (;;) {
        puts("\n1. Admin Login\n2. Student Login\n3. Student Registration\n0. Exit");
        choice = readInt("Choice: ", 0, 3);
        switch (choice) {
            case 1: if (adminLogin()) adminMenu(); break;
            case 2:
                studentIndex = studentLogin();
                if (studentIndex >= 0) studentMenu(studentIndex);
                break;
            case 3: registerStudent(); break;
            case 0:
                saveBooksSafe();
                puts("Goodbye!");
                return 0;
        }
    }
}
