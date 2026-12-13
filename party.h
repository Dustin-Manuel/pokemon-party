#ifndef PARTY_H
#define PARTY_H
#include "tree.h"

const int MAX_PARTY = 6;

struct Pokemon {
    int id, level;
    string nickname;
    Species *species;   // penghubung ke node tree
    Pokemon *prev, *next;
};

struct Party {
    Pokemon *head, *tail;
    int size, nextId;
};

void createParty(Party &p);
bool addPokemon(Party &p, const string &nickname, int level, Species *species);
void insertAt(Party &p, Pokemon *x, int posisi);
void unlink(Party &p, Pokemon *x);
Pokemon* findById(const Party &p, int id);
int positionOf(const Party &p, const Pokemon *x);
bool swapPosition(Party &p, int id1, int id2);
bool releasePokemon(Party &p, int id);
void printPokemon(const Pokemon *x);
void printForward(const Party &p);
void printBackward(const Party &p);
void clearParty(Party &p);
#endif
