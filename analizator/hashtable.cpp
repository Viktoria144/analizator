#include "hashtable.h"
#include <fstream>
#include <iostream>
#include <cmath>

const double HashTable::MAX_LOAD = 0.75;

HashTable::HashTable() : table_size(BASE_SIZE), kol_v(0), sohr_zap(0) {
    table = new TableNode * [table_size];
    int i = 0;
    while (i < table_size)
    {
        table[i] = nullptr;
        i++;
    }
}

HashTable::~HashTable() {
    del_all();
    delete[] table;
}

void HashTable::del_all() {
    int i = 0;
    while (i < table_size)
    {
        TableNode* zapis = table[i];
        while (zapis != nullptr)
        {
            TableNode* temp = zapis;
            zapis = zapis->sled;
            delete temp;
        }
        table[i] = nullptr;
        i++;
    }
    sohr_zap = 0;
    kol_v = 0;
}

int HashTable::hash_zn(const std::string& key) const {
    int zn_hash = 0;
    size_t pozitsiya = 0;
    while (pozitsiya < key.length())
    {
        zn_hash = (zn_hash * 31 + key[pozitsiya]) % table_size;
        pozitsiya++;
    }
    return zn_hash;
}

void HashTable::hash_zn2() {
    int new_size = table_size * 2;
    TableNode** new_table = new TableNode * [new_size];
    int i = 0;
    while (i < new_size)
    {
        new_table[i] = nullptr;
        i++;
    }
    dr_table(new_table, new_size);
    delete[] table;
    table = new_table;
    table_size = new_size;
}

void HashTable::dr_table(TableNode** new_table, int new_size) {
    int i = 0;
    while (i < table_size)
    {
        TableNode* zapis = table[i];
        while (zapis != nullptr)
        {
            TableNode* sleduyushchayaZapis = zapis->sled;
            int new_hash = 0;
            size_t pozitsiyaSimvola = 0;
            while (pozitsiyaSimvola < zapis->varData.id.length())
            {
                new_hash = (new_hash * 31 + zapis->varData.id[pozitsiyaSimvola]) % new_size;
                pozitsiyaSimvola++;
            }
            zapis->sled = new_table[new_hash];
            new_table[new_hash] = zapis;
            zapis = sleduyushchayaZapis;
        }
        i++;
    }
}

void HashTable::dobavit_zapis(const VarData& data) {
    if (key_yes(data.id))
    {
        return;
    }
    double zagruzka = static_cast<double>(sohr_zap) / table_size;
    if (zagruzka >= MAX_LOAD)
    {
        hash_zn2();
    }
    int zn_hash = hash_zn(data.id);
    TableNode* novayaZapis = new TableNode(data, kol_v++);
    if (table[zn_hash] == nullptr)
    {
        table[zn_hash] = novayaZapis;
    }
    else
    {
        TableNode* tekushchiy = table[zn_hash];
        while (tekushchiy->sled != nullptr)
        {
            tekushchiy = tekushchiy->sled;
        }
        tekushchiy->sled = novayaZapis;
    }

    sohr_zap++;
}

void HashTable::dobavit_zapis(const std::string& id, const std::string& dt, int ln, int cp) {
    VarData data(id, dt, ln, cp);
    dobavit_zapis(data);
}

bool HashTable::key_yes(const std::string& key) const {
    int zn_hash = hash_zn(key);
    TableNode* zapis = table[zn_hash];
    while (zapis != nullptr)
    {
        if (zapis->varData.id == key)
        {
            return true;
        }
        zapis = zapis->sled;
    }
    return false;
}

VarData* HashTable::search(const std::string& key) {
    int zn_hash = hash_zn(key);
    TableNode* zapis = table[zn_hash];
    while (zapis != nullptr) {
        if (zapis->varData.id == key)
        {
            return &zapis->varData;
        }
        zapis = zapis->sled;
    }
    return nullptr;
}

const VarData* HashTable::search(const std::string& key) const {
    int zn_hash = hash_zn(key);
    TableNode* zapis = table[zn_hash];
    while (zapis != nullptr)
    {
        if (zapis->varData.id == key)
        {
            return &zapis->varData;
        }
        zapis = zapis->sled;
    }
    return nullptr;
}

void HashTable::zap_file(const std::string& imyaFayla) const {
    std::ofstream vyvodnoyPotok(imyaFayla, std::ios::app);
    if (!vyvodnoyPotok.is_open())
    {
        std::cerr << "Could not open file for writing!";
        return;
    }
    vyvodnoyPotok << "Type | Lexeme | Index\n";
    const int MAX_ENTRIES = 10000;
    TableNode* zapisi[MAX_ENTRIES];
    int kolichestvoZapisey = 0;
    int i = 0;
    while (i < table_size && kolichestvoZapisey < MAX_ENTRIES)
    {
        TableNode* zapis = table[i];
        while (zapis != nullptr && kolichestvoZapisey < MAX_ENTRIES)
        {
            zapisi[kolichestvoZapisey++] = zapis;
            zapis = zapis->sled;
        }
        i++;
    }

    for (int i = 0; i < kolichestvoZapisey - 1; i++)
    {
        for (int j = 0; j < kolichestvoZapisey - i - 1; j++)
        {
            if (zapisi[j]->poradok > zapisi[j + 1]->poradok)
            {
                TableNode* temp = zapisi[j];
                zapisi[j] = zapisi[j + 1];
                zapisi[j + 1] = temp;
            }
        }
    }

    int poz = 0;
    while (poz < kolichestvoZapisey)
    {
        vyvodnoyPotok << zapisi[poz]->varData.type << " | " << zapisi[poz]->varData.id << " | " << zapisi[poz]->poradok << std::endl;
        poz++;
    }

    vyvodnoyPotok.close();
}