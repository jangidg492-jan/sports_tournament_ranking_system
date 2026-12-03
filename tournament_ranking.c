/*
 * SPORTS TOURNAMENT RANKING SYSTEM
 * --------------------------------
 * - Teams are stored in an ARRAY
 * - Ranking can be made using QUICK SORT or HEAP SORT
 * - Rank rule: more points first. If points are same,
 *   better goal difference first. If still same, more goals scored first.
 * - Points: Win = 3, Draw = 1, Loss = 0
 */

#include <stdio.h>
#include <string.h>

#define MAX_TEAMS 20

typedef struct {
    char name[30];
    int played, won, drawn, lost;
    int goalsFor, goalsAgainst;
    int points;
} Team;

Team teams[MAX_TEAMS];   /* main array that keeps all teams */
int teamCount = 0;

/* ---------- Helper functions ---------- */

int goalDiff(Team t) {
    return t.goalsFor - t.goalsAgainst;
}

/* returns 1 if team a should be ranked ABOVE team b */
int isBetter(Team a, Team b) {
    if (a.points != b.points) return a.points > b.points;
    if (goalDiff(a) != goalDiff(b)) return goalDiff(a) > goalDiff(b);
    return a.goalsFor > b.goalsFor;
}

void swap(Team *a, Team *b) {
    Team temp = *a;
    *a = *b;
    *b = temp;
}

/* ---------- QUICK SORT ---------- */

int partition(Team arr[], int low, int high) {
    Team pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (isBetter(arr[j], pivot)) {   /* better teams go to the left */
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(Team arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

/* ---------- HEAP SORT ---------- */
/* We build a heap where the WORST team is at the top.
   Moving the top to the end again and again gives best-to-worst order. */

void heapify(Team arr[], int n, int i) {
    int worst = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && isBetter(arr[worst], arr[left]))
        worst = left;
    if (right < n && isBetter(arr[worst], arr[right]))
        worst = right;

    if (worst != i) {
        swap(&arr[i], &arr[worst]);
        heapify(arr, n, worst);
    }
}

void heapSort(Team arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)     /* build the heap */
        heapify(arr, n, i);
    for (int i = n - 1; i > 0; i--) {        /* take out one by one */
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}

/* ---------- Table printing ---------- */

void printTable(Team arr[], int n) {
    printf("\n%-5s %-20s %3s %3s %3s %3s %4s %4s %4s %4s\n",
           "Rank", "Team", "P", "W", "D", "L", "GF", "GA", "GD", "Pts");
    printf("--------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %3d %3d %3d %3d %4d %4d %4d %4d\n",
               i + 1, arr[i].name, arr[i].played, arr[i].won,
               arr[i].drawn, arr[i].lost, arr[i].goalsFor,
               arr[i].goalsAgainst, goalDiff(arr[i]), arr[i].points);
    }
    printf("\n");
}

/* ---------- Menu actions ---------- */

void addTeam(void) {
    if (teamCount >= MAX_TEAMS) {
        printf("Team list is full (max %d).\n", MAX_TEAMS);
        return;
    }
    char name[30];
    printf("Enter team name (no spaces, use _ instead): ");
    scanf("%29s", name);

    for (int i = 0; i < teamCount; i++) {
        if (strcmp(teams[i].name, name) == 0) {
            printf("This team already exists.\n");
            return;
        }
    }
    Team t = {0};
    strcpy(t.name, name);
    teams[teamCount++] = t;
    printf("Team '%s' added.\n", name);
}

void listTeams(void) {
    printf("\nTeams:\n");
    for (int i = 0; i < teamCount; i++)
        printf("  %d. %s\n", i + 1, teams[i].name);
}

void recordMatch(void) {
    if (teamCount < 2) {
        printf("Add at least 2 teams first.\n");
        return;
    }
    listTeams();
    int a, b, ga, gb;
    printf("Enter first team number: ");
    scanf("%d", &a);
    printf("Enter second team number: ");
    scanf("%d", &b);

    if (a < 1 || a > teamCount || b < 1 || b > teamCount || a == b) {
        printf("Wrong team numbers.\n");
        return;
    }
    printf("Goals scored by %s: ", teams[a - 1].name);
    scanf("%d", &ga);
    printf("Goals scored by %s: ", teams[b - 1].name);
    scanf("%d", &gb);
    if (ga < 0 || gb < 0) {
        printf("Goals cannot be negative.\n");
        return;
    }

    Team *A = &teams[a - 1];
    Team *B = &teams[b - 1];

    A->played++;  B->played++;
    A->goalsFor += ga;  A->goalsAgainst += gb;
    B->goalsFor += gb;  B->goalsAgainst += ga;

    if (ga > gb)      { A->won++;  A->points += 3; B->lost++; }
    else if (gb > ga) { B->won++;  B->points += 3; A->lost++; }
    else              { A->drawn++; B->drawn++; A->points++; B->points++; }

    printf("Match saved.\n");
}

void showRanking(int useQuick) {
    if (teamCount == 0) {
        printf("No teams yet.\n");
        return;
    }
    Team copy[MAX_TEAMS];                 /* sort a copy, keep original safe */
    memcpy(copy, teams, sizeof(Team) * teamCount);

    if (useQuick) {
        quickSort(copy, 0, teamCount - 1);
        printf("\n=== RANKING (using QUICK SORT) ===");
    } else {
        heapSort(copy, teamCount);
        printf("\n=== RANKING (using HEAP SORT) ===");
    }
    printTable(copy, teamCount);
}

void loadSampleData(void) {
    const char *names[] = {"India", "Brazil", "Germany", "Spain", "Japan"};
    teamCount = 0;
    for (int i = 0; i < 5; i++) {
        Team t = {0};
        strcpy(t.name, names[i]);
        teams[teamCount++] = t;
    }
    /* quick helper to play matches: indexes and goals */
    int m[][4] = {
        {0, 1, 2, 1}, {0, 2, 1, 1}, {0, 3, 0, 2}, {0, 4, 3, 0},
        {1, 2, 2, 2}, {1, 3, 1, 0}, {1, 4, 4, 1},
        {2, 3, 0, 1}, {2, 4, 2, 0}, {3, 4, 1, 1}
    };
    for (int i = 0; i < 10; i++) {
        Team *A = &teams[m[i][0]];
        Team *B = &teams[m[i][1]];
        int ga = m[i][2], gb = m[i][3];
        A->played++;  B->played++;
        A->goalsFor += ga;  A->goalsAgainst += gb;
        B->goalsFor += gb;  B->goalsAgainst += ga;
        if (ga > gb)      { A->won++; A->points += 3; B->lost++; }
        else if (gb > ga) { B->won++; B->points += 3; A->lost++; }
        else              { A->drawn++; B->drawn++; A->points++; B->points++; }
    }
    printf("Sample data loaded (5 teams, 10 matches).\n");
}

/* ---------- Main ---------- */

int main(void) {
    int choice;
    do {
        printf("\n===== SPORTS TOURNAMENT RANKING SYSTEM =====\n");
        printf("1. Add team\n");
        printf("2. Record match result\n");
        printf("3. Show ranking (Quick Sort)\n");
        printf("4. Show ranking (Heap Sort)\n");
        printf("5. Load sample data\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Please enter a number.\n");
            while (getchar() != '\n');
            choice = 0;
            continue;
        }
        switch (choice) {
            case 1: addTeam(); break;
            case 2: recordMatch(); break;
            case 3: showRanking(1); break;
            case 4: showRanking(0); break;
            case 5: loadSampleData(); break;
            case 6: printf("Goodbye!\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 6);
    return 0;
}
