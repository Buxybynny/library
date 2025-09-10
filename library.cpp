#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

// ---------------- Abstract Base Class ----------------
class LibraryItem {
private:
    string title;
    string author;
    string dueDate;

public:
    // Constructor
    LibraryItem(string t, string a, string d) : title(t), author(a), dueDate(d) {}

    // Virtual destructor
    virtual ~LibraryItem() {}

    // Getters
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    string getDueDate() const { return dueDate; }

    // Setters
    void setTitle(string newTitle) { title = newTitle; }
    void setAuthor(string newAuthor) { author = newAuthor; }
    void setDueDate(string newDueDate) { dueDate = newDueDate; }

    // Pure virtual functions (abstraction)
    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() const = 0;
};

// ---------------- Derived Class: Book ----------------
class Book : public LibraryItem {
private:
    string ISBN;

public:
    Book(string t, string a, string d, string isbn)
        : LibraryItem(t, a, d), ISBN(isbn) {}

    void checkOut() override {
        cout << "Book \"" << getTitle() << "\" checked out successfully.\n";
    }

    void returnItem() override {
        cout << "Book \"" << getTitle() << "\" returned successfully.\n";
    }

    void displayDetails() const override {
        cout << "[Book] Title: " << getTitle()
             << ", Author: " << getAuthor()
             << ", Due Date: " << getDueDate()
             << ", ISBN: " << ISBN << endl;
    }
};

// ---------------- Derived Class: DVD ----------------
class DVD : public LibraryItem {
private:
    int duration; // in minutes

public:
    DVD(string t, string a, string d, int dur)
        : LibraryItem(t, a, d), duration(dur) {}

    void checkOut() override {
        cout << "DVD \"" << getTitle() << "\" checked out successfully.\n";
    }

    void returnItem() override {
        cout << "DVD \"" << getTitle() << "\" returned successfully.\n";
    }

    void displayDetails() const override {
        cout << "[DVD] Title: " << getTitle()
             << ", Author: " << getAuthor()
             << ", Due Date: " << getDueDate()
             << ", Duration: " << duration << " mins" << endl;
    }
};

// ---------------- Derived Class: Magazine ----------------
class Magazine : public LibraryItem {
private:
    int issueNumber;

public:
    Magazine(string t, string a, string d, int issue)
        : LibraryItem(t, a, d), issueNumber(issue) {}

    void checkOut() override {
        cout << "Magazine \"" << getTitle() << "\" checked out successfully.\n";
    }

    void returnItem() override {
        cout << "Magazine \"" << getTitle() << "\" returned successfully.\n";
    }

    void displayDetails() const override {
        cout << "[Magazine] Title: " << getTitle()
             << ", Author: " << getAuthor()
             << ", Due Date: " << getDueDate()
             << ", Issue #: " << issueNumber << endl;
    }
};

// ---------------- Library System ----------------
class LibrarySystem {
private:
    vector<LibraryItem*> items;

public:
    ~LibrarySystem() {
        // Free memory (avoid leaks)
        for (auto item : items) {
            delete item;
        }
    }

    void addBook(string title, string author, string dueDate, string isbn) {
        if (isbn.empty()) throw invalid_argument("Invalid ISBN format!");
        items.push_back(new Book(title, author, dueDate, isbn));
    }

    void addDVD(string title, string author, string dueDate, int duration) {
        if (duration <= 0) throw invalid_argument("Duration must be positive!");
        items.push_back(new DVD(title, author, dueDate, duration));
    }

    void addMagazine(string title, string author, string dueDate, int issue) {
        if (issue <= 0) throw invalid_argument("Issue number must be positive!");
        items.push_back(new Magazine(title, author, dueDate, issue));
    }

    void listItems() const {
        if (items.empty()) {
            cout << "No items in the library.\n";
            return;
        }
        for (auto item : items) {
            item->displayDetails();
        }
    }

    void searchItem(string title) const {
        bool found = false;
        for (auto item : items) {
            if (item->getTitle() == title) {
                item->displayDetails();
                found = true;
            }
        }
        if (!found) cout << "Item not found!\n";
    }
};

// ---------------- Main Menu ----------------
int main() {
    LibrarySystem library;
    int choice;

    do {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Add Book\n";
        cout << "2. Add DVD\n";
        cout << "3. Add Magazine\n";
        cout << "4. List All Items\n";
        cout << "5. Search Item\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        try {
            if (choice == 1) {
                string title, author, dueDate, isbn;
                cout << "Enter Title: "; cin.ignore(); getline(cin, title);
                cout << "Enter Author: "; getline(cin, author);
                cout << "Enter Due Date: "; getline(cin, dueDate);
                cout << "Enter ISBN: "; getline(cin, isbn);
                library.addBook(title, author, dueDate, isbn);
            }
            else if (choice == 2) {
                string title, author, dueDate;
                int duration;
                cout << "Enter Title: "; cin.ignore(); getline(cin, title);
                cout << "Enter Author: "; getline(cin, author);
                cout << "Enter Due Date: "; getline(cin, dueDate);
                cout << "Enter Duration (mins): "; cin >> duration;
                library.addDVD(title, author, dueDate, duration);
            }
            else if (choice == 3) {
                string title, author, dueDate;
                int issue;
                cout << "Enter Title: "; cin.ignore(); getline(cin, title);
                cout << "Enter Author: "; getline(cin, author);
                cout << "Enter Due Date: "; getline(cin, dueDate);
                cout << "Enter Issue Number: "; cin >> issue;
                library.addMagazine(title, author, dueDate, issue);
            }
            else if (choice == 4) {
                library.listItems();
            }
            else if (choice == 5) {
                string title;
                cout << "Enter Title to Search: "; cin.ignore(); getline(cin, title);
                library.searchItem(title);
            }
            else if (choice == 6) {
                cout << "Exiting...\n";
            }
            else {
                cout << "Invalid choice!\n";
            }
        } catch (const exception &e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (choice != 6);

    return 0;
}
