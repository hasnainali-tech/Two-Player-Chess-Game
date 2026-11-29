#ifndef SORTING_H
#define SORTING_H

#include <string>

using namespace std;

struct LeaderboardEntry {
    string name;
    double totalScore;
    int games;
    int wins;
    int draws;
    int losses;

    LeaderboardEntry();
};

enum SortAlgorithm {
    BUBBLE_SORT,
    INSERTION_SORT,
    SELECTION_SORT
};

// All three algorithms are written by hand; std::sort is never used.
class Sorting {
public:
    static void bubbleSort(LeaderboardEntry arr[], int n);
    static void insertionSort(LeaderboardEntry arr[], int n);
    static void selectionSort(LeaderboardEntry arr[], int n);
    static void sort(LeaderboardEntry arr[], int n, SortAlgorithm algorithm);
    static const char* algorithmName(SortAlgorithm algorithm);

private:
    static bool comesBefore(LeaderboardEntry a, LeaderboardEntry b);
    static void swapEntries(LeaderboardEntry& a, LeaderboardEntry& b);
};

#endif
