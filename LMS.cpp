#include <iostream>
#include <string>
using namespace std;

const int MAX_BOOKS = 50;
const int MAX_USERS = 20;
const int MAX_BORROW = 3;

string book_isbn[MAX_BOOKS];
string book_title[MAX_BOOKS];
int book_copies[MAX_BOOKS];
int book_left[MAX_BOOKS];
int book_count = 0;

string user_id[MAX_USERS];
string user_name[MAX_USERS];
int user_count = 0;

string borrowed[MAX_USERS][MAX_BORROW];
int borrow_count[MAX_USERS];

int find_book(string isbn) {
    for(int i = 0; i < book_count; i++) {
        if(book_isbn[i] == isbn) return i;
    }
    return -1;
}

int find_user(string id) {
    for(int i = 0; i < user_count; i++) {
        if(user_id[i] == id) return i;
    }
    return -1;
}

bool already_borrowed(int u, string isbn) {
    for(int i = 0; i < borrow_count[u]; i++) {
        if(borrowed[u][i] == isbn) return true;
    }
    return false;
}

int main() {
    int choice;
    string isbn, title, id, name;
    int copies, pos, i;

    cout << "=== School Library ===\n";

    while(true) {
        cout << "\n1. Add Book\n";
        cout << "2. Add Student\n";
        cout << "3. Borrow Book\n";
        cout << "4. Return Book\n";
        cout << "5. Show All Books\n";
        cout << "6. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if(choice == 6) break;

        if(choice == 1) { // Add Book
            if(book_count >= MAX_BOOKS) {
                cout << "Library full!\n";
                continue;
            }
            cout << "ISBN: ";      cin >> isbn;
            cout << "Title: ";     cin.ignore(); getline(cin, title);
            cout << "Copies: ";    cin >> copies;

            if(copies <= 0) {
                cout << "Invalid number of copies\n";
                continue;
            }

            book_isbn[book_count]   = isbn;
            book_title[book_count]  = title;
            book_copies[book_count] = copies;
            book_left[book_count]   = copies;
            book_count++;
            cout << "Book added.\n";
        }

        else if(choice == 2) { // Add Student
            if(user_count >= MAX_USERS) {
                cout << "Too many students!\n";
                continue;
            }
            cout << "Admission No: ";  cin >> id;
            cout << "Name: ";          cin.ignore(); getline(cin, name);

            user_id[user_count]   = id;
            user_name[user_count] = name;
            borrow_count[user_count] = 0;
            user_count++;
            cout << "Student added.\n";
        }

        else if(choice == 3) { // Borrow
            cout << "Admission No: "; cin >> id;
            cout << "ISBN: ";         cin >> isbn;

            int u = find_user(id);
            if(u == -1) {
                cout << "Student not found.\n";
                continue;
            }

            int b = find_book(isbn);
            if(b == -1) {
                cout << "Book not found.\n";
                continue;
            }

            if(book_left[b] == 0) {
                cout << "No copy available.\n";
                continue;
            }

            if(borrow_count[u] >= MAX_BORROW) {
                cout << "You can borrow max " << MAX_BORROW << " books.\n";
                continue;
            }

            if(already_borrowed(u, isbn)) {
                cout << "You already have this book.\n";
                continue;
            }

            book_left[b]--;
            borrowed[u][borrow_count[u]] = isbn;
            borrow_count[u]++;
            cout << "Borrowed successfully.\n";
        }

        else if(choice == 4) { // Return
            cout << "Admission No: "; cin >> id;
            cout << "ISBN: ";         cin >> isbn;

            int u = find_user(id);
            if(u == -1) {
                cout << "Student not found.\n";
                continue;
            }

            int b = find_book(isbn);
            if(b == -1) {
                cout << "Book not found.\n";
                continue;
            }

            bool found = false;
            for(i = 0; i < borrow_count[u]; i++) {
                if(borrowed[u][i] == isbn) {
                    found = true;
                    // shift left
                    for(int j = i; j < borrow_count[u]-1; j++) {
                        borrowed[u][j] = borrowed[u][j+1];
                    }
                    borrow_count[u]--;
                    book_left[b]++;
                    cout << "Returned successfully.\n";
                    break;
                }
            }
            if(!found) cout << "You didn't borrow this book.\n";
        }

        else if(choice == 5) { // Show books
            if(book_count == 0) {
                cout << "No books yet.\n";
                continue;
            }
            cout << "\nLibrary Books:\n";
            cout << "ISBN        Title                        Copies Left\n";
            cout << "------------------------------------------------\n";
            for(i = 0; i < book_count; i++) {
                cout << book_isbn[i] << "  "
                     << book_title[i];
                for(int sp = book_title[i].length(); sp < 28; sp++) cout << " ";
                cout << book_left[i] << "/" << book_copies[i] << "\n";
            }
        }

        else {
            cout << "Wrong choice. Try again.\n";
        }
    }

    cout << "Thank you. Goodbye!\n";
    return 0;
}


