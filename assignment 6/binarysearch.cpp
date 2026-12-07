#include <iostream>                  // Allows to use input and output
using namespace std;                 // Allows us to use input and output without typing std:: repeatedly

int binarySearch(const int arr[], int size, int target) { // Searches sorted arr for target
    int low = 0, high = size - 1;    // Sets search boundaries to start (0) and end (size - 1)
    while (low <= high) {            // checks the final element when low == high
        int mid = (low + high) / 2;  // Finds the middle index of the current range
        if (arr[mid] == target) return mid;           // Target found; returns its index
        else if (arr[mid] < target) low = mid + 1;    // narrows search to right half
        else high = mid - 1;         // narrows search to left half
    }                                // Ends loop when search box is empty
    return -1;                       // Returns -1 if target is not in the array
}                                    // Ends binarySearch function

int main() {                         // Program execution starts here
    int arr[] = {10, 20, 30, 40, 50}; // Initializes the sorted test array
    int size = 5;                    // Stores the number of elements in arr
    int target = 50;                 // Sets the value we want to find

    cout << binarySearch(arr, size, target) << endl; // Calls function and prints result 
    return 0;                        // Ends the program 
}                                   
