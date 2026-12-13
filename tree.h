#ifndef TREE_H
#define TREE_H
#include <string>
using std::string;

const int DIM = 10; // api, air, tanaman, listrik, terbang, normal, cepat, kuat, tahan, imut

// General tree (first child - next sibling)
struct Species {
    string nama, tipe;
    int minLevel;        // 0 = tidak berevolusi lewat level
    string batu;         // "" = tidak berevolusi lewat batu
    int fitur[DIM];      // bobot konsep 0-3 untuk semantic search
    Species *parent, *firstChild, *nextSibling;
};

Species* createSpecies(const string &nama, const string &tipe, int minLevel,
                       const string &batu, const int fitur[DIM]);
void insertChild(Species *parent, Species *child);
Species* findSpecies(Species *root, const string &nama);
void printTree(const Species *node, int depth);
Species* buildPokedex();
void deleteTree(Species *node);
#endif
