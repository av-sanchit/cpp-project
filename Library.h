#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include <vector>
#include <string>

class Library {
private:
    std::vector<Book> books;              // Collection of all books
    std::vector<std::string> borrowingHistory; // Log of all transactions
    std::string bookDataFile;       // File to store book data
    std::string historyLogFile;     // File to store history log
    int nextBookID;                 // Counter for new unique book IDs

    // --- Private Helper Functions ---
    /**
     * @brief Loads the book collection from the data file on startup.
     */
    void loadBooksFromFile();

    /**
     * @brief Saves the current book collection to the data file on exit.
     */
    void saveBooksToFile() const;

    /**
     * @brief Loads the borrowing history from the log file on startup.
     */
    void loadHistoryFromFile();

    /**
     * @brief Saves the current borrowing history to the log file on exit.
     */
    void saveHistoryToFile() const;

    /**
     * @brief Finds the index of a book in the 'books' vector by its ID.
     * @param id The ID of the book to find.
     * @return The index of the book, or -1 if not found.
     */
    int findBookIndexByID(int id);

    /**
     * @brief Generates and returns a new unique ID for a book.
     */
    int getNextBookID();

    /**
     * @brief Gets the current date/time as a string for logging.
     */
    std::string getCurrentTimestamp() const;

    // --- Private Input Validation Helpers ---
    std::string getStringInput(const std::string& prompt);
    int getIntInput(const std::string& prompt);
    int getYearInput(const std::string& prompt);

public:
    /**
     * @brief Constructor: Initializes the library, setting file paths
     * and loading data.
     */
    Library(const std::string& bookFile, const std::string& logFile);

    /**
     * @brief Destructor: Saves all data to files before closing.
     */
    ~Library();

    // --- Main Feature Implementations ---
    void addBook();
    void deleteBook();
    void updateBook();
    void borrowBook();
    void returnBook();

    // --- Search and Display ---
    void searchByID();
    void searchByTitle();
    void searchByAuthor();

    void displayAllBooks() const;
    void displayAvailableBooks() const;
    void displayBorrowedBooks() const;
    void displayBorrowingHistory() const;
};

#endif // LIBRARY_H