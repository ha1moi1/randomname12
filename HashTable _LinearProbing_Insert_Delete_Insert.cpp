#include <iostream>
#include <string>

using namespace std;

#define LOAD 0.7
#define EMPTY 0
#define DELETED -1
#define OCCUPIED 1

struct NODE {
    int flag; // Lưu trạng thái của NODE: -1:DELETE, 0:EMPTY, Giá trị khác: Node đang tồn tại giá trị
    int key;
};

struct HASHTABLE {
    int M; // Kich thuoc bang bam
    int n; // so phan tu hien tai trong bang bam
    NODE *table;
};

int HF(HASHTABLE ht, int key) { return key % ht.M; }

int HF_LinearProbing(HASHTABLE ht, int key, int i) {
    int h=HF(ht, key);
    return (h + i) % ht.M;
}

bool Insert(HASHTABLE &ht, int key) {
    if ((double)(ht.n + 1) / ht.M > LOAD)
        return false;

    for (int i = 0; i < ht.M; i++) {
        int idx = HF_LinearProbing(ht, key, i);
        if (ht.table[idx].flag == EMPTY)
            break;
        if (ht.table[idx].flag == OCCUPIED && ht.table[idx].key == key)
            return false;
    }

    for (int i = 0; i < ht.M; i++) {
        int idx = HF_LinearProbing(ht, key, i);
        if (ht.table[idx].flag == EMPTY || ht.table[idx].flag == DELETED) {
            ht.table[idx].key = key;
            ht.table[idx].flag = OCCUPIED;
            ht.n++;
            return true;
        }
    }
    return false;
}

bool Delete(HASHTABLE &ht, int key) {
    for (int i = 0; i < ht.M; i++) {
        int idx = HF_LinearProbing(ht, key, i);
        if (ht.table[idx].flag == EMPTY)
            return false;
        if (ht.table[idx].flag == OCCUPIED && ht.table[idx].key == key) {
            ht.table[idx].flag = DELETED;
            ht.n--;
            return true;
        }
    }
    return false;
}

void CreateHashTable(HASHTABLE &ht) {
    cin >> ht.M;
    ht.n = 0;
    ht.table = new NODE[ht.M];
    for (int i = 0; i < ht.M; i++) {
        ht.table[i].flag = EMPTY;
    }

    int num;
    cin >> num;
    for (int i = 0; i < num; ++i) {
        int op, val;
        cin >> op >> val;
        if (op == 1) {
            Insert(ht, val);
        } else if (op == 0) {
            Delete(ht, val);
        }
    }
}

void Traverse(HASHTABLE ht) {
    for (int i = 0; i < ht.M; i++) {
        cout << i << " --> ";
        if (ht.table[i].flag == OCCUPIED)
            cout << ht.table[i].key;
        else if (ht.table[i].flag == DELETED)
            cout << "DELETED";
        else
            cout << "EMPTY";
        cout << endl;
    }
}

void DeleteHashtable(HASHTABLE &ht) {
    delete [] ht.table;
    ht.table = NULL;
    ht.M = 0;
}

int main(){
    HASHTABLE H;
    CreateHashTable(H);
    Traverse(H);
    DeleteHashtable(H);
    return 0;
}
