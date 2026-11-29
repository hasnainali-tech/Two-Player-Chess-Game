#include "Sorting.h"

LeaderboardEntry::LeaderboardEntry() {
    totalScore = 0.0;
    games = 0;
    wins = 0;
    draws = 0;
    losses = 0;
}

bool Sorting::comesBefore(LeaderboardEntry a, LeaderboardEntry b) {
    if (a.totalScore != b.totalScore) {
        return a.totalScore > b.totalScore;   // Higher score first.
    }
    if (a.wins != b.wins) {
        return a.wins > b.wins;
    }
    return a.name < b.name;                   // Alphabetical tie-break.
}

void Sorting::swapEntries(LeaderboardEntry& a, LeaderboardEntry& b) {
    LeaderboardEntry temp = a;
    a = b;
    b = temp;
}

void Sorting::bubbleSort(LeaderboardEntry arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int i = 0; i < n - 1 - pass; i++) {
            if (comesBefore(arr[i + 1], arr[i])) {
                swapEntries(arr[i], arr[i + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void Sorting::insertionSort(LeaderboardEntry arr[], int n) {
    for (int i = 1; i < n; i++) {
        LeaderboardEntry key = arr[i];
        int j = i - 1;
        while (j >= 0 && comesBefore(key, arr[j])) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void Sorting::selectionSort(LeaderboardEntry arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            if (comesBefore(arr[j], arr[best])) {
                best = j;
            }
        }
        if (best != i) {
            swapEntries(arr[i], arr[best]);
        }
    }
}

void Sorting::sort(LeaderboardEntry arr[], int n, SortAlgorithm algorithm) {
    if (algorithm == BUBBLE_SORT) {
        bubbleSort(arr, n);
    } else if (algorithm == SELECTION_SORT) {
        selectionSort(arr, n);
    } else {
        insertionSort(arr, n);
    }
}

const char* Sorting::algorithmName(SortAlgorithm algorithm) {
    if (algorithm == BUBBLE_SORT) {
        return "Bubble Sort";
    }
    if (algorithm == SELECTION_SORT) {
        return "Selection Sort";
    }
    return "Insertion Sort";
}
