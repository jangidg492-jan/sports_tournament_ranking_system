# Sports Tournament Ranking System

A simple console project that keeps a sports tournament table and ranks the teams.
It uses an **array** to store the teams and lets you rank them with **Quick Sort** or **Heap Sort**.

The project is given in two versions. Both work the same way:

- `tournament_ranking.c` (C version)
- `tournament_ranking.cpp` (C++ version)

---

## Features

- Add teams (up to 20)
- Record the result of a match (goals scored by both teams)
- Points, wins, draws, losses and goals are updated automatically
- Show the ranking table using **Quick Sort**
- Show the ranking table using **Heap Sort**
- Load sample data to test the project quickly

---

## Rules used for ranking

| Result | Points |
|--------|--------|
| Win    | 3      |
| Draw   | 1      |
| Loss   | 0      |

Teams are ranked in this order:

1. More points ranks higher.
2. If points are the same, better goal difference ranks higher (goals scored minus goals conceded).
3. If that is also the same, the team that scored more goals ranks higher.

---

## How to run

You need a C or C++ compiler (for example GCC / g++).

**C version**

```
gcc tournament_ranking.c -o tournament
./tournament
```

**C++ version**

```
g++ tournament_ranking.cpp -o tournament
./tournament
```

On Windows, run `tournament.exe` instead of `./tournament`.

---

## How to use

When the program starts, you will see this menu:

```
1. Add team
2. Record match result
3. Show ranking (Quick Sort)
4. Show ranking (Heap Sort)
5. Load sample data
6. Exit
```

**Quick test:** type `5` to load sample data, then `3` or `4` to see the ranking.

**Your own tournament:**

1. Choose `1` and add all your teams.
2. Choose `2` after every match, pick the two teams and type their goals.
3. Choose `3` or `4` to see the current ranking.

Note: Type team names without spaces. Use `_` instead, for example `Real_Madrid`.

---

## Sample output

```
Rank  Team                    P   W   D   L   GF   GA   GD  Pts
--------------------------------------------------------------------
1     Brazil                  4   2   1   1    8    5    3    7
2     India                   4   2   1   1    6    4    2    7
3     Spain                   4   2   1   1    4    2    2    7
4     Germany                 4   1   2   1    5    4    1    5
5     Japan                   4   0   1   3    2   10   -8    1
```

P = played, W = won, D = drawn, L = lost, GF = goals for, GA = goals against, GD = goal difference, Pts = points.

---

## How the project works

**Array:** All teams are stored in one array of `Team` (a struct with name, matches, goals and points).

**Compare function (`isBetter`):** Decides which of two teams ranks higher using the rules above. Both sorting methods use this same function.

**Quick Sort:**
- Picks the last team as the pivot.
- Moves better teams to the left and weaker teams to the right.
- Repeats the same steps on the left and right parts.
- Average time: O(n log n)

**Heap Sort:**
- Builds a heap with the weakest team at the top.
- Moves the top team to the end of the array again and again.
- This leaves the array in order from best to weakest.
- Time: O(n log n) always

**Safe sorting:** The ranking functions sort a *copy* of the array, so the original team data is never changed.

---

## Main functions

| Function | Work |
|----------|------|
| `isBetter()` | Compares two teams |
| `quickSort()`, `partition()` | Quick Sort code |
| `heapSort()`, `heapify()` | Heap Sort code |
| `printTable()` | Prints the ranking table |
| `addTeam()` | Adds a new team |
| `recordMatch()` | Takes a match result and updates the teams |
| `showRanking()` | Sorts a copy of the array and prints it |
| `loadSampleData()` | Loads 5 teams and 10 matches |

---

## Limits

- Maximum 20 teams (change `MAX_TEAMS` in the code to increase this)
- Data is not saved when you close the program
- Team names cannot contain spaces

## Ideas to improve

- Save and load data from a file
- Add a knockout round
- Show the top 3 teams only
- Allow editing or deleting a match
