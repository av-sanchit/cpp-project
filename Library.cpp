#include "Library.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip> // For std::setw
#include <algorithm> // For std::find_if, std::transform
#include <limits>    // For std::numeric_limits
#include <ctime>     // For timestamp

// --- Helper: Utility function to display a section header ---
void printHeader(const std::string& title) {
    std::cout << "\n--- " << title << " ---" << std::endl;
}

// --- Helper: Display formatted table header for books ---
void printBookTableHeader() {
    std::cout << "------------------------------------------------------------------------------------------------------------------\n";
    std::cout << "| " << std::left << std::setw(5) << "ID"
              << "| " << std::setw(30) << "Title"
              << "| " << std::setw(20) << "Author"
              << "| " << std::setw(15) << "Genre"
              << "| " << std::setw(6) << "Year"
              << "| " << std::setw(12) << "Status"
              << "|\n";
    std::cout << "------------------------------------------------------------------------------------------------------------------\n";
}

// --- Constructor ---
Library::Library(const std::string& bookFile, const std::string& logFile)
    : bookDataFile(bookFile), historyLogFile(logFile), nextBookID(1) {
    loadBooksFromFile();
    loadHistoryFromFile();
}

// --- Destructor ---
Library::~Library() {
    saveBooksToFile();
    saveHistoryToFile();
    std::cout << "\nLibrary data saved. Shutting down." << std::endl;
}

// --- Private Input Validation Helpers ---

/**
 * @brief Safely gets a non-empty string from the user.
 */
std::string Library::getStringInput(const std::string& prompt) {
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        if (!input.empty()) {
            break;
        }
        std::cout << "Input cannot be empty. Please try again.\n";
    }
    return input;
}

/**
 * @brief Safely gets an integer from the user.
 */
int Library::getIntInput(const std::string& prompt) {
    int value;
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        std::stringstream ss(input);
        
        // Check if input is a valid integer and nothing else is left
        if (ss >> value && ss.eof()) {
            break;
        }
        std::cout << "Invalid input. Please enter a whole number.\n";
    }
    return value;
}

/**
 * @brief Safely gets a valid publication year.
 */
int Library::getYearInput(const std::string& prompt) {
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    int currentYear = now->tm_year + 1900; // Get current year

    int year;
    while (true) {
        year = getIntInput(prompt);
        if (year > 0 && year <= currentYear) {
            break;
        }
        std::cout << "Invalid year. Must be between 1 and " 
                  << currentYear << ".\n";
    }
    return year;
}


// --- Private File I/O Helpers ---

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
    nextBookID = maxID + 1; // Set next ID to be one higher than max
    inFile.close();
}

void Library::saveBooksToFile() const {
    std::ofstream outFile(bookDataFile);
    if (!outFile) {
        std::cerr << "Error: Could not save book data to file." << std::endl;
        return;
    }
    for (const auto& book : books) {
        outFile << book.toFileString() << "\n";
    }
    outFile.close();
}

void Library::loadHistoryFromFile() {
    std::ifstream inFile(historyLogFile);
    if (!inFile) {
        std::cout << "History log file not found. A new one will be created." 
                  << std::endl;
        return;
    }
    std::string line;
    while (std::getline(inFile, line)) {
        if (!line.empty()) {
            borrowingHistory.push_back(line);
        }
    }
    inFile.close();
}

void Library::saveHistoryToFile() const {
    std::ofstream outFile(historyLogFile);
    if (!outFile) {
        std::cerr << "Error: Could not save history log to file." << std::endl;
        return;
    }
    for (const auto& log : borrowingHistory) {
        outFile << log << "\n";
    }
    outFile.close();
}

// --- Private Helper Functions ---

int Library::findBookIndexByID(int id) {
    for (size_t i = 0; i < books.size(); ++i) {
        if (books[i].getID() == id) {
            return static_cast<int>(i); // Return index
        }
    }
    return -1; // Not found
}

int Library::getNextBookID() {
    return nextBookID++; // Return current ID and then increment
}

std::string Library::getCurrentTimestamp() const {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[80];
    strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", ltm);
    return std::string(buffer);
}

// --- Public Main Feature Implementations ---

void Library::addBook() {
    printHeader("ADD NEW BOOK");
    std::string title = getStringInput("Enter Title: ");
    std::string author = getStringInput("Enter Author: ");
    std::string genre = getStringInput("Enter Genre: ");
    int year = getYearInput("Enter Publication Year: ");
    
    int newID = getNextBookID();
    books.emplace_back(newID, title, author, genre, year); // Uses constructor
    
    std::cout << "\nBook added successfully!" << std::endl;
    std::cout << "New Book ID: " << newID << std::endl;
}

void Library::deleteBook() {
    printHeader("DELETE BOOK");
    int id = getIntInput("Enter Book ID to delete: ");
    
    int index = findBookIndexByID(id);
    if (index != -1) {
        if (!books[index].getAvailability()) {
            std::cout << "Error: Cannot delete a book that is currently borrowed."
                      << std::endl;
            return;
        }

        std::cout << "Book found:" << std::endl;
        printBookTableHeader();
        books[index].display();
        std::cout << "------------------------------------------------------------------------------------------------------------------\n";
        
        std::string confirm = getStringInput("Are you sure you want to delete this book? (y/n): ");
        if (confirm == "y" || confirm == "Y") {
            books.erase(books.begin() + index);
            std::cout << "Book deleted successfully." << std::endl;
        } else {
            std::cout << "Deletion cancelled." << std::endl;
        }
    } else {
        std::cout << "Error: Book with ID " << id << " not found." << std::endl;
    }
}

void Library::updateBook() {
    printHeader("UPDATE BOOK DETAILS");
    int id = getIntInput("Enter Book ID to update: ");
    
    int index = findBookIndexByID(id);
    if (index == -1) {
        std::cout << "Error: Book with ID " << id << " not found." << std::endl;
        return;
    }

    std::cout << "Book found. Current details:" << std::endl;
    printBookTableHeader();
    books[index].display();
    std::cout << "------------------------------------------------------------------------------------------------------------------\n";

    std::cout << "What do you want to update?\n";
    std::cout << "  1. Title\n";
    std::cout << "  2. Author\n";
    std::cout << "  3. Genre\n";
    std::cout << "  4. Publication Year\n";
    std::cout << "  0. Cancel\n";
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
            std::cout << "Update cancelled." << std::endl;
            return;
        default:
            std::cout << "Invalid choice." << std::endl;
            return;
    }
    std::cout << "Book details updated successfully." << std::endl;
}

void Library::borrowBook() {
    printHeader("BORROW BOOK");
    int id = getIntInput("Enter Book ID to borrow: ");
    
    int index = findBookIndexByID(id);
    if (index == -1) {
        std::cout << "Error: Book with ID " << id << " not found." << std::endl;
        return;
    }

    if (!books[index].getAvailability()) {
        std::cout << "Error: Book is already borrowed by " 
                  << books[index].getBorrowerName() << "." << std::endl;
        return;
    }

    std::string borrower = getStringInput("Enter borrower's name: ");
    books[index].borrowBook(borrower);
    
    // Log the transaction
    std::string log = "[" + getCurrentTimestamp() + "] BORROW: Book ID " 
                    + std::to_string(id) + " ('" + books[index].getTitle() 
                    + "') by " + borrower;
    borrowingHistory.push_back(log);
    
    std::cout << "Book borrowed successfully." << std::endl;
}

void Library::returnBook() {
    printHeader("RETURN BOOK");
    int id = getIntInput("Enter Book ID to return: ");
    
    int index = findBookIndexByID(id);
    if (index == -1) {
        std::cout << "Error: Book with ID " << id << " not found." << std::endl;
        return;
    }

    if (books[index].getAvailability()) {
        std::cout << "Error: This book is already marked as available." 
                  << std::endl;
        return;
    }

    std::string borrower = books[index].getBorrowerName();
    books[index].returnBook();

    // Log the transaction
    std::string log = "[" + getCurrentTimestamp() + "] RETURN: Book ID " 
                    + std::to_string(id) + " ('" + books[index].getTitle() 
                    + "') from " + borrower;
    borrowingHistory.push_back(log);
    
    std::cout << "Book returned successfully." << std::endl;
}


// --- Public Search and Display Implementations ---

void Library::searchByID() {
    printHeader("SEARCH BY ID");
    int id = getIntInput("Enter Book ID to search for: ");
    
    int index = findBookIndexByID(id);
    if (index != -1) {
        std::cout << "Book found:" << std::endl;
        printBookTableHeader();
        books[index].display();
        std::cout << "------------------------------------------------------------------------------------------------------------------\n";
    } else {
        std::cout << "Book with ID " << id << " not found." << std::endl;
    }
}

// Helper function for case-insensitive string comparison
bool caseInsensitiveFind(std::string data, std::string query) {
    std::transform(data.begin(), data.end(), data.begin(), ::tolower);
    std::transform(query.begin(), query.end(), query.begin(), ::tolower);
    return data.find(query) != std::string::npos;
}

void Library::searchByTitle() {
    printHeader("SEARCH BY TITLE");
    std::string titleQuery = getStringInput("Enter Title (or part of title) to search: ");
    
    bool found = false;
    printBookTableHeader();
    for (const auto& book : books) {
        if (caseInsensitiveFind(book.getTitle(), titleQuery)) {
            book.display();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No books found matching that title." << std::endl;
    } else {
        std::cout << "------------------------------------------------------------------------------------------------------------------\n";
    }
}

void Library::searchByAuthor() {
    printHeader("SEARCH BY AUTHOR");
    std::string authorQuery = getStringInput("Enter Author (or part of name) to search: ");
    
    bool found = false;
    printBookTableHeader();
    for (const auto& book : books) {
        if (caseInsensitiveFind(book.getAuthor(), authorQuery)) {
            book.display();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No books found matching that author." << std::endl;
    } else {
        std::cout << "------------------------------------------------------------------------------------------------------------------\n";
    }
}

void Library::displayAllBooks() const {
    printHeader("ALL BOOKS IN LIBRARY");
    if (books.empty()) {
        std::cout << "The library is empty." << std::endl;
        return;
    }
    
    printBookTableHeader();
    for (const auto& book : books) {
        book.display();
    }
    std::cout << "------------------------------------------------------------------------------------------------------------------\n";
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
        std::cout << "No books are currently available." << std::endl;
    } else {
        std::cout << "------------------------------------------------------------------------------------------------------------------\n";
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
        std::cout << "No books are currently borrowed." << std::endl;
    } else {
        std::cout << "------------------------------------------------------------------------------------------------------------------\n";
    }
}

void Library::displayBorrowingHistory() const {
    printHeader("BORROWING HISTORY LOG");
    if (borrowingHistory.empty()) {
        std::cout << "No borrowing history found." << std::endl;
        return;
    }
    
    for (const auto& log : borrowingHistory) {
        std::cout << log << std::endl;
    }
}