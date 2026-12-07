#include <iostream> // allows to use input and output
using namespace std; // lets us use cin and cout without retpying std every time
int main () {       // main funcution 
const int SIZE = 5;  // sets array to 5 doesnt let it overflow 
int arr [SIZE] = {11,12,22,25,64};  //  makes row of 5 boxes with those numbers inside
for (int pass = 0; pass < SIZE - 1; pass++) { // repeats checking proccess again and again until data is sorted
for (int i = 0; i < SIZE - 1 - pass; i++) { // moves through boxes and skips boxes thats been used
 if (arr[i] < arr[i + 1]) { // asks if left number is smaller than the number on right
 int temp = arr[i];  // holds the left number so it doesnt get lost 
 arr[i] = arr[i + 1]; // moves right numebr to the left box
 arr[i + 1] = temp; // drops the saved number in temp into the right box
 }
}
}

for(int i=0; i<SIZE; i++){ // loop that moves index to index 
cout << arr[i] << " "; // prints sorted array one by one

}


return 0; } // program ends
