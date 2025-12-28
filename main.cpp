#include <iostream>
#include <map>
#include <cctype>
#include <tuple>

using namespace std;

int main()
{
    map<string, pair<string, string>> users;
    map<string, tuple<string, string, string, string, int>> books;
    map<int, tuple<string, string, string, string>> borrowHistory;
    string currentUser = "";
    string currentRole = "";
    string username, password, role, title, author, category, publisher, year, name, borrowDate;
    int choice1, choice2, quantity, modify;
    int borrowRef = 1000;
    bool isTrue = true;
    bool isCorrect = true;
    bool isAdmin = true;
    bool isStudent = true;
    while (isTrue){
        cout << "\nLibrary Management System" << endl;
        cout << "1. Sign-up \n2. Login \n3. Exit" << endl;
        cout << "Choice: ";
        cin >> choice1;

        if (choice1 == 1 ){
            cout << "\nRegistration" << endl;
            cout << "Username: ";
            cin >> username;
            if (users.find(username)!= users.end()) {
                cout << "Username already Existed." << endl;
            } else {
                cout << "Password: ";
                cin >> password;
                cout << "Enter Role [Admin | Student]: ";
                cin >> role;
                for (char& c : role) {
                        c = tolower(c);
                    }
                if (role != "admin" && role != "student") {
                    cout << "Invalid choice of role. Please check if you mistype the word or input an invalid Character." << endl;
                } else {
                    users[username] = make_pair(password, role);
                    cout << "Registration Successful!" << endl;
                }
            }
        } else if (choice1 == 2) {
            while (isCorrect) {
                cout << "\nLog-in Account" << endl;
                cout << "Username: ";
                cin >> username;
                cout << "Password: ";
                cin >> password;

                if (users.find(username) != users.end() && users[username].first == password){
                    currentUser = username;
                    currentRole = users[username].second;
                    isAdmin = true;
                    isStudent = true;
                    isCorrect = false;
                    for (char& c : currentRole) {
                        c = tolower(c);
                    }
                    cout << "Log-in Successfully" << endl;
                    cout << "\n===LIBRARY MANAGEMENT SYSTEM===" << endl;
                    cout << "Welcome, " << currentUser << endl;
                    cout << "Role: " << currentRole << endl;

                    if (currentRole == "student") {
                        while (isStudent) {
                        cout << "\n1. List of Book \n2. Borrow Book \n3. Return Book \n4. Borrowed \n5. Back" << endl;
                        cout << "Choice: ";
                        cin >> choice2;

                        switch (choice2){
                        case 1:{
                            cout << "\n===LIST OF BOOKS===" << endl;
                            if (books.empty()) {
                                    cout << "No books available.\n";
                                } else {
                                    bool anyBookShown = false;
                                    for (const auto& book : books) {
                                        if (get<4>(book.second) == 0) {
                                            continue;
                                        }
                                        anyBookShown = true;
                                        cout << "\nTitle: " << book.first << endl;
                                        cout << "Author: " << get<0>(book.second) << endl;
                                        cout << "Category: " << get<1>(book.second) << endl;
                                        cout << "Publisher: " << get<2>(book.second) << endl;
                                        cout << "Year: " << get<3>(book.second) << endl;
                                        cout << "Quantity: " << get<4>(book.second) << endl;
                                    }
                                    if (!anyBookShown) {
                                        cout << "No books available.\n";
                                    }
                                }
                                break;
                        }
                        case 2: {
                            cout << "\n===BORROW BOOK===" << endl;
                            cout << "Book Title: ";
                            cin.ignore();
                            getline(cin, title);

                            auto item = books.find(title);
                                if (item == books.end()){
                                    cout << "Book is not available or invalid title" << endl;
                                } else {
                                    int quantityCheck = get<4>(item->second);
                                    if (quantityCheck <=0){
                                        cout << "Book is out of stock." << endl;
                                    } else {

                                        cout << "Name of Borrower [Lastname, Firstname]: ";
                                        getline(cin, name);
                                        cout << "Borrow Date [MM|DD|YY]: ";
                                        cin.ignore();
                                        getline(cin, borrowDate);

                                        cout << "Book borrowed successfully!" << endl;
                                        quantityCheck--;
                                        borrowRef++;
                                        get<4>(item->second) = quantityCheck;
                                        borrowHistory[borrowRef] = make_tuple(currentUser,name, title, borrowDate);
                                        cout << "\n===Receipt===" << endl;
                                        cout << "Reference No: " << borrowRef << endl;
                                        cout << "Borrower: " << name << endl;
                                        cout << "Book Title: " << title << endl;
                                        cout << "Borrow Date: " << borrowDate << endl;

                                    }
                                }
                                break;
                            }
                        case 3: {
                            cout << "\n===RETURN BOOK===" << endl;
                            int ref;
                            cout << "Enter Referece Number: ";
                            cin >> ref;
                            cin.ignore();

                            auto item = borrowHistory.find(ref);
                            if (item != borrowHistory.end()) {
                                string borrower = get<0>(item->second);
                                string bookTitle = get<2>(item->second);

                                if (borrower == currentUser) {
                                    get<4>(books[bookTitle])++;
                                    borrowHistory.erase(ref);
                                    cout << "Book returned successfully!" << endl;
                                } else {
                                    cout << "Reference number not found in your History" << endl;
                                }

                            } else {
                                cout << "Reference number not found in your History" << endl;
                            }
                            break;
                        }
                        case 4: {
                            cout << "\n===BORROWED====" << endl;
                            bool foundCheck = false;
                            for (const auto& record : borrowHistory) {
                                if (get<0>(record.second) == currentUser) {
                                    cout << "\nReference No : " << record.first << endl;
                                    cout << "Name         : " << get<1>(record.second) << endl;
                                    cout << "Book Title   : " << get<2>(record.second) << endl;
                                    cout << "Borrow Date  : " << get<3>(record.second) << endl;
                                    foundCheck = true;
                                }
                            }
                            if (!foundCheck) {
                                cout << "No borrow history found." << endl;
                            }
                            break;
                        }
                        case 5:
                            cout << "Exiting" << endl;
                            isStudent = false;
                            break;
                        default:
                            cout << "Invalid choice!" << endl;
                        }}
                    } else if (currentRole == "admin") {
                        while (isAdmin) {
                            cout << "\n1. List of Book \n2. Add Book \n3. Remove Book \n4. Modify Book \n5. Back" << endl;
                            cout << "Choice: ";
                            cin >> choice2;

                            switch (choice2) {
                            case 1: {
                                cout << "\n===LIST OF BOOKS===" << endl;
                                if (books.empty()) {
                                    cout << "No books available.\n";
                                } else {
                                    bool anyBookShown = false;
                                    for (const auto& book : books) {
                                        if (get<4>(book.second) == 0) {
                                            continue;
                                        }
                                        anyBookShown = true;
                                        cout << "\nTitle: " << book.first << endl;
                                        cout << "Author: " << get<0>(book.second) << endl;
                                        cout << "Category: " << get<1>(book.second) << endl;
                                        cout << "Publisher: " << get<2>(book.second) << endl;
                                        cout << "Year: " << get<3>(book.second) << endl;
                                        cout << "Quantity: " << get<4>(book.second) << endl;
                                    }
                                    if (!anyBookShown) {
                                        cout << "No books available.\n";
                                    }
                                }
                                break;
                            }
                            case 2:
                                cout << "\n===ADD BOOK===" << endl;
                                cout << "Book Title: ";
                                cin.ignore();
                                getline(cin, title);

                                if (books.find(title) != books.end()) {
                                    cout << "Book is already existed!" << endl;
                                } else {
                                    cout << "Author Name: ";
                                    getline(cin, author);

                                    cout << "Category: ";
                                    getline(cin, category);

                                    cout << "Publisher: ";
                                    getline(cin, publisher);

                                    cout << "Year Publish: ";
                                    cin >> year;

                                    cout << "Quantity: ";
                                    cin >> quantity;
                                    cin.ignore();

                                    books[title] = make_tuple(author, category, publisher, year, quantity);
                                    cout << "Book Added!" << endl;
                                }
                                break;
                            case 3:
                                cout << "\n===REMOVE BOOK===" << endl;
                                cout << "Book Title: ";
                                cin.ignore();
                                getline(cin, title);

                                if (books.erase(title)) {
                                    cout << "Book Removed!" << endl;
                                } else {
                                    cout << "Book not found!" << endl;
                                }
                                break;
                            case 4: {
                                cout << "\n===MODIFY BOOK===" << endl;
                                cout << "Book Title: ";
                                cin.ignore();
                                getline(cin, title);

                                auto item = books.find(title);
                                if (item == books.end()){
                                    cout << "Book not found!" << endl;
                                } else {
                                    cout << "What do you want to modify?" << endl;
                                    cout << "1. Author \n2. Category \n3. Publisher \n4. Year \n5. Quantity \n6. Everything" << endl;
                                    cin >> modify;
                                    cin.ignore();

                                    switch (modify) {
                                case 1:
                                    cout << "New Author: ";
                                    getline(cin, author);
                                    get<0>(item->second) = author;
                                    cout << "Updated Successfully!" << endl;
                                    break;
                                case 2:
                                    cout << "New Category: ";
                                    getline(cin, category);
                                    get<1>(item->second) = category;
                                    cout << "Updated Successfully!" << endl;
                                    break;
                                case 3:
                                    cout << "New Publisher: ";
                                    getline(cin, publisher);
                                    get<2>(item->second) = publisher;
                                    cout << "Updated Successfully!" << endl;
                                    break;
                                case 4:
                                    cout << "New Year: ";
                                    cin >> year;
                                    get<3>(item->second) = year;
                                    cout << "Updated Successfully!" << endl;
                                    break;
                                case 5:
                                    cout << "New Quantity: ";
                                    cin >> quantity;
                                    get<4>(item->second) = quantity;
                                    cout << "Updated Successfully!" << endl;
                                    cin.ignore();
                                    break;
                                case 6:
                                    cout << "New Author: ";
                                    getline(cin, author);
                                    get<0>(item->second) = author;

                                    cout << "New Category: ";
                                    getline(cin, category);
                                    get<1>(item->second) = category;

                                    cout << "New Publisher: ";
                                    getline(cin, publisher);
                                    get<2>(item->second) = publisher;

                                    cout << "New Year: ";
                                    cin >> year;
                                    get<3>(item->second) = year;

                                    cout << "New Quantity: ";
                                    cin >> quantity;
                                    get<4>(item->second) = quantity;

                                    cout << "Updated Successfully!" << endl;
                                    cin.ignore();
                                    break;
                                default:
                                    cout << "Invalid Input" << endl;
                                    }
                                }
                                break;
                            }
                            case 5:
                                cout << "Exiting" << endl;
                                isAdmin = false;

                                break;
                            default:
                                cout << "Invalid Choice!" << endl;

                            }
                        }
                    }

                } else {
                    cout << "Invalid Account" << endl;
                }
            }
            currentUser = "";
            currentRole = "";
            isCorrect = true;
        } else if (choice1 == 3) {
            cout << "Exiting, Thank you!";
            isTrue = false;
        }
        else {
            cout << "Invalid Choice!" << endl;
        }
    }
}
