#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <limits>

using namespace std;

// Book Class
class Book {
private:
    int id;
    string title;
    string author;
    bool borrowed;

public:
    Book(int i, string t, string a, bool b = false) {
        id = i;
        title = t;
        author = a;
        borrowed = b;
    }

    int getId() const {
        return id;
    }

    string getTitle() const {
        return title;
    }

    string getAuthor() const {
        return author;
    }

    bool isBorrowed() const {
        return borrowed;
    }

    void borrowBook() {
        borrowed = true;
    }

    void returnBook() {
        borrowed = false;
    }

    void display() const {
        cout << "\nID: " << id;
        cout << "\nTitle: " << title;
        cout << "\nAuthor: " << author;
        cout << "\nStatus: "
             << (borrowed ? "Borrowed" : "Available");
        cout << "\n-----------------------------\n";
    }
};

// Library Class
class Library {
private:
    vector<Book> books;
    const string filename = "books.txt";

public:

    // Load books from file
    void loadBooks() {
        ifstream file(filename.c_str());

        if (!file.is_open())
            return;

        int id;
        string title, author;
        bool borrowed;

        while (file >> id) {
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, title))
                break;

            if (!getline(file, author))
                break;

            if (!(file >> borrowed))
                break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            books.push_back(Book(id, title, author, borrowed));
        }

        file.close();
    }

    // Save books to file
    void saveBooks() {
        ofstream file(filename.c_str());

        for (size_t i = 0; i < books.size(); i++) {
            file << books[i].getId() << endl;
            file << books[i].getTitle() << endl;
            file << books[i].getAuthor() << endl;
            file << books[i].isBorrowed() << endl;
        }

        file.close();
    }

    // Add a new book
    void addBook() {
        int id;
        string title, author;

        cout << "\nEnter Book ID: ";
        if (!(cin >> id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        for (size_t i = 0; i < books.size(); i++) {
            if (books[i].getId() == id) {
                cout << "This ID already exists!\n";
                return;
            }
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        if (title.empty() || author.empty()) {
            cout << "Title and author cannot be empty!\n";
            return;
        }

        books.push_back(Book(id, title, author));

        saveBooks();

        cout << "\nBook added successfully!\n";
    }

    // Display all books
    void displayBooks() {
        if (books.empty()) {
            cout << "\nNo books available!\n";
            return;
        }

        cout << "\n===== BOOK LIST =====\n";

        for (size_t i = 0; i < books.size(); i++) {
            books[i].display();
        }
    }

    // Search for a book
    void searchBook() {
        string title;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nEnter book title to search: ";
        getline(cin, title);

        bool found = false;

        for (size_t i = 0; i < books.size(); i++) {
            if (books[i].getTitle().find(title) != string::npos) {
                books[i].display();
                found = true;
            }
        }

        if (!found)
            cout << "\nBook not found!\n";
    }

    // Delete a book
    void deleteBook() {
        int id;

        cout << "\nEnter Book ID to delete: ";
        if (!(cin >> id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        for (vector<Book>::iterator it = books.begin();
             it != books.end(); ++it) {

            if (it->getId() == id) {

                if (it->isBorrowed()) {
                    cout << "Cannot delete a borrowed book!\n";
                    return;
                }

                books.erase(it);
                saveBooks();

                cout << "\nBook deleted successfully!\n";
                return;
            }
        }

        cout << "\nBook not found!\n";
    }

    // Borrow a book
    void borrowBook() {
        int id;

        cout << "\nEnter Book ID to borrow: ";

        if (!(cin >> id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        for (size_t i = 0; i < books.size(); i++) {

            if (books[i].getId() == id) {

                if (books[i].isBorrowed()) {
                    cout << "\nThis book is already borrowed!\n";
                    return;
                }

                books[i].borrowBook();
                saveBooks();

                cout << "\nBook borrowed successfully!\n";
                return;
            }
        }

        cout << "\nBook not found!\n";
    }

    // Return a book
    void returnBook() {
        int id;

        cout << "\nEnter Book ID to return: ";

        if (!(cin >> id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        for (size_t i = 0; i < books.size(); i++) {

            if (books[i].getId() == id) {

                if (!books[i].isBorrowed()) {
                    cout << "\nThis book is already available!\n";
                    return;
                }

                books[i].returnBook();
                saveBooks();

                cout << "\nBook returned successfully!\n";
                return;
            }
        }

        cout << "\nBook not found!\n";
    }

    // Display borrowed books
    void displayBorrowedBooks() {
        bool found = false;

        cout << "\n===== BORROWED BOOKS =====\n";

        for (size_t i = 0; i < books.size(); i++) {

            if (books[i].isBorrowed()) {
                books[i].display();
                found = true;
            }
        }

        if (!found)
            cout << "\nNo borrowed books!\n";
    }
};

// Main Function
int main() {

    Library library;

    library.loadBooks();

    int choice;

    do {
        cout << "\n================================";
        cout << "\n   SMART LIBRARY MANAGEMENT";
        cout << "\n================================";
        cout << "\n1. Add Book";
        cout << "\n2. Display All Books";
        cout << "\n3. Search Book";
        cout << "\n4. Delete Book";
        cout << "\n5. Borrow Book";
        cout << "\n6. Return Book";
        cout << "\n7. Display Borrowed Books";
        cout << "\n0. Exit";
        cout << "\n================================";
        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cout << "\nInvalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {

        case 1:
            library.addBook();
            break;

        case 2:
            library.displayBooks();
            break;

        case 3:
            library.searchBook();
            break;

        case 4:
            library.deleteBook();
            break;

        case 5:
            library.borrowBook();
            break;

        case 6:
            library.returnBook();
            break;

        case 7:
            library.displayBorrowedBooks();
            break;
            case 0:
            cout << "\nThank you for using Smart Library!\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}