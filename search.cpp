#include "search.h"
#include <cmath>
#include <iostream>
using std::cout;

const int MAX_HASIL = 32;
const double AMBANG = 0.25;

struct Kata { const char *kata; int dim; };
const Kata KAMUS[] = {
    {"api",0},{"panas",0},{"bakar",0},{"membakar",0},{"fire",0},
    {"air",1},{"laut",1},{"berenang",1},{"basah",1},{"water",1},
    {"tanaman",2},{"daun",2},{"rumput",2},{"bunga",2},{"grass",2},
    {"listrik",3},{"petir",3},{"setrum",3},{"electric",3},
    {"terbang",4},{"burung",4},{"sayap",4},{"langit",4},{"udara",4},
    {"normal",5},{"biasa",5},
    {"cepat",6},{"gesit",6},{"lincah",6},{"kencang",6},
    {"kuat",7},{"penyerang",7},{"menyerang",7},{"ganas",7},{"sangar",7},
    {"tahan",8},{"tank",8},{"tebal",8},{"bertahan",8},{"pelindung",8},
    {"imut",9},{"lucu",9},{"kecil",9},{"menggemaskan",9}
};
const int N_KAMUS = sizeof(KAMUS) / sizeof(KAMUS[0]);

struct Hasil { const Pokemon *pokemon; const Species *species; double skor; };

string lower(string s) {
    for (char &c : s) if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
    return s;
}

bool queryToVector(const string &query, int q[DIM]) {
    for (int i = 0; i < DIM; i++) q[i] = 0;
    string kata, teks = lower(query) + " ";
    bool dikenal = false;
    for (char c : teks) {
        if (c >= 'a' && c <= 'z') { kata += c; continue; }
        for (int i = 0; i < N_KAMUS; i++)
            if (kata == KAMUS[i].kata) { q[KAMUS[i].dim] = 3; dikenal = true; }
        kata = "";
    }
    return dikenal;
}

double similarity(const int a[DIM], const int b[DIM]) {
    double dot = 0, na = 0, nb = 0;
    for (int i = 0; i < DIM; i++) {
        dot += a[i] * b[i];
        na += a[i] * a[i];
        nb += b[i] * b[i];
    }
    return (na == 0 || nb == 0) ? 0 : dot / (std::sqrt(na) * std::sqrt(nb));
}

// insertion sort: skor terbesar di depan
static void sisipkan(Hasil h[], int &n, Hasil baru) {
    if (baru.skor < AMBANG || n >= MAX_HASIL) return;
    int i = n++;
    while (i > 0 && h[i - 1].skor < baru.skor) { h[i] = h[i - 1]; i--; }
    h[i] = baru;
}

static void tampilkan(const Hasil h[], int n) {
    if (n == 0) cout << "Tidak ada Pokemon yang cocok.\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". (" << (int)(h[i].skor * 100 + 0.5) << "%) ";
        if (h[i].pokemon != nullptr) printPokemon(h[i].pokemon);
        else cout << h[i].species->nama << " - " << h[i].species->tipe << "\n";
    }
}

void searchParty(const Party &p, const string &query) {
    int q[DIM], n = 0;
    bool dikenal = queryToVector(query, q);
    Hasil h[MAX_HASIL];
    for (Pokemon *x = p.head; x != nullptr; x = x->next) {
        double skor = dikenal ? similarity(q, x->species->fitur) : 0;
        if (lower(query) == lower(x->nickname) || lower(query) == lower(x->species->nama)) skor = 1;
        sisipkan(h, n, {x, x->species, skor});
    }
    tampilkan(h, n);
}

// preorder traversal seluruh tree
static void telusuri(const Species *s, const int q[DIM], const string &query, Hasil h[], int &n) {
    if (s == nullptr) return;
    double skor = similarity(q, s->fitur);
    if (lower(query) == lower(s->nama)) skor = 1;
    if (s->parent != nullptr) sisipkan(h, n, {nullptr, s, skor});
    telusuri(s->firstChild, q, query, h, n);
    telusuri(s->nextSibling, q, query, h, n);
}

void searchPokedex(const Species *root, const string &query) {
    int q[DIM], n = 0;
    queryToVector(query, q);
    Hasil h[MAX_HASIL];
    telusuri(root, q, query, h, n);
    tampilkan(h, n < 5 ? n : 5);
}
