#include "best_score.h"

void maj_score(int t[], int score_actuel){
    int i;
    int res = 0;
    if (score_actuel <= t[9]) res = 1;
    for (i = 0; i < 10 && res != 1; i++) if (t[i] == score_actuel) res = 1;
    if (res == 0){
        i = 9;
        while (i > 0 && score_actuel > t[i - 1]){
            t[i] = t[i - 1];
            i--;
        }
        t[i] = score_actuel;
    }
}