#include "Library.h"
#include <iostream>
#include <limits>
#include <string>
#include <sstream>

using namespace std;

void clearConsole() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void displayMenu() {
    cout << "\n==========================================" << endl;
    cout << "   LIBRARY MANAGEMENT SYSTEM" << endl;
    cout << "==========================================" << endl;
    cout << "1.  Add New Book" << endl;
    cout << "2.  Delete Book" << endl;
    cout << "3.  Update Book Details" << endl;
    cout << "4.  Borrow Book" << endl;
    cout << "5.  Return Book" << endl;
    cout << "--- Search & Display ---" << endl;
    cout << "6.  Search by Book ID" << endl;
    cout << "7.  Search by Title" << endl;
    cout << "8.  Search by Author" << endl;
    cout << "9.  Display All Books" << endl;
    cout << "10. Display Available Books" << endl;
    cout << "11. Display Borrowed Books" << endl;
    cout << "12. Display Borrowing History" << endl;
    cout << "---" << endl;
    cout << "0.  Save and Exit" << endl;
    cout << "==========================================" << endl;
    cout << "Enter your choice: ";
}

/**
 * @brief Pauses execution and waits for the user to press Enter.
 */
void pause() {
    cout << "\nPress Enter to continue..." << endl;
    cin.get();
}

int getMenuChoice() {
    int choice = -1;
    string input;
    
    while (true) {
        getline(cin, input);
        stringstream ss(input);
        
        // Check if input is a valid integer and nothing else
        if (ss >> choice && ss.eof()) {
            if (choice >= 0 && choice <= 12) {
                return choice; // Valid choice
            }
        }
        cout << "Invalid choice. Please enter a number between 0 and 12: ";
    }
}

int main() {
    Library myLibrary("books.dat", "history.log");
    int choice;

    while (true) {
        clearConsole();
        displayMenu();
        choice = getMenuChoice();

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
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }

        if (choice != 0) {
            pause();
        }
    }

    return 0;
}
