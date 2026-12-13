#ifndef SEARCH_H
#define SEARCH_H
#include "party.h"

// Semantic search berbasis konsep: query -> vektor, lalu cosine similarity
bool queryToVector(const string &query, int q[DIM]);
double similarity(const int a[DIM], const int b[DIM]);
void searchParty(const Party &p, const string &query);
void searchPokedex(const Species *root, const string &query);
string lower(string s);
#endif
