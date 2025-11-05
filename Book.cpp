#include "Book.h"
#include <iostream>
#include <iomanip> // For std::setw
#include <sstream> // For std::stringstream

// Constructor implementation
Book::Book(int id, const std::string& title, const std::string& author,
           const std::string& genre, int year, bool available, 
           const std::string& borrower)
    : bookID(id), title(title), author(author), genre(genre), 
      pubYear(year), isAvailable(available), borrowerName(borrower) {}

// --- Getter Implementations ---
int Book::getID() const { return bookID; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
std::string Book::getGenre() const { return genre; }
int Book::getPubYear() const { return pubYear; }
bool Book::getAvailability() const { return isAvailable; }
std::string Book::getBorrowerName() const { return borrowerName; }

// --- Setter Implementations ---
void Book::setTitle(const std::string& newTitle) { title = newTitle; }
void Book::setAuthor(const std::string& newAuthor) { author = newAuthor; }
void Book::setGenre(const std::string& newGenre) { genre = newGenre; }
void Book::setPubYear(int newYear) { pubYear = newYear; }

// --- Core Functionality Implementations ---
void Book::borrowBook(const std::string& borrower) {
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
    std::cout << "| " << std::left << std::setw(5) << bookID
              << "| " << std::setw(30) << title
              << "| " << std::setw(20) << author
              << "| " << std::setw(15) << genre
              << "| " << std::setw(6) << pubYear
              << "| " << std::setw(12) << (isAvailable ? "Available" : "Borrowed")
              << "|";
    if (!isAvailable) {
        std::cout << " By: " << borrowerName;
    }
    std::cout << std::endl;
}

std::string Book::toFileString() const {
    std::stringstream ss;
    // Use a pipe '|' as a delimiter since other fields might have commas
    ss << bookID << "|" << title << "|" << author << "|" << genre << "|"
       << pubYear << "|" << isAvailable << "|" << borrowerName;
    return ss.str();
}