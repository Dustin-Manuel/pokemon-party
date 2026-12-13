# Pokemon Party Management (FireRed/LeafGreen)

Simulasi console untuk mekanik pengelolaan party dan evolusi Pokemon.

## Fitur
Tangkap, lihat (maju/mundur), tukar posisi, lepas, level up, evolusi (level/batu),
lihat tree evolusi, dan pencarian semantik di party maupun Pokedex.

## Struktur Data
- Doubly Linked List: party (maks 6), penelusuran dua arah dan penyusunan ulang node.
- General Tree (first child - next sibling): hubungan evolusi, termasuk cabang Eevee.
- Setiap node party menunjuk ke satu node tree.

## Pencarian semantik
Kata pada query dipetakan lewat kamus sinonim ke vektor 10 konsep, lalu dibandingkan
dengan vektor tiap spesies memakai cosine similarity. Ini versi sederhana, bukan model AI:
kata di luar kamus diabaikan dan negasi ("tidak cepat") tidak dipahami.

## Cara menjalankan
    g++ -std=c++17 main.cpp party.cpp tree.cpp search.cpp -o pokemon
    ./pokemon        (Windows: pokemon.exe)

## Anggota
1. Dustin Manuel Yohanes (109102500029)
2. Ulyva Lia Ramadhani (109102500010)
3. Marchello Christian (109102500014)