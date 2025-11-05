#ifndef BOOK_H
#define BOOK_H

#include <string>

class Book {
private:
    int bookID;
    std::string title;
    std::string author;
    std::string genre;
    int pubYear;
    bool isAvailable;
    std::string borrowerName; // Holds the name of the user who borrowed it

public:
    // Constructor
    Book(int id, const std::string& title, const std::string& author,
         const std::string& genre, int year, bool available = true, 
         const std::string& borrower = "");

    // --- Getters ---
    int getID() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getGenre() const;
    int getPubYear() const;
    bool getAvailability() const;
    std::string getBorrowerName() const;

    // --- Setters (for updating) ---
    void setTitle(const std::string& newTitle);
    void setAuthor(const std::string& newAuthor);
    void setGenre(const std::string& newGenre);
    void setPubYear(int newYear);

    // --- Core Functionality ---
    /**
     * @brief Marks the book as borrowed by a user.
     * @param borrower The name of the person borrowing the book.
     */
    void borrowBook(const std::string& borrower);

    /**
     * @brief Marks the book as returned and available.
     */
    void returnBook();

    /**
     * @brief Displays the book's details in a formatted line.
     */
    void display() const;

    /**
     * @brief Converts book data into a single string for file storage.
     * @return A pipe-delimited string of the book's data.
     */
    std::string toFileString() const;
};

#endif // BOOK_H