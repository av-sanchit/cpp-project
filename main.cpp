#include "Library.h"
#include <iostream>
#include <limits> // For std::numeric_limits
#include <string>
#include <sstream>

/**
 * @brief Clears the console screen (cross-platform-ish).
 */
void clearConsole() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/**
 * @brief Displays the main menu options to the user.
 */
void displayMenu() {
    std::cout << "\n==========================================" << std::endl;
    std::cout << "   LIBRARY MANAGEMENT SYSTEM" << std::endl;
    std::cout << "==========================================" << std::endl;
    std::cout << "1.  Add New Book" << std::endl;
    std::cout << "2.  Delete Book" << std::endl;
    std::cout << "3.  Update Book Details" << std::endl;
    std::cout << "4.  Borrow Book" << std::endl;
    std::cout << "5.  Return Book" << std::endl;
    std::cout << "--- Search & Display ---" << std::endl;
    std::cout << "6.  Search by Book ID" << std::endl;
    std::cout << "7.  Search by Title" << std::endl;
    std::cout << "8.  Search by Author" << std::endl;
    std::cout << "9.  Display All Books" << std::endl;
    std::cout << "10. Display Available Books" << std::endl;
    std::cout << "11. Display Borrowed Books" << std::endl;
    std::cout << "12. Display Borrowing History" << std::endl;
    std::cout << "---" << std::endl;
    std::cout << "0.  Save and Exit" << std::endl;
    std::cout << "==========================================" << std::endl;
    std::cout << "Enter your choice: ";
}

/**
 * @brief Pauses execution and waits for the user to press Enter.
 */
void pause() {
    std::cout << "\nPress Enter to continue..." << std::endl;
    std::cin.get(); // Waits for user to press Enter
}

/**
 * @brief Safely gets the user's menu choice.
 */
int getMenuChoice() {
    int choice = -1;
    std::string input;
    
    while (true) {
        std::getline(std::cin, input);
        std::stringstream ss(input);
        
        // Check if input is a valid integer and nothing else
        if (ss >> choice && ss.eof()) {
            if (choice >= 0 && choice <= 12) {
                return choice; // Valid choice
            }
        }
        std::cout << "Invalid choice. Please enter a number between 0 and 12: ";
    }
}

int main() {
    // Initialize the library, specifying the data files
    Library myLibrary("books.dat", "history.log");
    int choice;

    while (true) {
        clearConsole();
        displayMenu();
        choice = getMenuChoice();

        // Handle the newline character left by getMenuChoice's getline
        // (No, getMenuChoice uses getline, so the buffer is clear.
        // And all helper functions in Library also use getline.
        // This makes input handling robust.)

        switch (choice) {
            case 1:  myLibrary.addBook();                break;
            case 2:  myLibrary.deleteBook();             break;
            case 3:  myLibrary.updateBook();             break;
            case 4:  myLibrary.borrowBook();             break;
            case 5:  myLibrary.returnBook();             break;
            case 6:  myLibrary.searchByID();             break;
            case 7:  myLibrary.searchByTitle();          break;
            case 8:  myLibrary.searchByAuthor();         break;
            case 9:  myLibrary.displayAllBooks();        break;
            case 10: myLibrary.displayAvailableBooks();  break;
            case 11: myLibrary.displayBorrowedBooks();   break;
            case 12: myLibrary.displayBorrowingHistory();break;
            case 0:  
                // Destructor will be called automatically, saving data
                return 0;
            default:
                // This case should not be reachable due to getMenuChoice
                std::cout << "Invalid choice. Please try again." << std::endl;
                break;
        }

        if (choice != 0) {
            pause();
        }
    }

    return 0; // Should not be reached
}
