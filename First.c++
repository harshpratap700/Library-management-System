#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    bool isIssued;

    Book() {}

    Book(int id, string title, string author) {
        this->id = id;
        this->title = title;
        this->author = author;
        this->isIssued = false;
    }
};

class Library {
private:
    unordered_map<int, Book> bookMap; // key = book ID

public:
    void addBook(int id, string title, string author) {
        if (bookMap.find(id) != bookMap.end()) {
            cout << "Book with this ID already exists!\n";
            return;
        }
        bookMap[id] = Book(id, title, author);
        cout << "Book added successfully!\n";
    }

    void removeBook(int id) {
        if (bookMap.erase(id))
            cout << "Book removed successfully!\n";
        else
            cout << "Book not found!\n";
    }

    void searchBook(int id) {
        if (bookMap.find(id) != bookMap.end()) {
            Book b = bookMap[id];
            cout << "\nBook Found:\n";
            cout << "ID: " << b.id << "\nTitle: " << b.title
                 << "\nAuthor: " << b.author
                 << "\nStatus: " << (b.isIssued ? "Issued" : "Available") << endl;
        } else {
            cout << "Book not found!\n";
        }
    }

    void issueBook(int id) {
        if (bookMap.find(id) != bookMap.end()) {
            if (!bookMap[id].isIssued) {
                bookMap[id].isIssued = true;
                cout << "Book issued successfully!\n";
            } else {
                cout << "Book already issued!\n";
            }
        } else {
            cout << "Book not found!\n";
        }
    }

    void returnBook(int id) {
        if (bookMap.find(id) != bookMap.end()) {
            if (bookMap[id].isIssued) {
                bookMap[id].isIssued = false;
                cout << "Book returned successfully!\n";
            } else {
                cout << "Book was not issued!\n";
            }
        } else {
            cout << "Book not found!\n";
        }
    }

    void displayAllBooks() {
        if (bookMap.empty()) {
            cout << "No books in library.\n";
            return;
        }

        cout << "\nLibrary Books:\n";
        for (auto &pair : bookMap) {
            Book b = pair.second;
            cout << "ID: " << b.id
                 << " | Title: " << b.title
                 << " | Author: " << b.author
                 << " | Status: " << (b.isIssued ? "Issued" : "Available") << endl;
        }
    }
};

int main() {
    Library lib;
    int choice, id;
    string title, author;

    while (true) {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Add Book\n";
        cout << "2. Remove Book\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Display All Books\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Title: ";
            getline(cin, title);
            cout << "Enter Author: ";
            getline(cin, author);
            lib.addBook(id, title, author);
            break;

        case 2:
            cout << "Enter ID: ";
            cin >> id;
            lib.removeBook(id);
            break;

        case 3:
            cout << "Enter ID: ";
            cin >> id;
            lib.searchBook(id);
            break;

        case 4:
            cout << "Enter ID: ";
            cin >> id;
            lib.issueBook(id);
            break;

        case 5:
            cout << "Enter ID: ";
            cin >> id;
            lib.returnBook(id);
            break;

        case 6:
            lib.displayAllBooks();
            break;

        case 0:
            cout << "Exiting...\n";
            return 0;

        default:
            cout << "Invalid choice!\n";
        }
    }
}