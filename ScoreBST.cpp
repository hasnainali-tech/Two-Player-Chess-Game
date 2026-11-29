#include "ScoreBST.h"

ScoreRecord::ScoreRecord() {
    score = 0.0;
}

ScoreRecord::ScoreRecord(string playerName, double score,
                         string opponentName, string result) {
    this->playerName = playerName;
    this->score = score;
    this->opponentName = opponentName;
    this->result = result;
}

ScoreBST::ScoreBST() {
    root = nullptr;
    count = 0;
}

ScoreBST::~ScoreBST() {
    clear();
}

void ScoreBST::destroy(Node* node) {
    if (node == nullptr) {
        return;
    }
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void ScoreBST::insert(Node*& node, ScoreRecord record) {
    if (node == nullptr) {
        node = new Node;
        node->record = record;
        node->left = nullptr;
        node->right = nullptr;
        count++;
        return;
    }
    if (record.score < node->record.score) {
        insert(node->left, record);
    } else {
        insert(node->right, record);
    }
}

void ScoreBST::insert(string playerName, double score,
                      string opponentName, string result) {
    insert(root, ScoreRecord(playerName, score, opponentName, result));
}

bool ScoreBST::searchPlayer(Node* node, string name,
                            ScoreRecord& out) const {
    if (node == nullptr) {
        return false;
    }
    if (node->record.playerName == name) {
        out = node->record;
        return true;
    }
    if (searchPlayer(node->left, name, out)) {
        return true;
    }
    return searchPlayer(node->right, name, out);
}

bool ScoreBST::searchScore(Node* node, double score,
                           ScoreRecord& out) const {
    if (node == nullptr) {
        return false;
    }

    double difference = node->record.score - score;
    if (difference < 0) {
        difference = -difference;
    }
    if (difference < 0.000001) {
        out = node->record;
        return true;
    }
    if (score < node->record.score) {
        return searchScore(node->left, score, out);
    }
    return searchScore(node->right, score, out);
}

bool ScoreBST::searchPlayer(string name, ScoreRecord& out) const {
    return searchPlayer(root, name, out);
}

bool ScoreBST::searchScore(double score, ScoreRecord& out) const {
    return searchScore(root, score, out);
}

int ScoreBST::collect(Node* node, ScoreRecord* out, int max,
                      int written) const {
    if (node == nullptr) {
        return written;
    }
    written = collect(node->left, out, max, written);
    if (written < max) {
        out[written] = node->record;
        written++;
    }
    return collect(node->right, out, max, written);
}

int ScoreBST::collect(ScoreRecord* out, int max) const {
    return collect(root, out, max, 0);
}

int ScoreBST::size() const {
    return count;
}

void ScoreBST::clear() {
    destroy(root);
    root = nullptr;
    count = 0;
}
