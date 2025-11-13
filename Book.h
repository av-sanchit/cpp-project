#ifndef BOOK_H
#define BOOK_H

#include <string>

using namespace std;

class Book {
private:
    int bookID;
    string title;
    string author;
    string genre;
    int pubYear;
    bool isAvailable;
    string borrowerName;

public:
    Book(int id, const string& title, const string& author,
         const string& genre, int year, bool available = true, 
         const string& borrower = "");

    int getID() const;
    string getTitle() const;
    string getAuthor() const;
    string getGenre() const;
    int getPubYear() const;
    bool getAvailability() const;
    string getBorrowerName() const;

    void setTitle(const string& newTitle);
    void setAuthor(const string& newAuthor);
    void setGenre(const string& newGenre);
    void setPubYear(int newYear);

    void borrowBook(const string& borrower);
    void returnBook();
    void display() const;
    string toFileString() const;
};

#endif