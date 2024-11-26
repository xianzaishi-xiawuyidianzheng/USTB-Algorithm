#include <stdio.h>
#include <stdlib.h>

#define MAX_FOODS 16
#define MAX_NUTR 65536
#define INF 1 << 30

typedef struct {
    int steps;
    int last;
    int food;
} State;

int foods, nuts;
unsigned short reqMask = 0;
unsigned short foodMask[MAX_NUTR];
State dp[MAX_NUTR];
int queue[MAX_NUTR];
int front = 0, rear = 0;

int cmp(const void *a, const void *b) {
    return *(const int *)a - *(const int *)b;
}

void init() {
    for (int i = 0; i < MAX_NUTR; i++) {
        dp[i].steps = INF;
        dp[i].last = -1;
        dp[i].food = -1;
    }
    dp[0].steps = 0;
}

void enqueue(int state) {
    queue[rear++] = state;
}

int dequeue() {
    return queue[front++];
}

int main() {
    scanf("%d%d", &foods, &nuts);
    for (int i = 0; i < nuts; i++) {
        int nut;
        scanf("%d", &nut);
        reqMask |= (1 << nut);
    }

    for (int i = 0; i < foods; i++) {
        unsigned short mask = 0;
        for (int j = 0; j < nuts; j++) {
            int nut;
            scanf("%d", &nut);
            mask |= (1 << nut);
        }
        foodMask[i] = mask;
    }

    init();
    enqueue(0);

    while (front < rear) {
        int current = dequeue();
        if (current == reqMask) {
            break;
        }
        for (int i = 0; i < foods; i++) {
            unsigned short next_state = current | (foodMask[i] & reqMask);
            if (dp[next_state].steps > dp[current].steps + 1) {
                dp[next_state].steps = dp[current].steps + 1;
                dp[next_state].last = current;
                dp[next_state].food = i;
                enqueue(next_state);
            } else if (dp[next_state].steps == dp[current].steps + 1 && dp[next_state].food > i) {
                dp[next_state].last = current;
                dp[next_state].food = i;
            }
        }
    }

    if (dp[reqMask].steps == INF) {
        printf("-1\n");
    } else {
        int path[MAX_FOODS], pathLen = 0;
        int state = reqMask;
        while (state) {
            path[pathLen++] = dp[state].food;
            state = dp[state].last;
        }
        qsort(path, pathLen, sizeof(int), cmp);
        for (int i = 0; i < pathLen; i++) {
            printf("%d", path[i]);
            if (i < pathLen - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}