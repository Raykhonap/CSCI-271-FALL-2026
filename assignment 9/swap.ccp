#include <iostream>        // allows input and output variables
using namespace std;       // lets us skip typing std::

void swapValues(int* a, int* b) { // function that swaps two values using pointers
    int temp = *a;         // saves first value in temp
    *a = *b;               // copies second value into first spot
    *b = temp;             // puts saved first value into second spot
}

int main() {               // execution starts here
    int arr[] = {85, 90, 78, 92, 88}; // creates an array of 5 numbers
    int size = 5;          // stores how many items are in the array

    swapValues(&arr[0], &arr[size - 1]); // swaps first and last numbers

    for (int i = 0; i < size; i++) { // loops through every item in the array
        cout << arr[i];    // prints the current number
        if (i < size - 1) { // checks if this is not the last number
            cout << " ";   // prints a space between numbers
        }
    }
    cout << endl;          // moves to a new line at the end
    return 0;              //  program finishes
}
