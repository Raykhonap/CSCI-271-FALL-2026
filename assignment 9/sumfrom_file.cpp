#include <iostream>        // allows reading or printing to screen
#include <fstream>         // allows writing or reading files
using namespace std;       // lets us skip typing std::

int main() {               // execution starts here
    ifstream inFile("numbers.txt");  // opens file numbers.txt
    if (!inFile.is_open()) {         // checks if file failed to open
        cout << "Error: could not open file numbers.txt" << endl; // prints error
        return 1;                    // stops program early
    }

    int num = 0;           // holds one number at a time
    int sum = 0;           // holds the total sum

    while (inFile >> num) { // reads each number until file ends
        sum += num;        // adds number to total
    }

    inFile.close();        // closes the file
    cout << "Sum: " << sum << endl; // prints the final sum
    return 0;              // program ends
}
