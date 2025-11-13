#include "Library.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <ctime>

using namespace std;

void printHeader(const string& title) {
    cout << "\n--- " << title << " ---" << endl;
}

void printBookTableHeader() {
    cout << "------------------------------------------------------------------------------------------------------------------\n";
    cout << "| " << left << setw(5) << "ID"
         << "| " << setw(30) << "Title"
         << "| " << setw(20) << "Author"
         << "| " << setw(15) << "Genre"
         << "| " << setw(6) << "Year"
         << "| " << setw(12) << "Status"
         << "|\n";
    cout << "------------------------------------------------------------------------------------------------------------------\n";
}

Library::Library(const string& bookFile, const string& logFile)
    : bookDataFile(bookFile), historyLogFile(logFile), nextBookID(1) {
    loadBooksFromFile();
    loadHistoryFromFile();
}

Library::~Library() {
    saveBooksToFile();
    saveHistoryToFile();
    cout << "\nLibrary data saved. Shutting down." << endl;
}

string Library::getStringInput(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        if (!input.empty()) {
            break;
        }
        cout << "Input cannot be empty. Please try again.\n";
    }
    return input;
}

int Library::getIntInput(const string& prompt) {
    int value;
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        stringstream ss(input);
        
        // Check if input is a valid integer and nothing else is left
        if (ss >> value && ss.eof()) {
            break;
        }
        cout << "Invalid input. Please enter a whole number.\n";
    }
    return value;
}

int Library::getYearInput(const string& prompt) {
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    int currentYear = now->tm_year + 1900;

    int year;
    while (true) {
        year = getIntInput(prompt);
        if (year > 0 && year <= currentYear) {
            break;
        }
        cout << "Invalid year. Must be between 1 and " 
             << currentYear << ".\n";
    }
    return year;
}

void Library::loadBooksFromFile() {
    ifstream inFile(bookDataFile);
    if (!inFile) {
        cout << "Book data file not found. A new one will be created." 
             << endl;
        return;
    }

    string line;
    int maxID = 0;
    while (getline(inFile, line)) {
        stringstream ss(line);
        string segment;
        
        try {
            int id, year;
            string title, author, genre, s_available, borrower;
            bool available;

            getline(ss, segment, '|'); id = stoi(segment);
            getline(ss, title, '|');
            getline(ss, author, '|');
            getline(ss, genre, '|');
            getline(ss, segment, '|'); year = stoi(segment);
            getline(ss, s_available, '|'); available = (s_available == "1");
            getline(ss, borrower);

            books.emplace_back(id, title, author, genre, year, available, borrower);
            if (id > maxID) {
                maxID = id;
            }
        } catch (const exception& e) {
            cerr << "Error reading book data line: " << line 
                 << " -> " << e.what() << endl;
        }
    }
    nextBookID = maxID + 1;
    inFile.close();
}

void Library::loadBooksFromFile() {
    std::ifstream inFile(bookDataFile);
    if (!inFile) {
        std::cout << "Book data file not found. A new one will be created." 
                  << std::endl;
        return;
    }

    std::string line;
    int maxID = 0;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string segment;
        
        try {
            int id, year;
            std::string title, author, genre, s_available, borrower;
            bool available;

            std::getline(ss, segment, '|'); id = std::stoi(segment);
            std::getline(ss, title, '|');
            std::getline(ss, author, '|');
            std::getline(ss, genre, '|');
            std::getline(ss, segment, '|'); year = std::stoi(segment);
            std::getline(ss, s_available, '|'); available = (s_available == "1");
            std::getline(ss, borrower); // Read rest of the line

            books.emplace_back(id, title, author, genre, year, available, borrower);
            if (id > maxID) {
                maxID = id;
            }
        } catch (const std::exception& e) {
            std::cerr << "Error reading book data line: " << line 
                      << " -> " << e.what() << std::endl;
        }
    }
    nextBookID = maxID + 1;
    inFile.close();
}

void Library::saveBooksToFile() const {
    ofstream outFile(bookDataFile);
    if (!outFile) {
        cerr << "Error: Could not save book data to file." << endl;
        return;
    }
    for (const auto& book : books) {
        outFile << book.toFileString() << "\n";
    }
    outFile.close();
}

void Library::loadHistoryFromFile() {
    ifstream inFile(historyLogFile);
    if (!inFile) {
        cout << "History log file not found. A new one will be created." 
             << endl;
        return;
    }
    string line;
    while (getline(inFile, line)) {
        if (!line.empty()) {
            borrowingHistory.push_back(line);
        }
    }
    inFile.close();
}

void Library::saveHistoryToFile() const {
    ofstream outFile(historyLogFile);
    if (!outFile) {
        cerr << "Error: Could not save history log to file." << endl;
        return;
    }
    for (const auto& log : borrowingHistory) {
        outFile << log << "\n";
    }
    outFile.close();
}

int Library::findBookIndexByID(int id) {
    for (size_t i = 0; i < books.size(); ++i) {
        if (books[i].getID() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int Library::getNextBookID() {
    return nextBookID++;
}

string Library::getCurrentTimestamp() const {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[80];
    strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", ltm);
    return string(buffer);
}

void Library::addBook() {
    printHeader("ADD NEW BOOK");
    string title = getStringInput("Enter Title: ");
    string author = getStringInput("Enter Author: ");
    string genre = getStringInput("Enter Genre: ");
    int year = getYearInput("Enter Publication Year: ");
    
    int newID = getNextBookID();
    books.emplace_back(newID, title, author, genre, year);
    
    cout << "\nBook added successfully!" << endl;
    cout << "New Book ID: " << newID << endl;
}

void Library::deleteBook() {
    printHeader("DELETE BOOK");
    int id = getIntInput("Enter Book ID to delete: ");
    
    int index = findBookIndexByID(id);
    if (index != -1) {
        if (!books[index].getAvailability()) {
            cout << "Error: Cannot delete a book that is currently borrowed."
                 << endl;
            return;
        }

        cout << "Book found:" << endl;
        printBookTableHeader();
        books[index].display();
        cout << "------------------------------------------------------------------------------------------------------------------\n";
        
        string confirm = getStringInput("Are you sure you want to delete this book? (y/n): ");
        if (confirm == "y" || confirm == "Y") {
            books.erase(books.begin() + index);
            cout << "Book deleted successfully." << endl;
        } else {
            cout << "Deletion cancelled." << endl;
        }
    } else {
        cout << "Error: Book with ID " << id << " not found." << endl;
    }
}

void Library::updateBook() {
    printHeader("UPDATE BOOK DETAILS");
    int id = getIntInput("Enter Book ID to update: ");
    
    int index = findBookIndexByID(id);
    if (index == -1) {
        cout << "Error: Book with ID " << id << " not found." << endl;
        return;
    }

    cout << "Book found. Current details:" << endl;
    printBookTableHeader();
    books[index].display();
    cout << "------------------------------------------------------------------------------------------------------------------\n";

    cout << "What do you want to update?\n";
    cout << "  1. Title\n";
    cout << "  2. Author\n";
    cout << "  3. Genre\n";
    cout << "  4. Publication Year\n";
    cout << "  0. Cancel\n";
    int choice = getIntInput("Enter choice: ");

    switch (choice) {
        case 1:
            books[index].setTitle(getStringInput("Enter new Title: "));
            break;
        case 2:
            books[index].setAuthor(getStringInput("Enter new Author: "));
            break;
        case 3:
            books[index].setGenre(getStringInput("Enter new Genre: "));
            break;
        case 4:
            books[index].setPubYear(getYearInput("Enter new Publication Year: "));
            break;
        case 0:
            cout << "Update cancelled." << endl;
            return;
        default:
            cout << "Invalid choice." << endl;
            return;
    }
    cout << "Book details updated successfully." << endl;
}

void Library::borrowBook() {
    printHeader("BORROW BOOK");
    int id = getIntInput("Enter Book ID to borrow: ");
    
    int index = findBookIndexByID(id);
    if (index == -1) {
        cout << "Error: Book with ID " << id << " not found." << endl;
        return;
    }

    if (!books[index].getAvailability()) {
        cout << "Error: Book is already borrowed by " 
             << books[index].getBorrowerName() << "." << endl;
        return;
    }

    string borrower = getStringInput("Enter borrower's name: ");
    books[index].borrowBook(borrower);
    
    string log = "[" + getCurrentTimestamp() + "] BORROW: Book ID " 
                + to_string(id) + " ('" + books[index].getTitle() 
                + "') by " + borrower;
    borrowingHistory.push_back(log);
    
    cout << "Book borrowed successfully." << endl;
}

void Library::returnBook() {
    printHeader("RETURN BOOK");
    int id = getIntInput("Enter Book ID to return: ");
    
    int index = findBookIndexByID(id);
    if (index == -1) {
        cout << "Error: Book with ID " << id << " not found." << endl;
        return;
    }

    if (books[index].getAvailability()) {
        cout << "Error: This book is already marked as available." 
             << endl;
        return;
    }

    string borrower = books[index].getBorrowerName();
    books[index].returnBook();

    string log = "[" + getCurrentTimestamp() + "] RETURN: Book ID " 
                + to_string(id) + " ('" + books[index].getTitle() 
                + "') from " + borrower;
    borrowingHistory.push_back(log);
    
    cout << "Book returned successfully." << endl;
}

void Library::searchByID() {
    printHeader("SEARCH BY ID");
    int id = getIntInput("Enter Book ID to search for: ");
    
    int index = findBookIndexByID(id);
    if (index != -1) {
        cout << "Book found:" << endl;
        printBookTableHeader();
        books[index].display();
        cout << "------------------------------------------------------------------------------------------------------------------\n";
    } else {
        cout << "Book with ID " << id << " not found." << endl;
    }
}

bool caseInsensitiveFind(string data, string query) {
    transform(data.begin(), data.end(), data.begin(), ::tolower);
    transform(query.begin(), query.end(), query.begin(), ::tolower);
    return data.find(query) != string::npos;
}

void Library::searchByTitle() {
    printHeader("SEARCH BY TITLE");
    string titleQuery = getStringInput("Enter Title (or part of title) to search: ");
    
    bool found = false;
    printBookTableHeader();
    for (const auto& book : books) {
        if (caseInsensitiveFind(book.getTitle(), titleQuery)) {
            book.display();
            found = true;
        }
    }
    if (!found) {
        cout << "No books found matching that title." << endl;
    } else {
        cout << "------------------------------------------------------------------------------------------------------------------\n";
    }
}

void Library::searchByAuthor() {
    printHeader("SEARCH BY AUTHOR");
    string authorQuery = getStringInput("Enter Author (or part of name) to search: ");
    
    bool found = false;
    printBookTableHeader();
    for (const auto& book : books) {
        if (caseInsensitiveFind(book.getAuthor(), authorQuery)) {
            book.display();
            found = true;
        }
    }
    if (!found) {
        cout << "No books found matching that author." << endl;
    } else {
        cout << "------------------------------------------------------------------------------------------------------------------\n";
    }
}

void Library::displayAllBooks() const {
    printHeader("ALL BOOKS IN LIBRARY");
    if (books.empty()) {
        cout << "The library is empty." << endl;
        return;
    }
    
    printBookTableHeader();
    for (const auto& book : books) {
        book.display();
    }
    cout << "------------------------------------------------------------------------------------------------------------------\n";
}

void Library::displayAvailableBooks() const {
    printHeader("AVAILABLE BOOKS");
    bool found = false;
    printBookTableHeader();
    for (const auto& book : books) {
        if (book.getAvailability()) {
            book.display();
            found = true;
        }
    }
    if (!found) {
        cout << "No books are currently available." << endl;
    } else {
        cout << "------------------------------------------------------------------------------------------------------------------\n";
    }
}

void Library::displayBorrowedBooks() const {
    printHeader("BORROWED BOOKS");
    bool found = false;
    printBookTableHeader();
    for (const auto& book : books) {
        if (!book.getAvailability()) {
            book.display();
            found = true;
        }
    }
    if (!found) {
        cout << "No books are currently borrowed." << endl;
    } else {
        cout << "------------------------------------------------------------------------------------------------------------------\n";
    }
}

void Library::displayBorrowingHistory() const {
    printHeader("BORROWING HISTORY LOG");
    if (borrowingHistory.empty()) {
        cout << "No borrowing history found." << endl;
        return;
    }
    
    for (const auto& log : borrowingHistory) {
        cout << log << endl;
    }
}