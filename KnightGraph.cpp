#include "KnightGraph.h"

KnightBfsResult::KnightBfsResult() {
    startVertex = -1;
    visitedCount = 0;
    for (int i = 0; i < KNIGHT_GRAPH_VERTICES; i++) {
        visitOrder[i] = -1;
    }
}

KnightQueue::KnightQueue() {
    frontIndex = 0;
    rearIndex = 0;
}

bool KnightQueue::isEmpty() const {
    return frontIndex == rearIndex;
}

bool KnightQueue::isFull() const {
    return rearIndex >= KNIGHT_GRAPH_VERTICES;
}

void KnightQueue::enqueue(int value) {
    if (isFull()) {
        return;
    }
    items[rearIndex] = value;
    rearIndex++;
}

int KnightQueue::dequeue() {
    if (isEmpty()) {
        return -1;
    }
    int value = items[frontIndex];
    frontIndex++;
    return value;
}

KnightGraph::KnightGraph() {
    // The eight L-shaped knight moves. The order matches the example
    // destinations of d4: b3, b5, c2, c6, e2, e6, f3, f5.
    const int rowOffset[8] = {1, -1, 2, -2, 2, -2, 1, -1};
    const int colOffset[8] = {-2, -2, -1, -1, 1, 1, 2, 2};

    for (int vertex = 0; vertex < KNIGHT_GRAPH_VERTICES; vertex++) {
        degree[vertex] = 0;
    }

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            int vertex = row * 8 + col;

            for (int move = 0; move < 8; move++) {
                int nextRow = row + rowOffset[move];
                int nextCol = col + colOffset[move];

                // Only squares inside the 8x8 board become graph edges.
                if (nextRow >= 0 && nextRow < 8 &&
                    nextCol >= 0 && nextCol < 8) {
                    adjacency[vertex][degree[vertex]] = nextRow * 8 + nextCol;
                    degree[vertex]++;
                }
            }
        }
    }
}

int KnightGraph::getVertex(int row, int col) const {
    if (row < 0 || row >= 8 || col < 0 || col >= 8) {
        return -1;
    }
    return row * 8 + col;
}

int KnightGraph::getRow(int vertex) const {
    if (vertex < 0 || vertex >= KNIGHT_GRAPH_VERTICES) {
        return -1;
    }
    return vertex / 8;
}

int KnightGraph::getCol(int vertex) const {
    if (vertex < 0 || vertex >= KNIGHT_GRAPH_VERTICES) {
        return -1;
    }
    return vertex % 8;
}

int KnightGraph::getDegree(int vertex) const {
    if (vertex < 0 || vertex >= KNIGHT_GRAPH_VERTICES) {
        return 0;
    }
    return degree[vertex];
}

int KnightGraph::getNeighbor(int vertex, int index) const {
    if (vertex < 0 || vertex >= KNIGHT_GRAPH_VERTICES ||
        index < 0 || index >= degree[vertex]) {
        return -1;
    }
    return adjacency[vertex][index];
}

KnightBfsResult KnightGraph::breadthFirstSearch(int startRow,
                                                int startCol) const {
    KnightBfsResult result;

    // 1. Convert the starting chessboard square to a vertex index.
    int start = getVertex(startRow, startCol);
    if (start < 0) {
        return result;
    }
    result.startVertex = start;

    // 2. No vertex has been visited yet.
    bool visited[KNIGHT_GRAPH_VERTICES];
    for (int vertex = 0; vertex < KNIGHT_GRAPH_VERTICES; vertex++) {
        visited[vertex] = false;
    }

    // 3. Put the start vertex in the queue and mark it visited.
    KnightQueue queue;
    visited[start] = true;
    queue.enqueue(start);

    // 4. Remove a vertex, record it, and enqueue its unvisited neighbours.
    while (!queue.isEmpty()) {
        int current = queue.dequeue();
        result.visitOrder[result.visitedCount] = current;
        result.visitedCount++;

        for (int i = 0; i < degree[current]; i++) {
            int next = adjacency[current][i];
            if (!visited[next]) {
                visited[next] = true;
                queue.enqueue(next);
            }
        }
    }

    return result;
}
