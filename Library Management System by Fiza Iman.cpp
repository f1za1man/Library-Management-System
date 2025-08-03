#include<iostream>
#include<string>
#include<algorithm> //for tranform func
using namespace std;

const int max_books = 31; //total number of books in my library
const int max_users = 100; // total number of users who can create users in my library

struct book
{
    string title;
    string author;
    string genre;
    string language;
    string year;
    bool status; //check if the book is borrowed/issued or not
};

struct user
{
    string username;
    string password;
};

book books[max_books]; //declaring a new variable with datatype "book" (struct book mentioned above)
user users[max_users]; //declaring a new variable with datatype "user" (struct user mentioned above)
int book_count = 0; //book counter initialized to 0
int user_count = 0; // user counter initialized to 0
user* logged_in_user = nullptr; // pointer to store the logged-in user

void library_books();
void available_books();
bool login_user();
void register_user();
void issue_book();
void return_book();
void genre();
void author();
void count();
void sort_alphabetically();

int main()
{
    cout << endl << "WELCOME TO f1za1man's LIBRARY MANAGEMENT SYSTEM!" << endl
        << "Created by: Fiza Iman" << endl;

    library_books();
    int choice;
    do
    {
        cout << endl << endl << "========================================" << endl;
        cout << "LIBRARY MENU: " << endl
            << "========================================" << endl
            << "1. View Available Books" << endl
            << "2. Register User" << endl
            << "3. Login User" << endl
            << "4. Borrow a Book (Must be logged in)" << endl
            << "5. Return a Book (Must be logged in)" << endl
            << "6. List Books Alphabetically" << endl
            << "7. List Books by Genre" << endl
            << "8. List Books by Author" << endl
            << "9. Count Available Books" << endl
            << "10. Exit" << endl;
        cout << "========================================" << endl << endl;

        cout << "Enter a choice (1-10): ";
        cin >> choice;
        cin.ignore();
        cout << endl;

        switch (choice)
        {
        case 1:
            available_books();
            break;
        case 2:
            register_user();
            break;
        case 3:
            if (login_user())
            {
                cout << "Login successful!" << endl;
            }
            else
            {
                cout << "Invalid username or password." << endl;
            }
            break;
        case 4:
            if (logged_in_user)
            {
                issue_book();
            }
            else
            {
                cout << "You must be logged in to borrow a book." << endl;
            }
            break;
        case 5:
            if (logged_in_user)
            {
                return_book();
            }
            else
            {
                cout << "You must be logged in to return a book." << endl;
            }
            break;
        case 6:
            sort_alphabetically();
            break;
        case 7:
            genre();
            break;
        case 8:
            author();
            break;
        case 9:
            count();
            break;
        case 10:
            cout << "========================================" << endl << endl;
            cout << "Exiting f1za1man's Library Management System\nGoodbye!" << endl << endl;
            cout << "========================================" << endl << endl;
            break;
        default:
            cout << "Invalid Input" << endl;
            break;
        }
    } while (choice != 10);

    return 0;

}

void library_books() //this fuction will directly add books in the code
{
    //21 english books
    books[0] = { "The Fault in our Stars","John Green","YA","English","2012",false };
    books[1] = { "Looking for Alaska","John Green","YA","English","2005",false };
    books[2] = { "A Good Girl's Guide to Murder","Holly Jackson","Mystery/Crime","English","2019",false };
    books[3] = { "Good Girl, Bad Blood","Holly Jackson","Mystery/Crime","English","2020",false };
    books[4] = { "As Good As Dead","Holly Jackson","Mystery/Crime","English","2021",false };
    books[5] = { "Kill Joy","Holly Jackson","Mystery/Crime","English","2021",false };
    books[6] = { "Harry Potter and the Philosopher's Stone","J. K. Rowling","Fantasy","English","1997",false };
    books[7] = { "Harry Potter and the Chamber of Secrets","J. K. Rowling","Fantasy","English","1999",false };
    books[8] = { "Harry Potter and the Prisoner of Azkaban","J. K. Rowling","Fantasy","English","1999",false };
    books[9] = { "Harry Potter and the Goblet of Fire","J. K. Rowling","Fantasy","English","2000",false };
    books[10] = { "Harry Potter and the Order of the Phoenix","J. K. Rowling","Fantasy","English","2003",false };
    books[11] = { "Harry Potter and the Half-Blood Prince","J. K. Rowling","Fantasy","English","2005",false };
    books[12] = { "We Were Liars","E. Lockhart","Psychological Thriller","English","2014",false };
    books[13] = { "Harry Potter and the Deathly Hallows","J. K. Rowling","Fantasy","English","2007",false };
    books[14] = { "Harry Potter and the Cursed Child","J. K. Rowling","Fantasy","English","2016",false };
    books[15] = { "Dracula","Bram Stoker","Horror","English","1897",false };
    books[16] = { "The Ruins","Scott Smith","Horror","English","2006",false };
    books[17] = { "Perdido Street Station","China Mieville","Science Fiction","English","2000",false };
    books[18] = { "American Gods","Neil Gaiman","Science Fiction","English","2001",false };
    books[19] = { "Pattern Recognition","William Gibson","Science Fiction","English","2002",false };
    books[20] = { "The Three-Body Problem","Cixin Liu","Science Fiction","English","2006",false };
    books[21] = { "Seveneves","Neal Stephenson","Science Fiction","English","2015",false };

    //9 urdu books
    books[22] = { "Khaak Aur Khoon","Naseem Hijazi","Historical","Urdu","1950",false };
    books[23] = { "Aag Ka Darya","Qurratulain Hyder","Historical","Urdu","1990",false };
    books[24] = { "Dara Shikoh","Qazi Abdus Sattar","Historical","Urdu","1998",false };
    books[25] = { "Namal","Nimra Ahmed","Mystery/Crime","Urdu","2014",false };
    books[26] = { "Jannat kay Pattay","Nimra Ahmed","Religion","Urdu","2013",false };
    books[27] = { "Amarbail","Umera Ahmed","Melodrama","Urdu","2003",false };
    books[28] = { "Alif","Umera Ahmed","Religion","Urdu","2019",false };
    books[29] = { "Ishqe Atish","Sadia Rajpoot","Melodrama","Urdu","2016",false };
    books[30] = { "Peer-e-Kamil","Umera Ahmed","Religion","Urdu","2004",false };

    book_count = max_books; //set books count equal to max books
}

void available_books() //Display the list of all books available in the library i.e. books that arent issued
{
    cout << "========================================" << endl;
    cout << "Available Books in f1za1man's Library:";
    cout << endl << "========================================" << endl << endl;
    for (int i = 0; i < book_count; i++)
        if (!(books[i].status))
        {
            cout << "Book Title:\t" << books[i].title << endl
                << "Author:\t" << books[i].author << endl
                << "Genre:\t" << books[i].genre << endl
                << "Language:\t" << books[i].language << endl
                << "Borrowed:\t" << (books[i].status ? "Yes" : "No") << endl << endl;
        }
    cout << "========================================" << endl;
}

//book borrowing function
void issue_book()
{
    string title;
    cout << endl << "========================================" << endl;
    cout << "Borrow a Book";
    cout << endl << "========================================" << endl << endl;
    cout << "Title of the book you want to borrow: ";
    getline(cin, title); // gets input from the user

    // Convert user input to lowercase
    transform(title.begin(), title.end(), title.begin(), [](unsigned char c) {
        return tolower(c);
        });
    cout << endl << "========================================" << endl;
    for (int i = 0; i < book_count; i++)
    {
        // Convert book title to lowercase for comparison
        string title_lower = books[i].title;
        transform(title_lower.begin(), title_lower.end(), title_lower.begin(), [](unsigned char c)
            {
                return tolower(c);
            });

        if (title_lower == title && !(books[i].status)) {
            books[i].status = true;
            cout << "\nThe following book has been issued successfully.\n\n";
            cout << "Book Title:\t" << books[i].title << endl
                << "Author:\t" << books[i].author << endl
                << "Genre:\t" << books[i].genre << endl
                << "Language:\t" << books[i].language << endl
                << "Borrowed:\t" << (books[i].status ? "Yes" : "No") << endl;
            return;
        }
    }
    cout << "========================================" << endl;
    cout << "The book is not available at the moment." << endl;
}

void return_book()
{
    string title;
    cout << "========================================" << endl;
    cout << "Return a Book" << endl;
    cout << "========================================" << endl;
    cout << "Enter the title of the book you want to return: ";
    getline(cin, title);

    // Convert user input to lowercase for case-insensitive comparison
    transform(title.begin(), title.end(), title.begin(), [](unsigned char c) {
        return tolower(c);
        });

    bool book_found = false;

    for (int i = 0; i < book_count; i++)
    {
        // Convert book title to lowercase for comparison
        string book_title_lower = books[i].title;
        transform(book_title_lower.begin(), book_title_lower.end(), book_title_lower.begin(), [](unsigned char c) {
            return tolower(c);
            });

        if (book_title_lower == title)
        {
            book_found = true;
            if (books[i].status) // Check if the book is currently borrowed
            {
                books[i].status = false; // Mark the book as returned
                cout << "You have successfully returned the book." << endl;
                cout << "Book Title:\t" << books[i].title << endl
                    << "Author:\t" << books[i].author << endl
                    << "Genre:\t" << books[i].genre << endl
                    << "Language:\t" << books[i].language << endl
                    << "Borrowed:\t" << (books[i].status ? "Yes" : "No") << endl;
            }
            else
            {
                cout << "The book '" << books[i].title << "' was not borrowed." << endl;
            }
            break;
        }
    }

    if (!book_found)
    {
        cout << "No book with the title '" << title << "' was found in the library." << endl;
    }
    cout << "========================================" << endl;
}


// Lists books by author's name
void author()
{
    string book_author;
    cout << "========================================" << endl;
    cout << "Search Books by Author's Name" << endl
        << "========================================" << endl
        << "AUTHORS:" << endl << endl
        << "John Green" << endl
        << "J. K. Rowling" << endl
        << "Holly Jackson" << endl
        << "E. Lockhart" << endl
        << "Bram Stoker" << endl
        << "Scott Smith" << endl
        << "China Mieville" << endl
        << "Neil Gaiman" << endl
        << "William Gibson" << endl
        << "Cixin Liu" << endl
        << "Neal Stephenson" << endl
        << "Naseem Hijazi" << endl
        << "Qurratulain Hyder" << endl
        << "Qazi Abdus Sattar" << endl
        << "Nimra Ahmed" << endl
        << "Sadia Rajpoot" << endl
        << "Umera Ahmed" << endl;

    cout << "========================================" << endl;
    cout << "Choose one of the authors mentioned above: ";
    getline(cin, book_author);

    // Convert user input to lowercase
    transform(book_author.begin(), book_author.end(), book_author.begin(), ::tolower);

    cout << endl << "Books written by " << book_author << ": " << endl << endl;
    bool found = false; // Check if there are books by this author

    for (int i = 0; i < book_count; i++)
    {
        // Convert book author name to lowercase for comparison
        string author_lower = books[i].author;
        transform(author_lower.begin(), author_lower.end(), author_lower.begin(), ::tolower);

        if (author_lower == book_author)
        {
            found = true;
            cout << "Book Title:\t" << books[i].title << endl
                << "Author:\t" << books[i].author << endl
                << "Genre:\t" << books[i].genre << endl
                << "Language:\t" << books[i].language << endl
                << "Borrowed:\t" << (books[i].status ? "Yes" : "No") << endl << endl;
        }
    }

    cout << "========================================" << endl;
    if (!found)
    {
        cout << "No books by " << book_author << " are available." << endl;
    }
}

//listing books by genres
void genre()
{
    string book_genre;
    cout << "========================================" << endl;
    cout << "Search Books by Genre" << endl
        << "========================================" << endl
        << "GENRES:" << endl << endl
        << "YA" << endl
        << "Mystery/Crime" << endl
        << "Fantasy" << endl
        << "Psychological Thriller" << endl
        << "Melodrama" << endl
        << "Science Fiction" << endl
        << "Historical" << endl
        << "Horror" << endl << endl
        << "Choose one of the genres mentioned above: ";
    getline(cin, book_genre);

    // Convert user input to lowercase
    transform(book_genre.begin(), book_genre.end(), book_genre.begin(), [](unsigned char c) {
        return tolower(c);
        });

    cout << endl << "Books in " << book_genre << ": " << endl;
    bool found = false; // Check if there are books in this genre

    for (int i = 0; i < book_count; i++)
    {
        // Convert book genre to lowercase for comparison
        string genre_lower = books[i].genre;
        transform(genre_lower.begin(), genre_lower.end(), genre_lower.begin(), [](unsigned char c)
            {
                return tolower(c);
            });

        if (genre_lower == book_genre)
        {
            found = true;
            cout << "Book Title:\t" << books[i].title << endl
                << "Author:\t" << books[i].author << endl
                << "Genre:\t" << books[i].genre << endl
                << "Language:\t" << books[i].language << endl
                << "Borrowed: " << (books[i].status ? "Yes" : "No") << endl << endl;
        }
    }
    cout << "========================================" << endl;
    if (!found)
        cout << "No books found in this genre." << endl;
}

void count()
{
    int available = 0, borrowed = 0;
    for (int i = 0; i < book_count; i++)
    {
        if (books[i].status)
            borrowed++;
        else
            available++;
    }
    cout << "========================================" << endl;
    cout << " Number of Books in f1za1man's Library" << endl;
    cout << "========================================" << endl << endl;
    cout << "Number of Available Books= " << available << endl << "Number of Borrowed Books= " << borrowed << endl;
    cout << endl << "========================================" << endl << endl;
}

void sort_alphabetically()
{
    // Implementing bubble sort for alphabetical sorting
    for (int i = 0; i < book_count - 1; i++)
    {
        for (int j = 0; j < book_count - i - 1; j++)
        {
            if (books[j].title > books[j + 1].title)
            {
                // Swap books[j] and books[j + 1]
                book temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }

    cout << "========================================" << endl;
    cout << "Books sorted alphabetically:\n";
    cout << "========================================" << endl << endl;

    for (int i = 0; i < book_count; i++)
    {
        cout << "Title: " << books[i].title << endl
            << "Author: " << books[i].author << endl
            << "Genre: " << books[i].genre << endl
            << "Language: " << books[i].language << endl
            << "Borrowed: " << (books[i].status ? "Yes" : "No") << endl << endl;
    }
    cout << "========================================" << endl;
}

bool login_user()
{
    string username, password;
    cout << "========================================" << endl;
    cout << "Login in f1za1man's Library!" << endl;
    cout << "========================================" << endl;
    cout << endl << "Enter username: ";
    getline(cin, username);
    cout << "Enter password: ";
    getline(cin, password);
    cout << endl << "========================================" << endl;

    for (int i = 0; i < user_count; i++)
    {
        if (users[i].username == username && users[i].password == password)
        {
            logged_in_user = &users[i]; // Set the logged-in user
            return true;
        }
    }
    return false;
}

void register_user()
{
    if (user_count >= max_users)
    {
        cout << "User limit reached. Cannot register more users." << endl;
        return;
    }
    user new_user;
    cout << endl << "========================================" << endl;
    cout << "Create an account in f1za1man's Library!" << endl;
    cout << "========================================" << endl << endl;
    cout << "Enter username: ";
    getline(cin, new_user.username);
    cout << "Enter password: ";
    getline(cin, new_user.password);
    cout << endl << "========================================" << endl;
    users[user_count++] = new_user; // add new user and increment user count
    cout << "User registered successfully!" << endl;
}