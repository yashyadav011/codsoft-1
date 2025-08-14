#include <iostream>
#include <cstdlib>   
#include <ctime>    
using namespace std;

int main() {
    int num;
    int guess;
    int tries = 0;

    srand(time(NULL)); 
    num = (rand() % 100) + 1;

    cout << "***WELCOME TO NUMBER GUESSING GAME***\n";

    do {
        cout << "Enter Your Number: ";
        cin >> guess;
        tries++;

        if (guess > num) {
            cout << "Too HIGH! Try Again.\n";
        } else if (guess < num) {
            cout << "Too LOW! Try Again.\n";
        } else {
            cout << "CORRECT! Number Of Tries:>> " << tries << endl;
        }
    } while (guess != num);

    cout << "****** NUMBER GUESSING GAME ENDS HERE ******\n";
    return 0;
}
