#include<bits/stdc++.h>
using namespace std;

vector<char> board = {'0','1','2','3','4','5','6','7','8','9'};
vector<int> vis(10,0);

void printBoard() {
    cout << "--------------------\n";
    cout << "      |      |      \n";
    cout << "   " << board[1] << "  |   " << board[2] << "  |   " << board[3] << "  \n";
    cout << "      |      |      \n";
    cout << "--------------------\n";
    cout << "      |      |      \n";
    cout << "   " << board[4] << "  |   " << board[5] << "  |   " << board[6] << "  \n";
    cout << "      |      |      \n";
    cout << "--------------------\n";
    cout << "      |      |      \n";
    cout << "   " << board[7] << "  |   " << board[8] << "  |   " << board[9] << "  \n";
    cout << "      |      |      \n";
}

int main(){
    int player = 1, input;

    while(true){
        char mark = !(player%2 == 0)?'X':'O';
        printBoard();
        cout << "Enter your choice" << endl;
        cin >> input;
        if(input < 0 || input > 9){
            cout << "invalid input" << endl;
            break;
        }
        if(vis[input] != 1){
            vis[input] = 1;
            board[input] = mark;
        }
        player++;
    }
}

