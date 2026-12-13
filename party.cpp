#include "party.h"
#include <iostream>
using std::cout;

void createParty(Party &p) {
    p.head = p.tail = nullptr;
    p.size = 0;
    p.nextId = 1;
}

// posisi dimulai dari 1
void insertAt(Party &p, Pokemon *x, int posisi) {
    Pokemon *after = p.head;
    for (int i = 1; i < posisi && after != nullptr; i++) after = after->next;
    x->next = after;
    x->prev = (after != nullptr) ? after->prev : p.tail;
    if (x->prev != nullptr) x->prev->next = x; else p.head = x;
    if (after != nullptr) after->prev = x; else p.tail = x;
    p.size++;
}

void unlink(Party &p, Pokemon *x) {
    if (x->prev != nullptr) x->prev->next = x->next; else p.head = x->next;
    if (x->next != nullptr) x->next->prev = x->prev; else p.tail = x->prev;
    x->prev = x->next = nullptr;
    p.size--;
}

bool addPokemon(Party &p, const string &nickname, int level, Species *species) {
    if (p.size >= MAX_PARTY) {
        cout << "Party sudah penuh!\n";
        return false;
    }
    Pokemon *x = new Pokemon{p.nextId++, level, nickname, species, nullptr, nullptr};
    insertAt(p, x, p.size + 1);
    return true;
}

Pokemon* findById(const Party &p, int id) {
    Pokemon *x = p.head;
    while (x != nullptr && x->id != id) x = x->next;
    return x;
}

int positionOf(const Party &p, const Pokemon *x) {
    int posisi = 1;
    for (Pokemon *q = p.head; q != x; q = q->next) posisi++;
    return posisi;
}

bool swapPosition(Party &p, int id1, int id2) {
    Pokemon *a = findById(p, id1), *b = findById(p, id2);
    if (a == nullptr || b == nullptr || a == b) return false;
    int pa = positionOf(p, a), pb = positionOf(p, b);
    if (pa > pb) {
        Pokemon *t = a; a = b; b = t;
        int n = pa; pa = pb; pb = n;
    }
    unlink(p, b);
    unlink(p, a);
    insertAt(p, b, pa);
    insertAt(p, a, pb);
    return true;
}

bool releasePokemon(Party &p, int id) {
    Pokemon *x = findById(p, id);
    if (x == nullptr) return false;
    if (p.size <= 1) {
        cout << "Pokemon terakhir tidak bisa dilepas!\n";
        return false;
    }
    unlink(p, x);
    delete x;
    return true;
}

void printPokemon(const Pokemon *x) {
    cout << "[ID " << x->id << "] " << x->nickname << " - " << x->species->nama
         << " | " << x->species->tipe << " | Lv " << x->level << "\n";
}

void printForward(const Party &p) {
    for (Pokemon *x = p.head; x != nullptr; x = x->next) printPokemon(x);
}

void printBackward(const Party &p) {
    for (Pokemon *x = p.tail; x != nullptr; x = x->prev) printPokemon(x);
}

void clearParty(Party &p) {
    while (p.head != nullptr) {
        Pokemon *x = p.head;
        unlink(p, x);
        delete x;
    }
}
