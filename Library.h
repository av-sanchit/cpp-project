#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include <vector>
#include <string>

using namespace std;

class Library {
private:
    vector<Book> books;
    vector<string> borrowingHistory;
    string bookDataFile;
    string historyLogFile;
    int nextBookID;

    void loadBooksFromFile();
    void saveBooksToFile() const;
    void loadHistoryFromFile();
    void saveHistoryToFile() const;
    int findBookIndexByID(int id);
    int getNextBookID();
    string getCurrentTimestamp() const;

    string getStringInput(const string& prompt);
    int getIntInput(const string& prompt);
    int getYearInput(const string& prompt);

public:
    Library(const string& bookFile, const string& logFile);
    ~Library();

    void addBook();
    void deleteBook();
    void updateBook();
    void borrowBook();
    void returnBook();

    void searchByID();
    void searchByTitle();
    void searchByAuthor();

    void displayAllBooks() const;
    void displayAvailableBooks() const;
    void displayBorrowedBooks() const;
    void displayBorrowingHistory() const;
};

#endif