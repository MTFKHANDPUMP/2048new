#include <iostream>
#include <cstdio>
#include <conio.h>
#include <cstring>
#include <ctime>
#include <cstdlib>
#include <iomanip>

using namespace std;

int score = 0;
int a[6][6];
bool mov[6][6];
int i, j;

void spawn() {
      int empty_count = 0;
    for (int r = 1; r <= 4; r++)
              for (int c = 1; c <= 4; c++)
                            if (a[r][c] == 0) empty_count++;

    if (empty_count > 0) {
        int x, y;
        do {
            x = rand() % 4 + 1;
            y = rand() % 4 + 1;
        } while (a[x][y] != 0);
        a[x][y] = (rand() % 10 == 0) ? 4 : 2; 
    }
}


void init() {
      score = 0;
    memset(a, 0, sizeof(a));
    srand(time(0));
    spawn();
    spawn();
}


void drawmap() {
      system("cls");
    cout << "SCORE: " << score << endl;

    for (int r = 1; r <= 4; r++) {
        for (int c = 1; c <= 4; c++) {
            if (a[r][c] == 0) cout << setw(6) << ".";
            else cout << setw(6) << a[r][c];
        }
        cout << endl << endl;          }
              cout << "W/A/S/D to Move, Q to Quit." << endl;
}


void move() {
      memset(mov, false, sizeof(mov));
    char c = _getch();
    if (c == 'q') exit(0);

    bool changed = false;

    if (c == 'w') {
        for (j = 1; j <= 4; j++) {
            for (i = 2; i <= 4; i++) {
                if (!a[i][j]) continue;
                int k = i;
                while (k > 1 && !a[k - 1][j]) {
                    a[k - 1][j] = a[k][j];
                    a[k][j] = 0;
                    k--;
                    changed = true;
                }
                if (k > 1 && a[k][j] == a[k - 1][j] && !mov[k - 1][j]) {
                    a[k - 1][j] *= 2;
                    a[k][j] = 0;
                    score += a[k - 1][j];
                    mov[k - 1][j] = true;
                    changed = true;
                }
            }
        }
    }
    else if (c == 's') {
        for (j = 1; j <= 4; j++) {
            for (i = 3; i >= 1; i--) {
                if (!a[i][j]) continue;
                int k = i;
                while (k < 4 && !a[k + 1][j]) {
                    a[k + 1][j] = a[k][j];
                    a[k][j] = 0;
                    k++;
                    changed = true;
                }
                if (k < 4 && a[k][j] == a[k + 1][j] && !mov[k + 1][j]) {
                    a[k + 1][j] *= 2;
                    a[k][j] = 0;
                    score += a[k + 1][j];
                    mov[k + 1][j] = true;
                    changed = true;
                }
            }
        }
    }
    else if (c == 'a') {
        for (i = 1; i <= 4; i++) {
            for (j = 2; j <= 4; j++) {
                if (!a[i][j]) continue;
                int k = j;
                while (k > 1 && !a[i][k - 1]) {
                    a[i][k - 1] = a[i][k];
                    a[i][k] = 0;
                    k--;
                    changed = true;
                }
                if (k > 1 && a[i][k] == a[i][k - 1] && !mov[i][k - 1]) {
                    a[i][k - 1] *= 2;
                    a[i][k] = 0;
                    score += a[i][k - 1];
                    mov[i][k - 1] = true;
                    changed = true;
                }
            }
        }
    }
    else if (c == 'd') {
        for (i = 1; i <= 4; i++) {
            for (j = 3; j >= 1; j--) {
                if (!a[i][j]) continue;
                int k = j;
                while (k < 4 && !a[i][k + 1]) {
                    a[i][k + 1] = a[i][k];
                    a[i][k] = 0;
                    k++;
                    changed = true;
                }
                if (k < 4 && a[i][k] == a[i][k + 1] && !mov[i][k + 1]) {
                    a[i][k + 1] *= 2;
                    a[i][k] = 0;
                    score += a[i][k + 1];
                    mov[i][k + 1] = true;
                    changed = true;
                }
            }
        }
    }

    if (changed) spawn();
}


bool gameover() {
      for (int r = 1; r <= 4; r++)
                for (int c = 1; c <= 4; c++) {
            if (a[r][c] == 0) return false;
            if (r < 4 && a[r][c] == a[r + 1][c]) return false;
            if (c < 4 && a[r][c] == a[r][c + 1]) return false;
                }
    return true;
}


bool win() {
      for (int r = 1; r <= 4; r++)
                for (int c = 1; c <= 4; c++)
                              if (a[r][c] == 2048) return true;
    return false;
}


int main() {
      init();
    while (true) {
        drawmap();
        if (win()) {
            cout << "CONGRATULATIONS! YOU REACHED 2048!" << endl;
            break;
        }
        if (gameover()) {
            cout << "GAME OVER! No more possible moves." << endl;
            break;
        }
        move();
    }
    system("pause");
    return 0;
}
