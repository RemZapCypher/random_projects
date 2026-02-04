#include<bits/stdc++.h>
using namespace std;

const int height = 10;
const int width = 20;

int snake_head_row = 0;
int snake_head_column = 0;

int food_r = 5;
int food_c = 5;

int mapp[height][width] ={0};

void printMap()
{
    for(int i = 0; i < height; i++)
    {
        for(int j = 0; j < width; j++)
        {
            if(i == snake_head_row && j == snake_head_column) cout << "0";
            else if(i == food_r && j == food_c) cout << "F";
            else cout << ".";
        }
        cout << endl;
    }
}

void generateFood(){
    food_r = rand()%5;
    food_c = rand()%5;
}

int main()
{
    srand(time(0));
    generateFood();
    char k;
    printMap();

    while(1){
        cout << "Enter where to move" << endl;
        cin >> k;

        if(k == 'w')snake_head_row--;
        if(k == 'a')snake_head_column--;
        if(k == 's')snake_head_row++;
        if(k == 'd')snake_head_column++;

        if(snake_head_row < 0 || snake_head_row >= height ||
                snake_head_column < 0 || snake_head_column >= width){
            cout << "GAME OVER" << endl;
            break;
        }
        if(snake_head_row == food_r && snake_head_column == food_c) generateFood();

        printMap();
    }
}
