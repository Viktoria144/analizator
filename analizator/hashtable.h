#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>

struct VarData {
    std::string id;
    std::string type;
    int lineNum;
    int kol_pos;
    bool flag;
    VarData() : flag(false) { }
    VarData(const std::string& id, const std::string& dt, int ln, int cp) : id(id), type(dt), lineNum(ln), kol_pos(cp), flag(false) { }
};

struct TableNode {
    VarData varData;
    int poradok;
    TableNode* sled;
    TableNode(const VarData& data, int order) : varData(data), poradok(order), sled(nullptr) { }
    TableNode(const std::string& id, const std::string& dt, int ln, int cp, int order) : varData(id, dt, ln, cp), poradok(order), sled(nullptr) { }
};

class HashTable {
private:
    static const int BASE_SIZE = 100;
    static const double MAX_LOAD;
    TableNode** table;
    int table_size;
    int kol_v;
    int sohr_zap;
    int hash_zn(const std::string& klyuch) const;
    void hash_zn2();
    void dr_table(TableNode** new_table, int new_size);

public:
    HashTable();
    ~HashTable();

    void dobavit_zapis(const VarData& data);
    void dobavit_zapis(const std::string& id, const std::string& dt, int ln, int cp);
    bool key_yes(const std::string& klyuch) const;
    VarData* search(const std::string& klyuch);
    const VarData* search(const std::string& klyuch) const;

    void zap_file(const std::string& imyaFayla) const;
    void del_all();

    int kol_table() const { return table_size; }
    int kol_zap() const { return sohr_zap; }

    class TableIterator {
    private:
        HashTable* konteyner;
        int id_table;
        TableNode* zapis;

    public:
        TableIterator(HashTable* tbl, int idx, TableNode* node) : konteyner(tbl), id_table(idx), zapis(node) { }

        bool no_ravno(const TableIterator& drugoy) const {
            return zapis != drugoy.zapis || id_table != drugoy.id_table;
        }

        TableIterator& perehod_sl() {
            if (zapis)
            {
                zapis = zapis->sled;
                if (!zapis)
                {
                    id_table++;
                    for (; id_table < konteyner->table_size && !konteyner->table[id_table]; id_table++) {
                    }
                    if (id_table < konteyner->table_size)
                    {
                        zapis = konteyner->table[id_table];
                    }
                }
            }

            return *this;
        }
        VarData& dannie() {
            return zapis->varData;
        }
        VarData* ykaz_dannie() {
            return &zapis->varData;
        }
    };

    TableIterator nac() {
        for (int idx = 0; idx < table_size; idx++)
        {
            if (table[idx])
            {
                return TableIterator(this, idx, table[idx]);
            }
        }
        return TableIterator(this, table_size, nullptr);
    }

    TableIterator kon() {
        return TableIterator(this, table_size, nullptr);
    }
};

#endif