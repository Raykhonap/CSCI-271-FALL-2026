#include <iostream>                  // Allows to use input and output
using namespace std;                 // Avoids writing std:: repeatedly

int linearSearch(const int arr[], int size, int target) { // Searches arr of length size for target
    for (int i = 0; i < size; i++) {  // Loops through every index from 0 to size - 1
        if (arr[i] == target) {       // Checks if current element matches target
            return i;                 // Returns the matching index immediately
        }                             // Fix: Removed the 'else { return -1; }' that exited too early
    }                                 // Ends loop after checking all elements
    return -1;                        // Returns -1 only if target was never found
}                                     // Ends linearSearch function

int main() {                         // Program execution starts from here
    int arr[] = {5, 8, 3, 9};        // Initializes the array
    int size = 4;                    // Stores the number of elements in arr
    int target = 3;                  // Sets the value we want to target to find

    cout << linearSearch(arr, size, target) << endl; // Calls function and prints result (2)
    return 0;                        // Ends the program 
}                                   
