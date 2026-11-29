#ifndef SCOREBST_H
#define SCOREBST_H

#include <string>

using namespace std;

struct ScoreRecord {
    string playerName;
    double score;
    string opponentName;
    string result;

    ScoreRecord();
    ScoreRecord(string playerName, double score,
                string opponentName, string result);
};

// Binary search tree ordered by score. Equal scores are allowed and are
// placed in the right subtree.
class ScoreBST {
private:
    struct Node {
        ScoreRecord record;
        Node* left;
        Node* right;
    };

    Node* root;
    int count;

    void destroy(Node* node);
    void insert(Node*& node, ScoreRecord record);
    bool searchPlayer(Node* node, string name, ScoreRecord& out) const;
    bool searchScore(Node* node, double score, ScoreRecord& out) const;
    int collect(Node* node, ScoreRecord* out, int max, int written) const;

public:
    ScoreBST();
    ~ScoreBST();

    void insert(string playerName, double score,
                string opponentName, string result);
    bool searchPlayer(string name, ScoreRecord& out) const;
    bool searchScore(double score, ScoreRecord& out) const;
    int collect(ScoreRecord* out, int max) const;
    int size() const;
    void clear();
};

#endif
