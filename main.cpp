#include "party.h"
#include "search.h"
#include <cstdlib>
#include <iostream>
using std::cout;

static string readLine(const string &prompt) {
    cout << prompt;
    string s;
    if (!std::getline(std::cin, s)) std::exit(0);
    if (!s.empty() && s.back() == '\r') s.pop_back();
    return s;
}

static int readInt(const string &prompt, int min, int max) {
    while (true) {
        string s = readLine(prompt);
        int n = 0;
        bool valid = !s.empty() && s.size() <= 6;
        for (char c : s) {
            if (c < '0' || c > '9') valid = false;
            else if (valid) n = n * 10 + (c - '0');
        }
        if (valid && n >= min && n <= max) return n;
        cout << "Masukkan angka " << min << "-" << max << ".\n";
    }
}

static Species* findByName(Species *node, const string &nama) {
    if (node == nullptr) return nullptr;
    if (node->parent != nullptr && lower(node->nama) == lower(nama)) return node;
    Species *hasil = findByName(node->firstChild, nama);
    return hasil != nullptr ? hasil : findByName(node->nextSibling, nama);
}

static void tangkap(Party &p, Species *root) {
    if (p.size >= MAX_PARTY) { cout << "Party penuh (maks 6).\n"; return; }
    Species *s = findByName(root, readLine("Spesies: "));
    if (s == nullptr) { cout << "Spesies tidak ada di Pokedex.\n"; return; }
    string nick = readLine("Nickname (kosong = nama spesies): ");
    int level = readInt("Level (1-100): ", 1, 100);
    addPokemon(p, nick.empty() ? s->nama : nick, level, s);
    cout << s->nama << " bergabung ke party.\n";
}

static void evolve(Pokemon *x, Species *tujuan) {
    cout << x->nickname << " berevolusi: " << x->species->nama << " -> " << tujuan->nama << "!\n";
    if (x->nickname == x->species->nama) x->nickname = tujuan->nama;
    x->species = tujuan;
}

static void levelUp(Party &p) {
    Pokemon *x = findById(p, readInt("ID Pokemon: ", 1, 999999));
    if (x == nullptr) { cout << "ID tidak ditemukan.\n"; return; }
    if (x->level >= 100) { cout << "Level sudah maksimum.\n"; return; }
    x->level += readInt("Tambah berapa level: ", 1, 100 - x->level);
    cout << "Level sekarang " << x->level << ".\n";
    for (Species *c = x->species->firstChild; c != nullptr; c = c->nextSibling) {
        if (c->minLevel > 0 && x->level >= c->minLevel) {
            if (lower(readLine("Evolusi ke " + c->nama + "? (y/n): ")) == "y") evolve(x, c);
            return;
        }
    }
}

static void pakaiBatu(Party &p) {
    Pokemon *x = findById(p, readInt("ID Pokemon: ", 1, 999999));
    if (x == nullptr) { cout << "ID tidak ditemukan.\n"; return; }
    string batu = lower(readLine("Batu (Water/Thunder/Fire): "));
    for (Species *c = x->species->firstChild; c != nullptr; c = c->nextSibling) {
        if (!c->batu.empty() && lower(c->batu) == batu) { evolve(x, c); return; }
    }
    cout << "Batu tidak berpengaruh.\n";
}

int main() {
    Species *root = buildPokedex();
    Party party;
    createParty(party);
    addPokemon(party, "Charmander", 15, findSpecies(root, "Charmander"));
    addPokemon(party, "Pika", 12, findSpecies(root, "Pikachu"));
    addPokemon(party, "Eevee", 10, findSpecies(root, "Eevee"));

    int pilih;
    do {
        cout << "\n=== Pokemon Party Management ===\n"
             << "1. Tangkap Pokemon\n2. Lihat Party (depan)\n3. Lihat Party (belakang)\n"
             << "4. Tukar Posisi\n5. Lepas Pokemon\n6. Level Up\n7. Pakai Batu Evolusi\n"
             << "8. Lihat Tree Evolusi\n9. Cari di Party (semantik)\n10. Cari di Pokedex (semantik)\n0. Keluar\n";
        pilih = readInt("Pilihan: ", 0, 10);
        switch (pilih) {
            case 1: tangkap(party, root); break;
            case 2: printForward(party); break;
            case 3: printBackward(party); break;
            case 4: {
                printForward(party);
                int a = readInt("ID pertama: ", 1, 999999);
                int b = readInt("ID kedua: ", 1, 999999);
                cout << (swapPosition(party, a, b) ? "Posisi ditukar.\n" : "Gagal menukar.\n");
                break;
            }
            case 5:
                cout << (releasePokemon(party, readInt("ID Pokemon: ", 1, 999999))
                         ? "Pokemon dilepas.\n" : "Gagal: ID salah atau Pokemon terakhir.\n");
                break;
            case 6: levelUp(party); break;
            case 7: pakaiBatu(party); break;
            case 8: printTree(root, 0); break;
            case 9: searchParty(party, readLine("Cari (mis. 'api yang cepat'): ")); break;
            case 10: searchPokedex(root, readLine("Cari (mis. 'tank air'): ")); break;
        }
    } while (pilih != 0);

    clearParty(party);
    deleteTree(root);
}
