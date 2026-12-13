#include "tree.h"
#include <iostream>
using std::cout;

Species* createSpecies(const string &nama, const string &tipe, int minLevel,
                       const string &batu, const int fitur[DIM]) {
    Species *s = new Species{nama, tipe, minLevel, batu, {0}, nullptr, nullptr, nullptr};
    for (int i = 0; i < DIM; i++) s->fitur[i] = fitur[i];
    return s;
}

void insertChild(Species *parent, Species *child) {
    child->parent = parent;
    if (parent->firstChild == nullptr) {
        parent->firstChild = child;
    } else {
        Species *p = parent->firstChild;
        while (p->nextSibling != nullptr) p = p->nextSibling;
        p->nextSibling = child;
    }
}

Species* findSpecies(Species *root, const string &nama) {
    if (root == nullptr) return nullptr;
    if (root->nama == nama) return root;
    Species *hasil = findSpecies(root->firstChild, nama);
    return hasil != nullptr ? hasil : findSpecies(root->nextSibling, nama);
}

void printTree(const Species *node, int depth) {
    if (node == nullptr) return;
    for (int i = 0; i < depth; i++) cout << "   ";
    cout << "- " << node->nama;
    if (node->minLevel > 0) cout << " (Lv " << node->minLevel << ")";
    if (node->batu != "") cout << " (" << node->batu << " Stone)";
    cout << "\n";
    printTree(node->firstChild, depth + 1);
    printTree(node->nextSibling, depth);
}

static Species* add(Species *parent, const string &nama, const string &tipe,
                    int lv, const string &batu, const int f[DIM]) {
    Species *s = createSpecies(nama, tipe, lv, batu, f);
    insertChild(parent, s);
    return s;
}

Species* buildPokedex() {
    // urutan bobot: api, air, tanaman, listrik, terbang, normal, cepat, kuat, tahan, imut
    const int kosong[DIM] = {0};
    Species *root = createSpecies("Pokedex", "-", 0, "", kosong);
    Species *a, *b;

    const int bulba[DIM] = {0,0,3,0,0,0,1,1,2,2}, ivy[DIM] = {0,0,3,0,0,0,1,2,2,1},
              venu[DIM]  = {0,0,3,0,0,0,1,2,3,0};
    a = add(root, "Bulbasaur", "Grass/Poison", 0, "", bulba);
    b = add(a, "Ivysaur", "Grass/Poison", 16, "", ivy);
    add(b, "Venusaur", "Grass/Poison", 32, "", venu);

    const int charm[DIM] = {3,0,0,0,0,0,2,1,0,2}, meleon[DIM] = {3,0,0,0,0,0,2,2,1,0},
              zard[DIM]  = {3,0,0,0,2,0,3,3,1,0};
    a = add(root, "Charmander", "Fire", 0, "", charm);
    b = add(a, "Charmeleon", "Fire", 16, "", meleon);
    add(b, "Charizard", "Fire/Flying", 36, "", zard);

    const int squir[DIM] = {0,3,0,0,0,0,1,1,2,2}, war[DIM] = {0,3,0,0,0,0,1,2,2,1},
              blas[DIM]  = {0,3,0,0,0,0,1,2,3,0};
    a = add(root, "Squirtle", "Water", 0, "", squir);
    b = add(a, "Wartortle", "Water", 16, "", war);
    add(b, "Blastoise", "Water", 36, "", blas);

    const int pika[DIM] = {0,0,0,3,0,0,3,1,0,3}, rai[DIM] = {0,0,0,3,0,0,3,2,1,1};
    a = add(root, "Pikachu", "Electric", 0, "", pika);
    add(a, "Raichu", "Electric", 0, "Thunder", rai);

    const int eev[DIM] = {0,0,0,0,0,3,2,1,1,3}, vap[DIM] = {0,3,0,0,0,0,1,2,3,1},
              jol[DIM] = {0,0,0,3,0,0,3,2,0,1}, fla[DIM] = {3,0,0,0,0,0,1,3,1,1};
    a = add(root, "Eevee", "Normal", 0, "", eev);
    add(a, "Vaporeon", "Water", 0, "Water", vap);
    add(a, "Jolteon", "Electric", 0, "Thunder", jol);
    add(a, "Flareon", "Fire", 0, "Fire", fla);

    const int pid[DIM] = {0,0,0,0,3,2,2,1,0,2}, pido[DIM] = {0,0,0,0,3,2,2,2,1,0},
              pidt[DIM] = {0,0,0,0,3,2,3,2,1,0};
    a = add(root, "Pidgey", "Normal/Flying", 0, "", pid);
    b = add(a, "Pidgeotto", "Normal/Flying", 18, "", pido);
    add(b, "Pidgeot", "Normal/Flying", 36, "", pidt);

    const int snor[DIM] = {0,0,0,0,0,3,0,3,3,1};
    add(root, "Snorlax", "Normal", 0, "", snor);
    
    const int psy[DIM] = {0,3,0,0,0,0,1,1,1,3}, gold[DIM] = {0,3,0,0,0,0,2,2,2,0};
    a = add(root, "Psyduck", "Water", 0, "", psy);
    add(a, "Golduck", "Water", 33, "", gold);
    return root;
}

void deleteTree(Species *node) {
    if (node == nullptr) return;
    deleteTree(node->firstChild);
    deleteTree(node->nextSibling);
    delete node;
}
