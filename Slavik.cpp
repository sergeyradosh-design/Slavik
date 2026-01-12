// Slavik.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cstring>

using namespace std;
class Book {
private:
    char* title;
    char* author;
    int year;
public:
    Book(const char* t = "", const char* a = "", int y = 0) {
        title = new char[strlen(t) + 1];
        strcpy(title, t);

        author = new char[strlen(a) + 1];
        strcpy(author, a);

        year = y;
    }
    Book(const Book& other) {
        title = new char[strlen(other.title) + 1];
        strcpy(title, other.title);

        author = new char[strlen(other.author) + 1];
        strcpy(author, other.author);
        year = other.year;
    }
    ~Book() {
        delete[] title;
        delete[] author;
    }
    void setTitle(const char* t) {
        delete[] title;
        title = new char[strlen(t) + 1];
        strcpy(title, t);
    }
    void show() const {
        cout << "Title: " << title
            << ", Author: " << author
            << ", Year: " << year << endl;
    }
};
class Library {
private:
    char* name;
    Book* books;
    int bookCount;
public:
    Library(const char* n = "") {
        name = new char[strlen(n) + 1];
        strcpy(name, n);

        books = nullptr;
        bookCount = 0;
    }
    Library(const Library& other) {
        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);

        bookCount = other.bookCount;
        books = new Book[bookCount];

        for (int i = 0; i < bookCount; i++)
            books[i] = other.books[i];
    }
    ~Library() {
        delete[] name;
        delete[] books;
    }
    void addBook(const Book& b) {
        Book* temp = new Book[bookCount + 1];
        for (int i = 0; i < bookCount; i++)
            temp[i] = books[i];
        temp[bookCount] = b;
        delete[] books;
        books = temp;
        bookCount++;
    }
    void show() const {
        cout << "Library: " << name << endl;
        for (int i = 0; i < bookCount; i++)
            books[i].show();
        cout << endl;
    }
};
int main() {
    Book b1("1984", "George Orwell", 1949);
    Book b2("Dune", "Frank Herbert", 1965);
    Library lib1("Central Library");
    lib1.addBook(b1);
    lib1.addBook(b2);
    Library lib2 = lib1;
    b1.setTitle("Changed Title");
    lib1.addBook(b1);
    cout << "Original library:" << endl;
    lib1.show();
    cout << "Copied library:" << endl;
    lib2.show();
    return 0;
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
