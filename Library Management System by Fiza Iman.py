class Book:
    def __init__(self, title, author, genre, language, year, status=False):
        self.title = title
        self.author = author
        self.genre = genre
        self.language = language
        self.year = year
        self.status = status  # check if the book is borrowed/issued or not


class User:
    def __init__(self, username, password):
        self.username = username
        self.password = password


max_books = 31  # total number of books in my library
max_users = 100  # total number of users who can create users in my library

books = [None] * max_books  # declaring a new variable with datatype "Book"
users = [None] * max_users  # declaring a new variable with datatype "User"
book_count = 0  # book counter initialized to 0
user_count = 0  # user counter initialized to 0
logged_in_user = None  # pointer to store the logged-in user


def library_books():
    global book_count
    # 21 English books
    books[0] = Book("The Fault in our Stars", "John Green", "YA", "English", "2012")
    books[1] = Book("Looking for Alaska", "John Green", "YA", "English", "2005")
    books[2] = Book("A Good Girl's Guide to Murder", "Holly Jackson", "Mystery/Crime", "English", "2019")
    books[3] = Book("Good Girl, Bad Blood", "Holly Jackson", "Mystery/Crime", "English", "2020")
    books[4] = Book("As Good As Dead", "Holly Jackson", "Mystery/Crime", "English", "2021")
    books[5] = Book("Kill Joy", "Holly Jackson", "Mystery/Crime", "English", "2021")
    books[6] = Book("Harry Potter and the Philosopher's Stone", "J. K. Rowling", "Fantasy", "English", "1997")
    books[7] = Book("Harry Potter and the Chamber of Secrets", "J. K. Rowling", "Fantasy", "English", "1999")
    books[8] = Book("Harry Potter and the Prisoner of Azkaban", "J. K. Rowling", "Fantasy", "English", "1999")
    books[9] = Book("Harry Potter and the Goblet of Fire", "J. K. Rowling", "Fantasy", "English", "2000")
    books[10] = Book("Harry Potter and the Order of the Phoenix", "J. K. Rowling", "Fantasy", "English", "2003")
    books[11] = Book("Harry Potter and the Half-Blood Prince", "J. K. Rowling", "Fantasy", "English", "2005")
    books[12] = Book("We Were Liars", "E. Lockhart", "Psychological Thriller", "English", "2014")
    books[13] = Book("Harry Potter and the Deathly Hallows", "J. K. Rowling", "Fantasy", "English", "2007")
    books[14] = Book("Harry Potter and the Cursed Child", "J. K. Rowling", "Fantasy", "English", "2016")
    books[15] = Book("Dracula", "Bram Stoker", "Horror", "English", "1897")
    books[16] = Book("The Ruins", "Scott Smith", "Horror", "English", "2006")
    books[17] = Book("Perdido Street Station", "China Mieville", "Science Fiction", "English", "2000")
    books[18] = Book("American Gods", "Neil Gaiman", "Science Fiction", "English", "2001")
    books[19] = Book("Pattern Recognition", "William Gibson", "Science Fiction", "English", "2002")
    books[20] = Book("The Three-Body Problem", "Cixin Liu", "Science Fiction", "English", "2006")
    books[21] = Book("Seveneves", "Neal Stephenson", "Science Fiction", "English", "2015")

    # 9 Urdu books
    books[22] = Book("Khaak Aur Khoon", "Naseem Hijazi", "Historical", "Urdu", "1950")
    books[23] = Book("Aag Ka Darya", "Qurratulain Hyder", "Historical", "Urdu", "1990")
    books[24] = Book("Dara Shikoh", "Qazi Abdus Sattar", "Historical", "Urdu", "1998")
    books[25] = Book("Namal", "Nimra Ahmed", "Mystery/Crime", "Urdu", "2014")
    books[26] = Book("Jannat kay Pattay", "Nimra Ahmed", "Religion", "Urdu", "2013")
    books[27] = Book("Amarbail", "Umera Ahmed", "Melodrama", "Urdu", "2003")
    books[28] = Book("Alif", "Umera Ahmed", "Religion", "Urdu", "2019")
    books[29] = Book("Ishqe Atish", "Sadia Rajpoot", "Melodrama", "Urdu", "2016")
    books[30] = Book("Peer-e-Kamil", "Umera Ahmed", "Religion", "Urdu", "2004")

    book_count = max_books  # set books count equal to max books


def available_books():
    print("========================================")
    print("Available Books in f1za1man's Library:")
    print("========================================\n")
    for i in range(book_count):
        if not books[i].status:
            print(f"Book Title:\t{books[i].title}")
            print(f"Author:\t{books[i].author}")
            print(f"Genre:\t{books[i].genre}")
            print(f"Language:\t{books[i].language}")
            print(f"Borrowed:\t{'Yes' if books[i].status else 'No'}\n")
    print("========================================")


def issue_book():
    global logged_in_user
    title = input("\n========================================\nBorrow a Book\n========================================\n\nTitle of the book you want to borrow: ")
    
    title = title.lower()
    print("\n========================================")
    for book in books:
        if book and book.title.lower() == title and not book.status:
            book.status = True
            print("\nThe following book has been issued successfully.\n")
            print(f"Book Title:\t{book.title}")
            print(f"Author:\t{book.author}")
            print(f"Genre:\t{book.genre}")
            print(f"Language:\t{book.language}")
            print(f"Borrowed:\t{'Yes' if book.status else 'No'}")
            return
    print("========================================")
    print("The book is not available at the moment.")


def return_book():
    title = input("========================================\nReturn a Book\n========================================\nEnter the title of the book you want to return: ")
    title = title.lower()
    
    book_found = False
    for book in books:
        if book and book.title.lower() == title:
            book_found = True
            if book.status:
                book.status = False
                print("You have successfully returned the book.")
                print(f"Book Title:\t{book.title}")
                print(f"Author:\t{book.author}")
                print(f"Genre:\t{book.genre}")
                print(f"Language:\t{book.language}")
                print(f"Borrowed:\t{'Yes' if book.status else 'No'}")
            else:
                print(f"The book '{book.title}' was not borrowed.")
            break

    if not book_found:
        print(f"No book with the title '{title}' was found in the library.")
    print("========================================")


def author():
    print("========================================")
    print("Search Books by Author's Name")
    print("========================================")
    print("AUTHORS:\n")
    authors = [
        "John Green", "J. K. Rowling", "Holly Jackson", "E. Lockhart",
        "Bram Stoker", "Scott Smith", "China Mieville", "Neil Gaiman",
        "William Gibson", "Cixin Liu", "Neal Stephenson", "Naseem Hijazi",
        "Qurratulain Hyder", "Qazi Abdus Sattar", "Nimra Ahmed", "Sadia Rajpoot", "Umera Ahmed"
    ]
    for author in authors:
        print(author)

    print("========================================")
    book_author = input("Choose one of the authors mentioned above: ").lower()
    print(f"\nBooks written by {book_author}: \n")
    found = False

    for book in books:
        if book and book.author.lower() == book_author:
            found = True
            print(f"Book Title:\t{book.title}")
            print(f"Author:\t{book.author}")
            print(f"Genre:\t{book.genre}")
            print(f"Language:\t{book.language}")
            print(f"Borrowed:\t{'Yes' if book.status else 'No'}\n")

    print("========================================")
    if not found:
        print(f"No books by {book_author} are available.")


def genre():
    print("========================================")
    print("Search Books by Genre")
    print("========================================")
    print("GENRES:\n")
    genres = [
        "YA", "Mystery/Crime", "Fantasy", "Psychological Thriller",
        "Melodrama", "Science Fiction", "Historical", "Horror"
    ]
    for genre in genres:
        print(genre)

    book_genre = input("Choose one of the genres mentioned above: ").lower()
    print(f"\nBooks in {book_genre}: \n")
    found = False

    for book in books:
        if book and book.genre.lower() == book_genre:
            found = True
            print(f"Book Title:\t{book.title}")
            print(f"Author:\t{book.author}")
            print(f"Genre:\t{book.genre}")
            print(f"Language:\t{book.language}")
            print(f"Borrowed:\t{'Yes' if book.status else 'No'}\n")

    print("========================================")
    if not found:
        print("No books found in this genre.")


def count():
    available = sum(1 for book in books if book and not book.status)
    borrowed = sum(1 for book in books if book and book.status)
    print("========================================")
    print("Number of Books in f1za1man's Library")
    print("========================================")
    print(f"Number of Available Books= {available}")
    print(f"Number of Borrowed Books= {borrowed}")
    print("========================================")


def sort_alphabetically():
    sorted_books = sorted(books[:book_count], key=lambda b: b.title if b else "")
    print("========================================")
    print("Books sorted alphabetically:")
    print("========================================")

    for book in sorted_books:
        if book:
            print(f"Title: {book.title}")
            print(f"Author: {book.author}")
            print(f"Genre: {book.genre}")
            print(f"Language: {book.language}")
            print(f"Borrowed: {'Yes' if book.status else 'No'}\n")
    print("========================================")


def login_user():
    global logged_in_user
    print("========================================")
    print("Login in f1za1man's Library!")
    print("========================================")
    username = input("Enter username: ")
    password = input("Enter password: ")
    print("========================================")

    for user in users:
        if user and user.username == username and user.password == password:
            logged_in_user = user  # Set the logged-in user
            return True
    return False


def register_user():
    global user_count
    if user_count >= max_users:
        print("User  limit reached. Cannot register more users.")
        return

    print("========================================")
    print("Create an account in f1za1man's Library!")
    print("========================================")
    username = input("Enter username: ")
    password = input("Enter password: ")
    print("========================================")
    
    users[user_count] = User(username, password)  # add new user
    user_count += 1  # increment user count
    print("User  registered successfully!")


def main():
    global book_count
    print("\nWELCOME TO f1za1man's LIBRARY MANAGEMENT SYSTEM!")
    print("Created by: Fiza Iman (241555)")

    library_books()
    choice = 0
    while choice != 10:
        print("\n========================================")
        print("LIBRARY MENU:")
        print("========================================")
        print("1. View Available Books")
        print("2. Register User")
        print("3. Login User")
        print("4. Borrow a Book (Must be logged in)")
        print("5. Return a Book (Must be logged in)")
        print("6. List Books Alphabetically")
        print("7. List Books by Genre")
        print("8. List Books by Author")
        print("9. Count Available Books")
        print("10. Exit")
        print("========================================")

        choice = int(input("Enter a choice (1-10): "))
        print()

        if choice == 1:
            available_books()
        elif choice == 2:
            register_user()
        elif choice == 3:
            if login_user():
                print("Login successful!")
            else:
                print("Invalid username or password.")
        elif choice == 4:
            if logged_in_user:
                issue_book()
            else:
                print("You must be logged in to borrow a book.")
        elif choice == 5:
            if logged_in_user:
                return_book()
            else:
                print("You must be logged in to return a book.")
        elif choice == 6:
            sort_alphabetically()
        elif choice == 7:
            genre()
        elif choice == 8:
            author()
        elif choice == 9:
            count()
        elif choice == 10:
            print("========================================")
            print("Exiting f1za1man's Library Management System\nGoodbye!")
            print("========================================")
        else:
            print("Invalid Input")


if __name__ == "__main__":
    main()