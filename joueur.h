typedef struct{
    char pseudo[50];
    int score;
    int hand[7];
    int moveBack;    // 1 (True) : player continue the set, 0(False) else
} Player;   