#include "Inventaris.h"
#include <iomanip>

void createList(NodeParent* &first){
    first = nullptr;
}
void insertParent(NodeParent* &first, string kode, string nama){
    if (findParent(first, kode) != nullptr) {
        cout << "Barang dengan kode " << kode << " sudah ada." << endl;
        return;
    }
    NodeParent* newNode = new NodeParent;
    newNode->kode_barang = kode;
    newNode->nama_barang = nama;
    newNode->total_stok = 0;
    newNode->first_child = nullptr;
    newNode->next_parent = nullptr;
    newNode->next_parent = first;
    first = newNode;
    cout << "Barang " << nama << " (" << kode << ") ditambahkan." << endl;
}
NodeParent* findParent(NodeParent* first, string kode){
    NodeParent* current = first;
    while (current != nullptr) {
        if (current->kode_barang == kode) {
            return current;
        }
        current = current->next_parent;
    }
    return nullptr;
}
bool insertChild(NodeParent* first, string kode_parent, string id_batch, string tgl, int stok, string lokasi){
    NodeParent* parent = findParent(first, kode_parent);
    if (parent == nullptr) {
        cout << "Barang (" << kode_parent << ") tidak ditemukan untuk penambahan batch." << endl;
        return false;
    }
    NodeChild* newChild = new NodeChild;
    newChild->id_batch = id_batch;
    newChild->tanggal_masuk = tgl;
    newChild->jumlah_stok = stok;
    newChild->lokasi_rak = lokasi;
    newChild->next_child = nullptr;
    newChild->next_child = parent->first_child;
    parent->first_child = newChild;
    updateParentTotalStok(parent);
    cout << "Batch " << id_batch << " (Stok: " << stok << ") ditambahkan ke " << parent->nama_barang << "." << endl;
    return true;
}
void updateParentTotalStok(NodeParent* parent){
    int total = 0;
    NodeChild* current = parent->first_child;
    while (current != nullptr) {
        total += current->jumlah_stok;
        current = current->next_child;
    }
    parent->total_stok = total;
}
void displayAll(NodeParent* first){
    if (first == nullptr) {
        cout << "Inventaris kosong." << endl;
        return;
    }

    cout << "=====================================================================================================" << endl;
    cout << "                                         INVENTARIS GUDANG                                          " << endl;
    cout << "=====================================================================================================" << endl;

    NodeParent* currentParent = first;
    while (currentParent != nullptr) {

        cout << ">> BARANG: " << currentParent->nama_barang << " (" << currentParent->kode_barang << ") | TOTAL STOK: " << currentParent->total_stok << endl;
        cout << "-----------------------------------------------------------------------------------------------------" << endl;

        NodeChild* currentChild = currentParent->first_child;
        if (currentChild == nullptr) {
            cout << "   [Tidak ada detail batch]" << endl;
        } else {
            cout << setw(15) << left << "ID BATCH"
                 << setw(15) << left << "TGL MASUK"
                 << setw(15) << left << "STOK"
                 << setw(15) << left << "LOKASI RAK" << endl;
            cout << "   --------------------------------------------------------------------------------------------------" << endl;

            while (currentChild != nullptr) {
                cout << "   " << setw(14) << left << currentChild->id_batch
                     << setw(15) << left << currentChild->tanggal_masuk
                     << setw(15) << left << currentChild->jumlah_stok
                     << setw(15) << left << currentChild->lokasi_rak << endl;
                currentChild = currentChild->next_child;
            }
        }
        cout << endl;
        currentParent = currentParent->next_parent;
    }
    cout << "=====================================================================================================" << endl;
}
void cariBarang(NodeParent* first, string kode_parent);
void cariBatchTertua(NodeParent* first, string kode_parent);
void deleteParent(NodeParent* &first, string kode);
void deleteChild(NodeParent* first, string kode_parent, string id_batch);

