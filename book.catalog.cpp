//Book Catalog Group Project
//Team: 
//Date: December 2026

//Standard C++ libraries program needs 

#include <iostream> //for input and output
#include <string> //for string, getline, find, substr, stoi, to_string
#include <fstream> //for reading (loading) and writing (saving) the file
using namespace std; //lets us skip using std:: repeatedly

const int MAX = 30; //max amount of most books the catalog can hold
const string FILE_NAME = "books.txt"; //locked file name used by both load and save 

//Displays menu
void showMenu() { //prints the main menu, 7 options
   cout << endl << "==== Book Catalog ====" << endl; //prints a blank line, then the menu title 

   cout << "1. Add a book" << endl; //prints option 1
   cout << "2. Display all books" << endl; //print option 2
   cout << "3. Search by title" << endl; //print option 3
   cout << "4. Update or delete a book" << endl; //print option 4
   cout << "5. Sort by publication year" << endl; //print option 5
   cout << "6. Show statistics" << endl; //print option 6
   cout << "7. Save and exit" << endl; //print option 7
} //

int readNumber (string prompt, int low, int high) {  // helper function, which asks the user to make sure a valid whole number between low and high is entered.
int value; // declaring value that will be used to read users choice
do { // starts the loop, runs at least once
cout << prompt; //prints question that's passed to prompt later on
cin >> value; // reads users entered value
if (value < low || value > high) // condition that check if entered value is less than value low or greater than value high
cout << "Invalid input. Enter a number from " << low << " to " << high << ".\n"; // prints output to the screen to let user entered declared and initialized value low and high variables are holding 
}
while (value < low || value > high); // keeps on looping when entered value is less than value “low” or greater value “high’

    cin.ignore(); // clears the enter key before any getline
    return value; // hands back the valid number and plugs into “choice”
}


// Function declaration (protype), it stores 3 arrays for titles,copies and years.
void addBook(string titles[], int copies[], int years[], int* count); //adds a book

void displayBooks(const string titles[], const int copies[], const int years[], int count); //prints all books

int searchByTitle(const string titles[], int count, string target); //returns the position or -1

void showBook(const string titles[], const int copies[], const int years[], int count); //asks for a title and prints that book
void editBook(string titles[], int copies[], int years[], int* count); //updates the copies or deletes a book
void sortByYear(string titles[], int copies[], int years[], int count, int order); //bubble sort by year
void showStats(const string titles[], const int copies[], int count); //prints the statistics
void swapInts(int* a, int* b); //swaps two ints using pointers
bool saveToFile(const string titles[], const int copies[], const int years[], int count); //writes the books to the file
void loadFromFile(string titles[], int copies[], int years[], int* count); //reads the books from the file


int main() { //program starts here
   string titles[MAX]; //the book titles, MAX is the array size (30)
   int copies[MAX]; //the copies of each book
   int years[MAX]; //the year of each book
   int count = 0; //how many books are stored
   int choice = 0; //the menu choice
 



   loadFromFile(titles, copies, years, &count); //loads the saved books, count changes through the pointer
 
   do { //repeats until the user exits
       showMenu(); //prints the menu
       choice = readNumber("Enter your choice (1-7): ", 1, 7); //reads a valid choice
 




//Part 1: Add a book, (in main)

       if (choice == 1) { //the user picked option 1, add a book
           addBook(titles, copies, years, &count); //sends the arrays

       } 
//option 1 calls addBooks, which asks for the title, copies, and year, stores the book, and adds one to count

//Part 2: Displays all books (in main)

else if (choice == 2) { //the user picked option 2,display all books
           displayBooks(titles, copies, years, count); //displayBooks prints every book in a table 
       } 
//option 2 calls displayBooks, which loops through the books and prints one row for each, count tells it how many books there are 


//Part 3: Search by title (in main) 

else if (choice == 3) { //check if user typed 3
showBook(titles, copies, years, count); //Runs the “showbook” function which asks for book title, searches saved books for it and prints that books details    
    } 


//Part 4: Update or delete (in main)

else if (choice == 4) { //the user picked option 4, update or delete
           editBook(titles, copies, years, &count); //changes the catalog
//&count sends the address of count, because delete lowers the real count
       } 

//Part 5: Sort by publication year (in main)

else if (choice == 5) { // condition if users choice is 5

int order = readNumber("1 = oldest first, 2 = newest first: ", 1, 2); 
//temporarily jumps up to the readNumber function at the top,runs the cout to print that prompt, waits for the user to type 1 for oldest first or 2 for newest first, and then brings that number back down to store it in order.

sortByYear (titles, copies, years, count, order); //passes titles, copies, years, count, and order into sortByYear to sort the books 
cout << "Books sorted by year." << endl; //prints out to the screen and confirms
 }

//Part 6: Shows statistics 

 else if (choice == 6) { //statistics
           showStats(titles, copies, count); //prints the statistics
       } 


//Part 7: Save and exit 
else { //choice 7, save and exit
           if (saveToFile(titles, copies, years, count)) { //tries to save
               cout << "Saved " << count << " books. Goodbye!" << endl; //confirms
           } else { //could not open the file
               cerr << "Error: could not save to " << FILE_NAME << endl; //error message
           }
       }


   } while (choice != 7); //stops at 7
 
   return 0; //ends the program
}
 

 
//Part 1: Add a book, the function (cont.): 

void addBook(string titles[], int copies[], int years[], int* count) { //adds one book 
// [] is blank because main already created the arrays and the function receive them, so changes inside the function(here) change the real arrays
// int* count receives the address of count from main (sent with &count), so the function can change the real count

   if (*count >= MAX) { //the * reads the real count from main, and checks if it is 30 (MAX) or more. If the condition is true, the catalog is full 
       cout << "The catalog is full." << endl; //tells the user
       return; //it leaves the function and nothing is added
   } 
//an if checks the condition once, if it was false, the program skips the block above and continues with the next line , which asks for the title. 

   string title; //creates an empty variable named title that holds the text. The typed title waits here until it’s checked
   cout << "Enter book title: "; //prints the question asking for the title on the same line because there's no endl 
   getline(cin, title); //reads the whole line, spaces included and stores it in title

   while (title.empty() || title.find(',') != string::npos) { //the while loop repeats and asks again while the title is empty OR has a comma
       cout << "Title cannot be empty or contain a comma. Enter book title: "; //error message, it tells the user what’s wrong and asks again
       getline(cin, title); //reads again a new title into the same title variable, replacing the bad one
   } //ends the loop body, the program goes back up and checks the new title, and exits when the title is valid then the program continues to the next line


   titles[*count] = title; //stores the title in the next open spot
   copies[*count] = readNumber("Enter number of copies (0-1000): ", 0, 1000); //stores the copies
   years[*count] = readNumber("Enter publication year (1900-2100): ", 1900, 2100); //stores the year
*count = *count + 1; //one more book, changes count in main
      cout << "Added \"" << title << "\"." << endl; //confirms
}

//Part 2: Display all books
//It has 1 function: displayBooks, called from the main when the user picks option 2

void displayBooks (const string titles[], const int copies[], const int years[], int count) { //prints a table
//const means the function can only read the arrays, it can’t change them
//[] is blank because main already created the arrays and the function receives them 
//count is plain (no *) because display only reads it 

   if (count == 0) { //empty catalog
//count is the number of books. == asks is it equal to?, and 0 means no books
       cout << "No books in the catalog yet." << endl; //if true, it prints a message telling the user the catalog is empty
       return; //it leaves the function, nothing to print
   } // if false and the catalog has books, meaning count is not 0, the program skips this and continues to print the table 


   cout << "#   Title                         Copies  Year" << endl; //prints the column headings once above the rows
cout << "------------------------------------------------" << endl; //prints a divider line under the headings
   for (int i = 0; i < count; i++) { //the loop runs once for each book
// i = 0 starts at the first index (book)
// after each pass i++ adds 1 to i so the loop moves to the next book: 0, then 1, then 2
// the loop keeps going while i is less than count, when i equals count the condition is false and the loop stops 
//with 21 books , i goes 0, 1, 2..20 and prints 21 rows

       string number = to_string(i + 1); //to_string turns the book number into text so we can measure its length, i + 1 because the first book is in slot 0 but we want the list to start at 1  
       cout << number; //prints the number
       for (int space = number.length(); space < 4; space++) { //pads the number to 4 spaces 
//number.length() is how many characters the number has, so the loop adds 1 space at a time until the number takes 4 characters, so the titles line up
           cout << " "; //prints one space, the loop repeats itself until the padding is done
       } //ends the padding loop, the number is now padded to 4 characters

       cout << titles[i]; //prints the title
       for (int space = titles[i].length(); space < 30; space++) { //adds spaces after the title until it takes 30 characters in total
//titles[i].length() is how many characters the title has, the loop adds 1 space at a time until it takes 30
//both short and long titles fill 30 characters, so the copies and year column start in the same place
           cout << " "; //prints one space, the loop repeats this until the padding is done
       } //ends the padding loop, the title is now padded to 30 characters 
       cout << copies[i] << "       " << years[i] << endl; //prints the copies and year, then a new row
   } //goes back up to the next book
}//done every book was printed 
 

//Part 3:SEARCHES BY TITLE
//It has 2 functions, searchByTitle and showBook, plus the call in main

int searchByTitle(const string titles[], int count, string target) { //linear  search that takes list of titles, amount of books stored and title that's targeted.
   for (int i = 0; i < count; i++) { //checks saved books one by one in order from first to last

       if (titles[i] == target) { //checks if the title matches the target
           return i; //gives back the targets index title is stored   
       }
   }
return -1; // if a book at index “i” is not the target it skips return “i” and keeps looping and if none matches the target it returns -1 instead not found.
}

void showBook(const string titles[], const int copies[], const int years[], int count) { // function won't send any value back when it finishes, const locks three lists so it can only read them.   
   string target; //declares target as a string
   cout << "Enter the title to search for: "; //asks for the title
   getline(cin, target); //takes users input and it reads the whole line including spaces 

   int index = searchByTitle(titles, count, target); // searches titles for target, saves its index. Function showBook hands count to function searchByTitle so it only checks the books that's entered before the empty slot

   if (index == -1) { // checks if target not found
   cout << "Not found." << endl; //prints and tells the user 
   } else { //skips to else loop if book is found
 cout << "Found at position " << index + 1 << ": " << titles[index] << ", " << copies[index] << " copies, published " << years[index] << endl; 
// prints the book's position (adds 1 since arrays start at 0), title, copies, and year  
   }
}


//Part 4: Update or delete (the function) 
//It has 1 function: editBook, called from the main where the user picks option 4

void editBook(string titles[], int copies[], int years[], int* count) { //update or delete
//no const because this function changes the array, *int count receives the address of count from the main

   string target; //declares a variable title the user wants to find
   cout << "Enter the title of the book: "; //asks for the title
   getline(cin, target); //reads the whole line spaces included

   int index = searchByTitle(titles, *count, target); //finds the book, index is the books slot number, or -1 if it isn't there. 
   if (index == -1) { //not found
       cout << "Not found." << endl; //if there's no match it tells the user and stops 
       return; //leaves the function right away, nothing to change so nothing gets updated or deleted
   }//if the book was found , the program skips this and continues

   int action = readNumber("1 = update copies, 2 = delete the book: ", 1, 2); //asks what to do, the user types 1 or 2 and action stores it 
   if (action == 1) { //if 1 it updates
       copies[index] = readNumber("Enter the new number of copies (0-1000): ", 0, 1000); //it asks for the new # and stores the new copies
//30 is how many books we can store and 1000 is the most copies we allow for 1 book
       cout << "Copies updated." << endl; //confirms
   } else { //delete
       for (int i = index; i < *count - 1; i++) { //moves later books up one spot
//step 1: int i = index, starts at the slot of the book being deleted 
//step 2: i < *count -1, *count is the real number of books, minus 1 so the loop doesn't go past the last book
           titles[i] = titles[i + 1]; //moves the title
           copies[i] = copies[i + 1]; //moves the copies
           years[i] = years[i + 1]; //moves the year
//each book steps up one spot and takes the place of the one before it
       }// ends the loop, every later book has moved up
       *count = *count - 1; //one less book, changes count in main
       cout << "Book deleted." << endl; //confirms and tells the user the delete worked
   }//ends of the else, delete is finished
}//ends the function, the book was updated or deleted 
 
//Part 5: SORT BY PUBLICATION YEAR
//It has 2 functions: sortByYear (bubble sort) and swapInts (swaps two numbers using pointers) 

void swapInts(int* a, int* b) { //swapInts is declared as void because its job is to swap the two values directly in memory, a and b is the addresses, so the real values get swapped
   int temp = *a; //saves “a”s number in temp
   *a = *b; // copies “b”s value in “a”
   *b = temp; // puts the saved number from temp into “b”
}
 
void sortByYear(string titles[], int copies[], int years[], int count, int order) { // creates the sortByYear function and lists the 5 inputs it needs such as titles, copies, years, count and order that must be handed to it whenever you run it later.

   for (int pass = 0; pass < count - 1; pass++) { //outer loop: each pass puts one book into its final spot
       for (int i = 0; i < count - 1 - pass; i++) { // inner loop, compares neighboring books and skips already sorted ones at the end

 bool swapNeeded = (order == 1 && years[i] > years[i + 1]) || (order == 2 && years[i] < years[i + 1]); 
// Checks if two neighboring books are in the wrong order. For order 1 (oldest first), it checks if the left year is greater than the right year. Separated by the logical OR operator (||), if either condition is true—including order 2 (newest first), where the left year is less than the right year the books swap.


 if (swapNeeded) { // swaps the whole book when condition swapNeeded is true. 
string temp = titles[i]; //saves the current title in a temp variable so it isn't lost
titles[i] = titles[i + 1]; // moves the next title into the current spot
titles[i + 1] = temp; //moves the current saved title into the next spot 
swapInts(&copies[i], &copies[i + 1]); // swaps the copies in memory so they stay with their title
swapInts(&years[i], &years[i + 1]); // swaps the years in memory so they stay with their title
           }
       }
   }
}







 // Part 6: Show statistics
 // This function displays the total, average, most, and fewest copies of books.

void showStats(const string titles[], const int copies[], int count) {
    // Creates a function called showStats that uses the book titles, copies, and number of books.
    if (count == 0) {
        // Checks if there are no books in the catalog.
        cout << "No books in the catalog yet." << endl;
        // Displays a message if the catalog is empty.
        return;
        // Stops the function because there are no books to calculate.
    }
    // Closes the if statement.

    int total = 0;
    // Creates a variable to add up all the book copies.
    int highest = 0;
    // Remembers the position of the book with the most copies.
    int lowest = 0;
    // Remembers the position of the book with the fewest copies.
    for (int i = 0; i < count; i++) {
        // Goes through every book in the catalog, starting at position 0.
        total += copies[i];
        // Adds the copies of the current book to the total.
        if (copies[i] > copies[highest]) {
            // Checks if the current book has more copies than the highest book.
            highest = i;
            // Updates the position if a book has more copies.
        }
        // Closes the if statement.
        if (copies[i] < copies[lowest]) {
            // Checks if the current book has fewer copies than the lowest book.
            lowest = i;
            // Updates the position if a book has fewer copies.
        }
        // Closes the if statement.
    }
    // Closes the for loop after checking every book.
    cout << "Books: " << count << endl;
    // Displays how many books are in the catalog.
    cout << "Total copies: " << total << endl;
    // Displays the total number of copies from all books.
    cout << "Average copies: " << static_cast<double>(total) / count << endl;
    // Divides the total copies by the number of books to calculate the average. static_cast<double> allows decimals.
    cout << "Most copies: " << titles[highest] << " (" << copies[highest] << ")" << endl;
    // Displays the title and number of copies of the book with the most copies.
    cout << "Fewest copies: " << titles[lowest] << " (" << copies[lowest] << ")" << endl;
    // Displays the title and number of copies of the book with the fewest copies.
    int limit = readNumber("Count books with more copies than: ", 0, 1000);
    // Asks the user to enter a number between 0 and 1000.
    int above = 0;
    // Creates a variable that starts at zero to count books above the limit.
    for (int i = 0; i < count; i++) {
        // Goes through every book again to check the number of copies.
        if (copies[i] > limit) {
            // Checks if the current book has more copies than the user's limit.
            above++;
            // Adds 1 to the counter if the book is above the limit.
        }
        // Closes the if statement.
    }
    // Closes the for loop.
    cout << above << " book(s) have more than " << limit << " copies." << endl;
    // Displays how many books have more copies than the number entered by the user.
}
// Closes the showStats function.


//Part 7: Save and exit

bool saveToFile(const string titles[], const int copies[], const int years[], int count) { //writes title,copies,year lines
   // Creates a function that saves the book information into a file.

   ofstream outFile(FILE_NAME); //opens the file for writing
   // Opens the file so the program can write information into it.

   if (!outFile.is_open()) { //could not open
       // Checks if the file did not open successfully.

       return false; //tells main it failed
       // Stops the function and tells the program that saving failed.
   }

   for (int i = 0; i < count; i++) { //every book
       // Goes through every book in the catalog.

       outFile << titles[i] << "," << copies[i] << "," << years[i] << endl; //writes one line
       // Saves each book's title, number of copies, and year into the file.
   }

   outFile.close(); //closes the file
   // Closes the file after saving all the information.

   return true; //the save worked
   // Tells the program that saving was successful.
}


// Loads the saved book information back into the arrays.

void loadFromFile(string titles[], int copies[], int years[], int* count) { //reads the file into the arrays
   // Creates a function that reads the saved information from the file.

   ifstream inFile(FILE_NAME); //opens the file for reading
   // Opens the file so the program can read the saved information.

   if (!inFile.is_open()) { //could not open
       // Checks if the file did not open successfully.

       cout << FILE_NAME << " not found. Starting with an empty catalog." << endl; //no crash
       // Tells the user that the file could not be found.

       return; //nothing to load
       // Stops the function because there is nothing to read.
   }

   string line; //one line of the file
   // Creates a string to hold one line of information from the file.

   while (*count < MAX && getline(inFile, line)) { //reads lines until the end of the file or the arrays are full
       // Keeps reading lines while there is room for more books and the file has another line.

       size_t first = line.find(','); //position of the first comma
       // Finds the position of the first comma in the line.

       size_t second = line.find(',', first + 1); //position of the second comma
       // Finds the position of the second comma after the first one.

       if (first != string::npos && second != string::npos) { //the line has two commas
           // Checks that the line contains both commas.

           titles[*count] = line.substr(0, first); //text before the first comma
           // Gets the book title, which is the text before the first comma.

           copies[*count] = stoi(line.substr(first + 1, second - first - 1)); //text between the commas
           // Gets the number of copies between the two commas and changes it into an integer.

           years[*count] = stoi(line.substr(second + 1)); //text after the second comma
           // Gets the year after the second comma and changes it into an integer.

           *count = *count + 1; //one more book
           // Adds one to the book count because another book was loaded.
       }
   }

   inFile.close(); //closes the file
   // Closes the file after reading the information.

   cout << "Loaded " << *count << " books." << endl; //tells the user
   // Prints how many books were loaded into the catalog.
}

 


 
