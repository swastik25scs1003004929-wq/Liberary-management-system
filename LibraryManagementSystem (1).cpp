#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    bool issued;
    int issuedTo;

    Book() : id(0), issued(false), issuedTo(-1) {}

    Book(int i, string t, string a)
        : id(i), title(t), author(a), issued(false), issuedTo(-1) {}
};

class Member {
public:
    int id;
    string name;
    string phone;

    Member() : id(0) {}

    Member(int i, string n, string p)
        : id(i), name(n), phone(p) {}
};

class Library {
private:
    vector<Book> books;
    vector<Member> members;

public:
    void saveBooks() {
        ofstream file("books.txt");
        for (const Book& b : books) {
            file << b.id << "|" << b.title << "|" << b.author
                 << "|" << b.issued << "|" << b.issuedTo << endl;
        }
    }

    void loadBooks() {
        ifstream file("books.txt");
        if (!file) return;

        books.clear();
        string line;

        while (getline(file, line)) {
            size_t p1 = line.find("|");
            size_t p2 = line.find("|", p1 + 1);
            size_t p3 = line.find("|", p2 + 1);
            size_t p4 = line.find("|", p3 + 1);

            if (p1 == string::npos || p2 == string::npos ||
                p3 == string::npos || p4 == string::npos)
                continue;

            Book b;
            b.id = stoi(line.substr(0, p1));
            b.title = line.substr(p1 + 1, p2 - p1 - 1);
            b.author = line.substr(p2 + 1, p3 - p2 - 1);
            b.issued = stoi(line.substr(p3 + 1, p4 - p3 - 1));
            b.issuedTo = stoi(line.substr(p4 + 1));

            books.push_back(b);
        }
    }

    void saveMembers() {
        ofstream file("members.txt");
        for (const Member& m : members) {
            file << m.id << "|" << m.name << "|" << m.phone << endl;
        }
    }

    void loadMembers() {
        ifstream file("members.txt");
        if (!file) return;

        members.clear();
        string line;

        while (getline(file, line)) {
            size_t p1 = line.find("|");
            size_t p2 = line.find("|", p1 + 1);

            if (p1 == string::npos || p2 == string::npos)
                continue;

            Member m;
            m.id = stoi(line.substr(0, p1));
            m.name = line.substr(p1 + 1, p2 - p1 - 1);
            m.phone = line.substr(p2 + 1);

            members.push_back(m);
        }
    }

    void addBook() {
        int id;
        string title, author;

        cout << "\nEnter Book ID: ";
        cin >> id;
        cin.ignore();

        for (const Book& b : books) {
            if (b.id == id) {
                cout << "Book ID already exists!\n";
                return;
            }
        }

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        books.push_back(Book(id, title, author));
        saveBooks();

        cout << "\nBook added successfully!\n";
    }

    void addMember() {
        int id;
        string name, phone;

        cout << "\nEnter Member ID: ";
        cin >> id;
        cin.ignore();

        for (const Member& m : members) {
            if (m.id == id) {
                cout << "Member ID already exists!\n";
                return;
            }
        }

        cout << "Enter Member Name: ";
        getline(cin, name);

        cout << "Enter Phone Number: ";
        getline(cin, phone);

        members.push_back(Member(id, name, phone));
        saveMembers();

        cout << "\nMember added successfully!\n";
    }

    void displayBooks() {
        if (books.empty()) {
            cout << "\nNo books available.\n";
            return;
        }

        cout << "\n========== BOOK LIST ==========\n";

        for (const Book& b : books) {
            cout << "Book ID     : " << b.id << endl;
            cout << "Title       : " << b.title << endl;
            cout << "Author      : " << b.author << endl;

            if (b.issued)
                cout << "Status      : Issued to Member ID "
                     << b.issuedTo << endl;
            else
                cout << "Status      : Available\n";

            cout << "-------------------------------\n";
        }
    }

    void displayMembers() {
        if (members.empty()) {
            cout << "\nNo members registered.\n";
            return;
        }

        cout << "\n========== MEMBER LIST ==========\n";

        for (const Member& m : members) {
            cout << "Member ID : " << m.id << endl;
            cout << "Name      : " << m.name << endl;
            cout << "Phone     : " << m.phone << endl;
            cout << "---------------------------------\n";
        }
    }

    void issueBook() {
        int bookID, memberID;

        cout << "\nEnter Book ID: ";
        cin >> bookID;

        cout << "Enter Member ID: ";
        cin >> memberID;

        bool memberFound = false;

        for (const Member& m : members) {
            if (m.id == memberID) {
                memberFound = true;
                break;
            }
        }

        if (!memberFound) {
            cout << "\nMember not found!\n";
            return;
        }

        for (Book& b : books) {
            if (b.id == bookID) {
                if (b.issued) {
                    cout << "\nBook is already issued!\n";
                    return;
                }

                b.issued = true;
                b.issuedTo = memberID;
                saveBooks();

                cout << "\nBook issued successfully!\n";
                return;
            }
        }

        cout << "\nBook not found!\n";
    }

    void returnBook() {
        int bookID;

        cout << "\nEnter Book ID: ";
        cin >> bookID;

        for (Book& b : books) {
            if (b.id == bookID) {
                if (!b.issued) {
                    cout << "\nThis book is not currently issued.\n";
                    return;
                }

                b.issued = false;
                b.issuedTo = -1;
                saveBooks();

                cout << "\nBook returned successfully!\n";
                return;
            }
        }

        cout << "\nBook not found!\n";
    }

    void searchBook() {
        int choice;
        string keyword;

        cout << "\n1. Search by Title";
        cout << "\n2. Search by Author";
        cout << "\nEnter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice != 1 && choice != 2) {
            cout << "Invalid choice!\n";
            return;
        }

        cout << "Enter search keyword: ";
        getline(cin, keyword);

        transform(keyword.begin(), keyword.end(),
                  keyword.begin(), ::tolower);

        bool found = false;

        cout << "\n========== SEARCH RESULTS ==========\n";

        for (const Book& b : books) {
            string value = (choice == 1) ? b.title : b.author;

            transform(value.begin(), value.end(),
                      value.begin(), ::tolower);

            if (value.find(keyword) != string::npos) {
                cout << "\nBook ID : " << b.id << endl;
                cout << "Title   : " << b.title << endl;
                cout << "Author  : " << b.author << endl;
                cout << "Status  : "
                     << (b.issued ? "Issued" : "Available") << endl;

                found = true;
            }
        }

        if (!found)
            cout << "\nNo matching book found.\n";
    }

    void menu() {
        int choice;

        do {
            cout << "\n====================================";
            cout << "\n      LIBRARY MANAGEMENT SYSTEM";
            cout << "\n====================================";
            cout << "\n1. Add Book";
            cout << "\n2. Add Member";
            cout << "\n3. Display Books";
            cout << "\n4. Display Members";
            cout << "\n5. Issue Book";
            cout << "\n6. Return Book";
            cout << "\n7. Search Book";
            cout << "\n8. Exit";
            cout << "\n====================================";
            cout << "\nEnter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1: addBook(); break;
                case 2: addMember(); break;
                case 3: displayBooks(); break;
                case 4: displayMembers(); break;
                case 5: issueBook(); break;
                case 6: returnBook(); break;
                case 7: searchBook(); break;
                case 8:
                    cout << "\nThank you for using Library Management System!\n";
                    break;
                default:
                    cout << "\nInvalid choice! Please try again.\n";
            }
        } while (choice != 8);
    }
};

int main() {
    Library library;

    library.loadBooks();
    library.loadMembers();
    library.menu();

    return 0;
}
