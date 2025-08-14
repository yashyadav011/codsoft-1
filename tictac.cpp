#include<iostream>
using namespace std;
int currentPlayer;
char currentMarker;
char board[3][3];

void resetBoard() {
    char ch = '1';
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            board[i][j] = ch++;
        }
    }
}

void drawBoard(){
    cout << "\n";
    cout<<" "<<board[0][0]<<" | "<<board[0][1]<<" | "<<board[0][2]<<"\n";
    cout<<"---|---|---\n";
    cout<<" "<<board[1][0]<<" | "<<board[1][1]<<" | "<<board[1][2]<<"\n";
    cout<<"---|---|---\n";
    cout<<" "<<board[2][0]<<" | "<<board[2][1]<<" | "<<board[2][2]<<"\n\n";
}

bool placeMarker(int slot){
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;
    if (board[row][col] != 'X' && board[row][col] != 'O'){
        board[row][col] = currentMarker;
        return true;
    }
    return false;
}

int winner(){
    // Rows
    for(int i = 0; i < 3; i++){
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2]){
            return currentPlayer;
        }
    }
    // Columns
    for(int i = 0; i < 3; i++){
        if(board[0][i] == board[1][i] && board[1][i] == board[2][i]){
            return currentPlayer;
        }
    }
    // Diagonals
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2]){
        return currentPlayer;
    }
    if(board[0][2] == board[1][1] && board[1][1] == board[2][0]){
        return currentPlayer;
    }

    return 0;
}

void swapPlayerMarker(){
    if(currentMarker == 'X'){
        currentMarker = 'O';
    } else {
        currentMarker = 'X';
    }

    if(currentPlayer == 1){
        currentPlayer = 2;
    } else {
        currentPlayer = 1;
    }
}

void game(){
    char markerP1;
    cout << "Player 1, choose your marker (X or O): ";
    cin >> markerP1;

    while(markerP1 != 'X' && markerP1 != 'O'){
        cout << "Invalid marker. Choose either X or O: ";
        cin >> markerP1;
    }

    char markerP2 = (markerP1 == 'X') ? 'O' : 'X';
    currentPlayer = 1;
    currentMarker = markerP1;

    drawBoard();
    int playerWon = 0;

    for(int i = 0; i < 9; i++){
        cout << "It's Player " << currentPlayer << "'s turn. Enter your slot (1-9): ";
        int slot;
        cin >> slot;

        if(slot < 1 || slot > 9){
            cout << "Invalid slot. Try again.\n";
            i--;
            continue;
        }

        if(!placeMarker(slot)){
            cout << "Slot already occupied! Try again.\n";
            i--;
            continue;
        }

        drawBoard();
        playerWon = winner();

        if(playerWon == 1){
            cout << "Player 1 wins!\n";
            return;
        }
        if(playerWon == 2){
            cout << "Player 2 wins!\n";
            return;
        }

        swapPlayerMarker();
    }

    cout << "It's a tie!\n";
}

int main(){
    char playAgain;

    do {
        resetBoard();
        game();

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> playAgain;

        // Convert to uppercase for safety
        playAgain = toupper(playAgain);

    } while (playAgain == 'Y');

    cout << "Thanks for playing!\n";
    return 0;
}
