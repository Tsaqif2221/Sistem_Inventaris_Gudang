#ifndef INVENTARIS_H_INCLUDED
#define INVENTARIS_H_INCLUDED
#include <iostream>

using namespace std;

struct NodeChild {
    string id_batch;
    string tanggal_masuk;
    int jumlah_stok;
    string lokasi_rak;
    NodeChild* next_child;
};

struct NodeParent {
    string kode_barang;
    string nama_barang;
    int total_stok;
    NodeParent* next_parent;
    NodeChild* first_child;
};
void createList(NodeParent* &first);
void insertParent(NodeParent* &first, string kode, string nama);
NodeParent* findParent(NodeParent* first, string kode);
void deleteParent(NodeParent* &first, string kode);
bool insertChild(NodeParent* first, string kode_parent, string id_batch, string tgl, int stok, string lokasi);
void updateParentTotalStok(NodeParent* parent);
void deleteChild(NodeParent* first, string kode_parent, string id_batch);
void displayAll(NodeParent* first);
void cariBarang(NodeParent* first, string kode_parent);
void cariBatchTertua(NodeParent* first, string kode_parent);
#endif // INVENTARIS_H_INCLUDED
