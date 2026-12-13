// Penghubung web <-> C++ (memakai party, tree, dan search yang sama)
#include "party.h"
#include "search.h"
#include <cstdint>
#include <iostream>
#include <sstream>
#include <emscripten/emscripten.h>
using std::to_string;

static Species *root = nullptr;
static Party party, wild;
static int idBaru = 1;
static string buffer;   // menampung teks yang dikirim ke JavaScript

static void baru(Party &list, const char *nama, int level) {
    Species *s = findSpecies(root, nama);
    if (s == nullptr) return;
    insertAt(list, new Pokemon{idBaru++, level, nama, s, nullptr, nullptr}, list.size + 1);
}

static void pindah(Party &dari, Party &ke, int id) {
    Pokemon *x = findById(dari, id);
    if (x == nullptr) return;
    unlink(dari, x);
    insertAt(ke, x, ke.size + 1);
}

static string alamat(const Pokemon *x) {
    if (x == nullptr) return "\"NULL\"";
    std::ostringstream o;
    o << "\"0x" << std::hex << reinterpret_cast<std::uintptr_t>(x) << "\"";
    return o.str();
}

static string listJson(const Party &list, bool mundur) {
    string j = "[";
    for (Pokemon *x = mundur ? list.tail : list.head; x != nullptr; x = mundur ? x->prev : x->next) {
        if (j.size() > 1) j += ",";
        j += "{\"id\":" + to_string(x->id) + ",\"level\":" + to_string(x->level) +
             ",\"nama\":\"" + x->species->nama + "\",\"tipe\":\"" + x->species->tipe +
             "\",\"addr\":" + alamat(x) + ",\"prev\":" + alamat(x->prev) +
             ",\"next\":" + alamat(x->next) + ",\"evolusi\":[";
        bool pertama = true;
        for (Species *c = x->species->firstChild; c != nullptr; c = c->nextSibling) {
            if (c->batu.empty() && x->level < c->minLevel) continue;
            if (!pertama) j += ",";
            pertama = false;
            j += "{\"nama\":\"" + c->nama + "\",\"batu\":\"" + c->batu + "\"}";
        }
        j += "]}";
    }
    return j + "]";
}

static string pohon(const Species *s) {
    if (s == nullptr) return "";
    string t = "<li>" + s->nama;
    if (s->minLevel > 0) t += " (Lv " + to_string(s->minLevel) + ")";
    if (!s->batu.empty()) t += " (" + s->batu + " Stone)";
    if (s->firstChild != nullptr) t += "<ul>" + pohon(s->firstChild) + "</ul>";
    return t + "</li>" + pohon(s->nextSibling);
}

extern "C" {
EMSCRIPTEN_KEEPALIVE void mulai() {
    if (root == nullptr) { root = buildPokedex(); createParty(party); createParty(wild); }
    clearParty(party);
    clearParty(wild);
    idBaru = 1;
    baru(party, "Charmander", 15); baru(party, "Pikachu", 12); baru(party, "Eevee", 10);
    baru(wild, "Bulbasaur", 8); baru(wild, "Squirtle", 9); baru(wild, "Pidgey", 17);
    baru(wild, "Snorlax", 30); baru(wild, "Psyduck", 20);
}

EMSCRIPTEN_KEEPALIVE const char* data(int mundur) {
    buffer = "{\"party\":" + listJson(party, false) + ",\"wild\":" + listJson(wild, mundur) + "}";
    return buffer.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* tree() {
    buffer = "<ul>" + pohon(root->firstChild) + "</ul>";
    return buffer.c_str();
}

EMSCRIPTEN_KEEPALIVE void tangkap(int id) { if (party.size < MAX_PARTY) pindah(wild, party, id); }
EMSCRIPTEN_KEEPALIVE void lepas(int id) { if (party.size > 1) pindah(party, wild, id); }

EMSCRIPTEN_KEEPALIVE void geser(int id, int arah) {
    Pokemon *x = findById(party, id);
    if (x == nullptr) return;
    int p = positionOf(party, x) + arah;
    if (p < 1 || p > party.size) return;
    unlink(party, x);
    insertAt(party, x, p);
}

EMSCRIPTEN_KEEPALIVE void levelUp(int id) {
    Pokemon *x = findById(party, id);
    if (x != nullptr && x->level < 100) x->level++;
}

EMSCRIPTEN_KEEPALIVE void evolusi(int id, const char *nama) {
    Pokemon *x = findById(party, id);
    if (x == nullptr) return;
    for (Species *c = x->species->firstChild; c != nullptr; c = c->nextSibling) {
        if (c->nama != nama || (c->batu.empty() && x->level < c->minLevel)) continue;
        if (x->nickname == x->species->nama) x->nickname = c->nama;
        x->species = c;
        return;
    }
}

// memakai searchParty / searchPokedex asli, output cout-nya ditangkap
EMSCRIPTEN_KEEPALIVE const char* cari(const char *query, int diDex) {
    std::ostringstream o;
    std::streambuf *lama = std::cout.rdbuf(o.rdbuf());
    if (diDex) searchPokedex(root, query); else searchParty(party, query);
    std::cout.rdbuf(lama);
    buffer = o.str();
    return buffer.c_str();
}
}
