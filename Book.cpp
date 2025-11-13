#include "Book.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

Book::Book(int id, const string& title, const string& author,
           const string& genre, int year, bool available, 
           const string& borrower)
    : bookID(id), title(title), author(author), genre(genre), 
      pubYear(year), isAvailable(available), borrowerName(borrower) {}

int Book::getID() const { return bookID; }
string Book::getTitle() const { return title; }
string Book::getAuthor() const { return author; }
string Book::getGenre() const { return genre; }
int Book::getPubYear() const { return pubYear; }
bool Book::getAvailability() const { return isAvailable; }
string Book::getBorrowerName() const { return borrowerName; }

void Book::setTitle(const string& newTitle) { title = newTitle; }
void Book::setAuthor(const string& newAuthor) { author = newAuthor; }
void Book::setGenre(const string& newGenre) { genre = newGenre; }
void Book::setPubYear(int newYear) { pubYear = newYear; }

void Book::borrowBook(const string& borrower) {
    if (isAvailable) {
        isAvailable = false;
        borrowerName = borrower;
    }
}

void Book::returnBook() {
    if (!isAvailable) {
        isAvailable = true;
        borrowerName = "";
    }
}

void Book::display() const {
    cout << "| " << left << setw(5) << bookID
         << "| " << setw(30) << title
         << "| " << setw(20) << author
         << "| " << setw(15) << genre
         << "| " << setw(6) << pubYear
         << "| " << setw(12) << (isAvailable ? "Available" : "Borrowed")
         << "|";
    if (!isAvailable) {
        cout << " By: " << borrowerName;
    }
    cout << endl;
}

string Book::toFileString() const {
    stringstream ss;
    ss << bookID << "|" << title << "|" << author << "|" << genre << "|"
       << pubYear << "|" << isAvailable << "|" << borrowerName;
    return ss.str();
}