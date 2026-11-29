#ifndef KNIGHTGRAPH_H
#define KNIGHTGRAPH_H

// The graph has one vertex for every square of the chessboard.
const int KNIGHT_GRAPH_VERTICES = 64;

// A knight has at most eight possible moves, so eight neighbours is enough.
const int KNIGHT_GRAPH_MAX_DEGREE = 8;

// Result of one BFS run. The GUI displays visitOrder[].
struct KnightBfsResult {
    int startVertex;
    int visitOrder[KNIGHT_GRAPH_VERTICES];
    int visitedCount;

    KnightBfsResult();
};

// Simple array-based FIFO queue used by BFS. No STL queue is used.
class KnightQueue {
private:
    int items[KNIGHT_GRAPH_VERTICES];
    int frontIndex;
    int rearIndex;

public:
    KnightQueue();

    bool isEmpty() const;
    bool isFull() const;
    void enqueue(int value);
    int dequeue();
};

// Graph of all 64 chessboard squares. Two squares are connected when a
// knight can move between them.
//
// Row 0 is rank 8 and column 0 is file a (the same layout as ChessBoard),
// so vertex = row * 8 + column. For example, a1 is vertex 56 and h8 is 7.
class KnightGraph {
private:
    // Adjacency list: adjacency[v] holds the neighbours of vertex v.
    int adjacency[KNIGHT_GRAPH_VERTICES][KNIGHT_GRAPH_MAX_DEGREE];
    int degree[KNIGHT_GRAPH_VERTICES];

public:
    KnightGraph();

    int getVertex(int row, int col) const;
    int getRow(int vertex) const;
    int getCol(int vertex) const;
    int getDegree(int vertex) const;
    int getNeighbor(int vertex, int index) const;

    // Converts the starting square to a vertex, then traverses the graph.
    KnightBfsResult breadthFirstSearch(int startRow, int startCol) const;
};

#endif
