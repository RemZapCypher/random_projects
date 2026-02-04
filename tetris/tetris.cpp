#include<bits/stdc++.h>
using namespace std;

int px = 4, py = 0; // piece position on the board
int W=20,H=40;
vector<string> board(H, string(W,' '));

vector<pair<int,int>> piece = {
    {0,0},
    {1,0},
    {2,0},
    {1,1}
};

bool fits(int x, int y)
{
    for(auto &c:piece)
    {
        int bx = x+c.first;
        int by = y+c.second;

        if(bx < 0 || bx >=W|| by < 0 || by >=H) return false;

        if(board[by][bx] != ' ') return false;
    }
    return true;
}


int main()
{
    for(int y = 0; y < H; y++){
        cout << "|";

        for(int x = 0; x < W; x++){
            bool pieceHere = false;

            for(auto &c: piece){
                int bx = px + c.first;
                int by = py + c.second;
                if(bx == x && by == y) pieceHere = true;
            }

            cout << (pieceHere? '#' : board[y][x]);
        }
        cout << "|" << endl;
    }
}
