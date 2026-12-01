#include<iostream>
#include<fstream>  // buat simpan & buka data dari file txt
#include<iomanip>  // buat rapihin tampilan tabel
#include<string>
using namespace std;

// =============================================================
// STRUCT
// =============================================================
struct Buku {
    int id;
    string judul;
    int stok;
};

struct Peminjaman {
    int idBuku;
    string namaPeminjam;
    bool sudahKembali; // true kalau udah dibalikin, false kalau masih dipinjam
};

Buku data_buku[100];
int hitungBuku = 0;

Peminjaman data_pinjam[100];
int hitungPinjam = 0;

const float DENDA_PER_HARI = 5000; // denda per hari keterlambatan

// =============================================================
// TAMPILAN UMUM
// =============================================================
void garis(char karakter, int ulang){
    for(int i = 0; i < ulang; i++){
        cout << karakter;
    }
    cout << endl;
}

void bersihkan(){
    cout << "\033[2J\033[1;1H";
}

void menu(){                      //tampilan  awal
    bersihkan();
    garis('-', 45);
    cout << "Sistem Perpustakaan Sederhana" << endl;
    garis('-', 45);
    cout << "1. Tambah data buku" << endl;
    cout << "2. Tampilkan semua buku" << endl;
    cout << "3. Pinjam buku" << endl;
    cout << "4. Kembalikan buku" << endl;
    cout << "5. Hapus data buku" << endl;
    cout << "6. Keluar" << endl;
    garis('-', 45);
}

// =============================================================
// [ORANG 1] TAMBAH & TAMPIL DATA BUKU
// =============================================================
void tambahBuku(){
    if(hitungBuku >= 100){
        cout << "Data buku sudah penuh." << endl;
        return;
    }

    cout << "ID Buku  : ";
    cin >> data_buku[hitungBuku].id;
    cout << "Judul    : ";
    getline(cin >> ws, data_buku[hitungBuku].judul);
    cout << "Stok     : ";
    cin >> data_buku[hitungBuku].stok;

    hitungBuku++;
    cout << "Buku berhasil ditambahkan." << endl;
}

int cariIndexBuku(int id){
    for(int i = 0; i < hitungBuku; i++){
        if(data_buku[i].id == id) return i;
    }
    return -1;
}

void tampilBuku(){
    if(hitungBuku == 0){
        cout << "Data buku masih kosong." << endl;
        return;
    }

    garis('-', 50);
    cout << left << setw(5) << "ID" << setw(30) << "Judul" << setw(10) << "Stok" << endl;
    garis('-', 50);

    for(int i = 0; i < hitungBuku; i++){
        cout << left << setw(5) << data_buku[i].id
             << setw(30) << data_buku[i].judul
             << setw(10) << data_buku[i].stok << endl;
    }
    garis('-', 50);
}

// cek apakah buku ini masih ada yang minjam, biar ga sembarangan dihapus
bool masihDipinjam(int id){
    for(int i = 0; i < hitungPinjam; i++){
        if(data_pinjam[i].idBuku == id && !data_pinjam[i].sudahKembali){
            return true;
        }
    }
    return false;
}

void hapusBuku(){
    if(hitungBuku == 0){
        cout << "Data buku masih kosong." << endl;
        return;
    }

    tampilBuku();
    int id;
    cout << "\nID buku yang mau dihapus: ";
    cin >> id;

    int idx = cariIndexBuku(id);
    if(idx == -1){
        cout << "Buku tidak ditemukan." << endl;
        return;
    }

    if(masihDipinjam(id)){
        cout << "Buku ini masih ada yang pinjam, tidak bisa dihapus dulu." << endl;
        return;
    }

    cout << "Data ditemukan: " << data_buku[idx].judul << endl;
    char yakin;
    cout << "Yakin mau hapus? (y/n): ";
    cin >> yakin;

    if(yakin == 'y' || yakin == 'Y'){
        // geser semua data setelah idx maju satu langkah
        for(int i = idx; i < hitungBuku - 1; i++){
            data_buku[i] = data_buku[i+1];
        }
        hitungBuku--;
        cout << "Buku berhasil dihapus." << endl;
    } else {
        cout << "Penghapusan dibatalkan." << endl;
    }
}

// =============================================================
// [ORANG 2] PINJAM BUKU
// cek stok dulu sebelum dipinjam
// =============================================================
void pinjamBuku(){
    if(hitungPinjam >= 100){
        cout << "Slot peminjaman sudah penuh." << endl;
        return;
    }

    tampilBuku();
    int id;
    cout << "\nID buku yang mau dipinjam: ";
    cin >> id;

    int idx = cariIndexBuku(id);
    if(idx == -1){
        cout << "Buku tidak ditemukan." << endl;
        return;
    }

    if(data_buku[idx].stok <= 0){
        cout << "Maaf, stok buku ini sedang habis." << endl;
        return;
    }

    data_pinjam[hitungPinjam].idBuku = id;
    cout << "Nama peminjam: ";
    getline(cin >> ws, data_pinjam[hitungPinjam].namaPeminjam);
    data_pinjam[hitungPinjam].sudahKembali = false;

    data_buku[idx].stok--; // stok berkurang satu
    hitungPinjam++;

    cout << "Peminjaman berhasil dicatat." << endl;
}

// =============================================================
// [ORANG 3] KEMBALIKAN BUKU & HITUNG DENDA
// jumlah hari telat diinput manual oleh user, bukan ambil dari tanggal sistem
// biar ga perlu pakai library waktu yang rumit
// =============================================================
void kembalikanBuku(){
    if(hitungPinjam == 0){
        cout << "Belum ada data peminjaman." << endl;
        return;
    }

    cout << "Daftar peminjaman yang masih aktif:" << endl;
    garis('-', 50);
    bool adaYangAktif = false;

    for(int i = 0; i < hitungPinjam; i++){
        if(!data_pinjam[i].sudahKembali){
            int idxBuku = cariIndexBuku(data_pinjam[i].idBuku);
            cout << i << ". " << data_pinjam[i].namaPeminjam
                 << " - " << data_buku[idxBuku].judul << endl;
            adaYangAktif = true;
        }
    }

    if(!adaYangAktif){
        cout << "Tidak ada peminjaman yang aktif saat ini." << endl;
        return;
    }

    garis('-', 50);
    int nomor;
    cout << "Pilih nomor peminjaman yang mau dikembalikan: ";
    cin >> nomor;

    if(nomor < 0 || nomor >= hitungPinjam || data_pinjam[nomor].sudahKembali){
        cout << "Nomor tidak valid." << endl;
        return;
    }

    int hariTelat;
    cout << "Berapa hari keterlambatan? (isi 0 kalau tidak telat): ";
    cin >> hariTelat;

    while(hariTelat < 0){
        cout << "Tidak boleh minus, ulangi: ";
        cin >> hariTelat;
    }

    float denda = hariTelat * DENDA_PER_HARI;

    cout << fixed << setprecision(0);
    if(denda > 0){
        cout << "Terlambat " << hariTelat << " hari, denda: Rp" << denda << endl;
    } else {
        cout << "Tidak ada denda, tepat waktu." << endl;
    }

    // update status dan kembalikan stok buku
    data_pinjam[nomor].sudahKembali = true;
    int idxBuku = cariIndexBuku(data_pinjam[nomor].idBuku);
    data_buku[idxBuku].stok++;

    cout << "Buku berhasil dikembalikan." << endl;
}

// =============================================================
// [ORANG 4] SIMPAN & BUKA DATA BUKU DARI FILE
// =============================================================
void simpanData(){
    ofstream file("data_buku.txt");

    if(!file){
        cout << "Gagal membuka file." << endl;
        return;
    }

    for(int i = 0; i < hitungBuku; i++){
        file << data_buku[i].id << endl;
        file << data_buku[i].judul << endl;
        file << data_buku[i].stok << endl;
    }

    file.close();
    cout << "Data buku berhasil disimpan." << endl;
}

void bukaData(){
    ifstream file("data_buku.txt");

    if(!file){
        cout << "File data belum ada." << endl;
        return;
    }

    hitungBuku = 0;
    while(file >> data_buku[hitungBuku].id){
        file.ignore();
        getline(file, data_buku[hitungBuku].judul);
        file >> data_buku[hitungBuku].stok;
        hitungBuku++;
    }

    file.close();
    cout << "Data buku berhasil dimuat dari file." << endl;
}

// =============================================================
// MAIN PROGRAM
// =============================================================
int main(){
    bukaData(); // coba muat data lama kalau ada
    int fitur;
    char ulangi = 'y';

    while(ulangi != 'n'){
        menu();
        cout << "Pilih fitur: ";
        cin >> fitur;
        bersihkan();

        if(fitur == 1){
            tambahBuku();
        } else if(fitur == 6){
            simpanData();
            cout << "Terima kasih." << endl;
            break;
        } else if(fitur == 2){
            tampilBuku();
        } else if(fitur == 3){
            pinjamBuku();
        } else if(fitur == 4){
            kembalikanBuku();
        } else if(fitur == 5){
            hapusBuku();
        } else {
            cout << "Tidak ada fitur dengan kode nomor tersebut." << endl;
        }

        simpanData(); // auto save tiap habis aksi
        cout << "\nKembali ke menu? (y/n): ";
        cin >> ulangi;
    }

    return 0;
}
