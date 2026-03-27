#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>


int** createEmptyArray(int n, int m) {
    int** arr = new int*[n];
    for (int i = 0; i < n; i++) {
        arr[i] = new int[m];
        for (int j = 0; j < m; j++) {
            arr[i][j] = NULL;
        }
    }
    return arr;
}

void fillEmptyArray(int** arr, int n, int m) {
    char line[100];
    for (int i = 0; i < n; i++) {
        fgets(line, sizeof(line), stdin);
        arr[i][0] = atoi(strtok(line, " "));
        for (int j = 1; j < m; j++) {
            arr[i][j] = atoi(strtok(NULL, " "));
        }
    }
}

void printArray(int*** arr, int n, int m) {
    int temp = 0;
    for (int k = 0; k < n * m; k++) {
        if (arr[k] != NULL) temp++;
    }
    printf("%i\n", temp);
    for (int k = 0; k < n * m; k++) {
        if (arr[k] != NULL) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < m; j++) {
                    printf("%i ", arr[k][i][j]);
                }
                printf("\n");
            }
        }
    }
    for (int h = 0; h < n * m; h++) {
        if (arr[h] != NULL) {
            for (int i = 0; i < n; i++) {
                delete[] arr[h][i];
            }
            delete[] arr[h];
        }
    }
    delete[] arr;
}

int countEmpyTiles(int** arr, int n, int m) {
    int counter = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (arr[i][j] == 0) counter++;
        }
    }
    return counter;
}

int checkIfGameWon(int** arr, int n, int m, int k) {
    int currentSeries = 0;
    int currentDirX[4] = {1, -1, 0, 1};
    int currentDirY[4] = {0, 1, 1, 1};
    int changedPosX = 0;
    int changedPosY = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (arr[i][j] != 0) {
                for (int z = 0; z < 4; z++) {
                    currentSeries = 1;
                    changedPosX = j;
                    changedPosY = i;
                    while (currentSeries != 0) {
                        if (changedPosX < 0 || changedPosX >= m || changedPosY < 0 || changedPosY >= n) break;
                        if (arr[changedPosY][changedPosX] != arr[i][j]) break;
                        if (currentSeries == k) return arr[i][j];
                        changedPosX += currentDirX[z];
                        changedPosY += currentDirY[z];
                        currentSeries++;
                    }
                }
            }
        }
    }
    return 0;
}

bool checkIfTie(int** arr, int n, int m, int k) {
    if (countEmpyTiles(arr, n, m) == 0 && checkIfGameWon(arr, n, m, k) == 0) return true;
    return false;
}

int*** GEN_ALL_POS_MOV(int** arr, int n, int m, int k, int activePlayer) {
    int*** possibleMoves = new int** [n * m];
    for (int i = 0; i < n * m; i++) {
        possibleMoves[i] = NULL;
    }
    if (checkIfGameWon(arr, n, m, k) != 0) {
        return possibleMoves;
    }
    int temp = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (arr[i][j] == 0) {
                arr[i][j] = activePlayer;
                possibleMoves[temp] = new int*[n];
                for (int h = 0; h < n; h++) {
                    possibleMoves[temp][h] = new int[m];
                    for (int l = 0; l < m; l++) {
                        possibleMoves[temp][h][l] = arr[h][l];
                    }
                }
                arr[i][j] = 0;
                temp++;
            }
        }
    }
    return possibleMoves;
}

int*** GEN_ALL_POS_MOV_CUT_IF_GAME_OVER(int** arr, int n, int m, int k, int activePlayer) {
    int*** possibleMoves = GEN_ALL_POS_MOV(arr, n, m, k, activePlayer);
    for (int h = 0; h < n * m; h++) {
        if (possibleMoves[h] != NULL) {
            if (checkIfGameWon(possibleMoves[h], n, m, k) == activePlayer) {
                for (int a = 0; a < n * m; a++) {
                    if (a != h) {
                        if (possibleMoves[a] == NULL) continue;
                        for (int p = 0; p < n; p++) delete[] possibleMoves[a][p];
                        delete[] possibleMoves[a];
                        possibleMoves[a] = NULL;
                    }
                }
                return possibleMoves;
            }
        }
    }
    return possibleMoves;
}

int changePlayer(int activePlayer) {
    if (activePlayer == 1) return 2;
    return 1;
}

int playerToScore(int activePlayer) {
    if (activePlayer == 1) return -1;
    if (activePlayer == 2) return 1;
    return 0;
}

int calcScore(int score, int change, int activePlayer) {
    int newScore = change;
    if (activePlayer == 1) {
        if (change < score) newScore = change;
    }
    if (activePlayer == 2) {
        if (change > score) newScore = change;
    }
    return newScore;
}

int SOLVE_GAME_STATE(int** arr, int n, int m, int k, int activePlayer) {
    int*** possibleMoves = GEN_ALL_POS_MOV(arr, n, m, k, activePlayer);
    int score;
    if (activePlayer == 1) score = 1;
    if (activePlayer == 2) score = -1;
    bool stop = false;
    for (int h = 0; h < n * m; h++) {
        if (possibleMoves[h] != NULL) {
            if (checkIfTie(possibleMoves[h], n, m, k)) {
                score = calcScore(score, 0, activePlayer);
                stop = true;
            }
            int temp = checkIfGameWon(possibleMoves[h], n, m, k);
            if (temp != 0) {
                score = calcScore(score, playerToScore(temp), activePlayer);
                stop = true;
            }
            if (stop == false) {
                score = calcScore(score, SOLVE_GAME_STATE(possibleMoves[h], n, m, k, changePlayer(activePlayer)), changePlayer(activePlayer));
            }
            if (score == playerToScore(activePlayer)) return score;
        }
    }
    return score;
}

int SOLVE_GAME_STATE2(int** arr, int n, int m, int k, int activePlayer) {
    int score = checkIfGameWon(arr, n, m, k);
    if (score == 1) return -1;
    if (score == 2) return 1;
    if (checkIfTie(arr, n, m, k) == true) return 0;
    int best;
    if (activePlayer == 1) {
        best = 1;
    } else {
        best = -1;
    }
    int*** possibleMoves = GEN_ALL_POS_MOV_CUT_IF_GAME_OVER(arr, n, m, k, activePlayer);
    for (int h = 0; h < n * m; h++) {
        if (possibleMoves[h] != NULL) {
            int temp = SOLVE_GAME_STATE2(possibleMoves[h], n, m, k, changePlayer(activePlayer));
            if (activePlayer == 1 && temp < best) best = temp;
            if (activePlayer == 2 && temp > best) best = temp;
            if (best == playerToScore(activePlayer)) h = n * m;
        }
    }
    for (int h = 0; h < n * m; h++) {
        if (possibleMoves[h] != NULL) {
            for (int i = 0; i < n; i++) {
                delete[] possibleMoves[h][i];
            }
            delete[] possibleMoves[h];
        }
    }
    delete[] possibleMoves;
    return best;
}

int main() {
    std::ios::sync_with_stdio(false);
    while (true) {
        char input[100];
        if (fgets(input, sizeof(input), stdin) == NULL) exit(0);
        if (input[0] != 'G' && input[0] != 'S') continue;
        char* command = strtok(input, " ");
        int n = atoi(strtok(NULL, " "));
        int m = atoi(strtok(NULL, " "));
        int k = atoi(strtok(NULL, " "));
        int activePlayer = atoi(strtok(NULL, " "));
        int** arr = createEmptyArray(n, m);
        fillEmptyArray(arr, n, m);
        if (strcmp("GEN_ALL_POS_MOV", command) == 0) {
            int*** possibleMoves = GEN_ALL_POS_MOV(arr, n, m, k, activePlayer);
            printArray(possibleMoves, n, m);
        }
        if (strcmp("GEN_ALL_POS_MOV_CUT_IF_GAME_OVER", command) == 0) {
            int*** possibleMoves = GEN_ALL_POS_MOV_CUT_IF_GAME_OVER(arr, n, m, k, activePlayer);
            printArray(possibleMoves, n, m);
        }
        if (strcmp("SOLVE_GAME_STATE", command) == 0) {
            int temp = SOLVE_GAME_STATE2(arr, n, m, k, activePlayer);
            switch (temp) {
                case -1:
                    printf("FIRST_PLAYER_WINS\n");
                    break;
                case 0:
                    printf("BOTH_PLAYERS_TIE\n");
                    break;
                case 1:
                    printf("SECOND_PLAYER_WINS\n");
                    break;
            }
        }
        for (int i = 0; i < n; i++) {
            delete[] arr[i];
        }
        delete[] arr;
    }
}