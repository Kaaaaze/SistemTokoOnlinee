#include "toko.h"
#include "ui.h"
#include <vector>

namespace {

std::vector<ui::MenuItem> buildMenuItems() {
    std::vector<ui::MenuItem> items;
    items.push_back({"1", "Tampilkan Semua Katalog",  "Lihat seluruh kategori & sayur",    1});
    items.push_back({"2", "Tambah Kategori",          "Buat kategori sayur baru",          2});
    items.push_back({"3", "Hapus Kategori",           "Hapus kategori beserta isinya",     3});
    items.push_back({"4", "Cari Kategori",            "Cari kategori berdasarkan ID",      4});
    items.push_back({"5", "Lihat Daftar Kategori",    "Ringkasan semua kategori",          5});
    items.push_back({"6", "Tambah Sayur",             "Tambah produk ke kategori",         6});
    items.push_back({"7", "Hapus Sayur",              "Hapus produk dari kategori",        7});
    items.push_back({"8", "Cari Sayur",               "Cari produk dalam kategori",        8});
    items.push_back({"9", "Lihat Sayur per Kategori", "Daftar sayur di satu kategori",     9});
    items.push_back({"B", "Beli Sayur",               "Transaksi pembelian & struk",      10});
    items.push_back({"L", "Laporan Total Aset",       "Ringkasan stok & valuasi toko",    11});
    items.push_back({"0", "Keluar",                   "Tutup aplikasi",                    0});
    return items;
}

adrParent promptSelectCategory(ListParent Toko, const std::string& label, const std::string& example) {
    printParent(Toko);
    if (Toko.first == nullptr) return nullptr;

    std::string idKat = ui::promptText(label, example);
    if (!isValidIdKategori(idKat)) {
        ui::renderStatus(ui::STATUS_ERROR, "Format ID Kategori harus 'K' diikuti angka (cth: K1)!");
        return nullptr;
    }
    adrParent P = findParent(Toko, idKat);
    if (P == nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "Kategori '" + toUpperStr(idKat) + "' tidak ditemukan!");
        return nullptr;
    }
    return P;
}

void handleTambahKategori(ListParent& Toko) {
    printParent(Toko);
    std::string idKat = ui::promptText("ID Kategori baru", "cth: K4");
    if (!isValidIdKategori(idKat)) {
        ui::renderStatus(ui::STATUS_ERROR, "Format ID Kategori harus 'K' diikuti angka (cth: K4)!");
        return;
    }
    if (findParent(Toko, idKat) != nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "ID Kategori '" + toUpperStr(idKat) + "' sudah terdaftar!");
        return;
    }
    std::string namaKat = ui::promptText("Nama Kategori", "cth: Bumbu Dapur");
    if (!isValidNama(namaKat)) {
        ui::renderStatus(ui::STATUS_ERROR, "Nama kategori harus berupa huruf (tidak boleh angka/kosong)!");
        return;
    }
    insertParent(Toko, createParent(idKat, namaKat));
    ui::renderStatus(ui::STATUS_SUCCESS, "Kategori '" + namaKat + "' (" + toUpperStr(idKat) + ") berhasil ditambahkan.");
}

void handleHapusKategori(ListParent& Toko) {
    adrParent P = promptSelectCategory(Toko, "ID Kategori yang akan dihapus", "cth: K1");
    if (P == nullptr) return;

    if (!ui::confirmAction("Yakin ingin menghapus kategori [" + P->id + "] " + P->nama + " beserta seluruh sayurnya?")) {
        ui::renderStatus(ui::STATUS_INFO, "Penghapusan dibatalkan.");
        return;
    }
    deleteParent(Toko, P->id);
}

void handleCariKategori(ListParent Toko) {
    std::string idKat = ui::promptText("ID Kategori yang dicari", "cth: K1");
    if (!isValidIdKategori(idKat)) {
        ui::renderStatus(ui::STATUS_ERROR, "Format ID Kategori harus 'K' diikuti angka (cth: K1)!");
        return;
    }
    adrParent P = findParent(Toko, idKat);
    if (P != nullptr) {
        ui::renderStatus(ui::STATUS_SUCCESS, "Kategori ditemukan: [" + P->id + "] " + P->nama);
        printChild(P);
    } else {
        ui::renderStatus(ui::STATUS_ERROR, "Kategori '" + toUpperStr(idKat) + "' tidak ditemukan!");
    }
}

void handleTambahSayur(ListParent& Toko) {
    adrParent P = promptSelectCategory(Toko, "ID Kategori tujuan", "cth: K1");
    if (P == nullptr) return;

    printChild(P);
    std::string idProd = ui::promptText("ID Sayur baru", "cth: S7");
    if (!isValidIdSayur(idProd)) {
        ui::renderStatus(ui::STATUS_ERROR, "Format ID Sayur harus 'S' diikuti angka (cth: S7)!");
        return;
    }
    if (findChild(P, idProd) != nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "ID Sayur '" + toUpperStr(idProd) + "' sudah ada di kategori ini!");
        return;
    }
    std::string namaProd = ui::promptText("Nama Sayur", "cth: Sawi Hijau");
    if (!isValidNama(namaProd)) {
        ui::renderStatus(ui::STATUS_ERROR, "Nama sayur harus berupa huruf (tidak boleh angka/kosong)!");
        return;
    }
    int harga = 0, stok = 0;
    if (!ui::promptInt("Harga Sayur (Rp)", harga, "cth: 6000") || harga <= 0) {
        ui::renderStatus(ui::STATUS_ERROR, "Harga harus berupa angka lebih dari 0!");
        return;
    }
    if (!ui::promptInt("Stok Awal", stok, "cth: 15") || stok < 0) {
        ui::renderStatus(ui::STATUS_ERROR, "Stok harus berupa angka minimal 0!");
        return;
    }
    insertChild(P, createChild(idProd, namaProd, harga, stok));
    ui::renderStatus(ui::STATUS_SUCCESS, "Sayur '" + namaProd + "' (" + toUpperStr(idProd) + ") berhasil ditambahkan ke " + P->nama + ".");
}

void handleHapusSayur(ListParent& Toko) {
    adrParent P = promptSelectCategory(Toko, "ID Kategori", "cth: K1");
    if (P == nullptr) return;

    printChild(P);
    if (P->firstChild == nullptr) return;

    std::string idProd = ui::promptText("ID Sayur yang akan dihapus", "cth: S1");
    if (!isValidIdSayur(idProd)) {
        ui::renderStatus(ui::STATUS_ERROR, "Format ID Sayur harus 'S' diikuti angka (cth: S1)!");
        return;
    }
    adrChild C = findChild(P, idProd);
    if (C == nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "Sayur '" + toUpperStr(idProd) + "' tidak ditemukan di kategori ini!");
        return;
    }
    if (!ui::confirmAction("Yakin ingin menghapus sayur [" + C->id + "] " + C->nama + "?")) {
        ui::renderStatus(ui::STATUS_INFO, "Penghapusan dibatalkan.");
        return;
    }
    deleteChild(P, C->id);
}

void handleCariSayur(ListParent Toko) {
    adrParent P = promptSelectCategory(Toko, "ID Kategori", "cth: K1");
    if (P == nullptr) return;

    std::string idProd = ui::promptText("ID Sayur yang dicari", "cth: S1");
    if (!isValidIdSayur(idProd)) {
        ui::renderStatus(ui::STATUS_ERROR, "Format ID Sayur harus 'S' diikuti angka (cth: S1)!");
        return;
    }
    adrChild C = findChild(P, idProd);
    if (C != nullptr) {
        std::vector<std::string> lines;
        lines.push_back(ui::dim("Kategori : ") + P->nama + " (" + P->id + ")");
        lines.push_back(ui::dim("ID Sayur : ") + ui::cyan(C->id));
        lines.push_back(ui::dim("Nama     : ") + ui::bold(C->nama));
        lines.push_back(ui::dim("Harga    : ") + ui::formatRupiah(C->harga));
        lines.push_back(ui::dim("Stok     : ") + std::to_string(C->stok) + " item");
        ui::renderCard("DETAIL SAYUR DITEMUKAN", lines, ui::STATUS_SUCCESS);
    } else {
        ui::renderStatus(ui::STATUS_ERROR, "Sayur '" + toUpperStr(idProd) + "' tidak ditemukan di kategori " + P->nama + "!");
    }
}

void handleLihatSayurKategori(ListParent Toko) {
    adrParent P = promptSelectCategory(Toko, "ID Kategori", "cth: K1");
    if (P == nullptr) return;
    printChild(P);
}

void handleBeliSayur(ListParent Toko) {
    adrParent P = promptSelectCategory(Toko, "ID Kategori", "cth: K1");
    if (P == nullptr) return;

    printChild(P);
    if (P->firstChild == nullptr) return;

    std::string idProd = ui::promptText("ID Sayur yang dibeli", "cth: S1");
    if (!isValidIdSayur(idProd)) {
        ui::renderStatus(ui::STATUS_ERROR, "Format ID Sayur harus 'S' diikuti angka (cth: S1)!");
        return;
    }
    int qty = 0;
    if (!ui::promptInt("Jumlah Beli", qty, "cth: 3") || qty <= 0) {
        ui::renderStatus(ui::STATUS_ERROR, "Jumlah beli harus berupa angka lebih dari 0!");
        return;
    }
    beliProduk(Toko, P->id, idProd, qty);
}

} // namespace

int main() {
    ui::initTerminal();

    ListParent Toko;
    createList(Toko);
    dataAwal(Toko);

    std::vector<ui::MenuItem> menuItems = buildMenuItems();
    int lastSelectedIdx = 0;
    int menu = -1;

    do {
        ui::DashboardStats stats = getDashboardStats(Toko);
        menu = ui::showInteractiveMenu(menuItems, stats, lastSelectedIdx);

        for (size_t i = 0; i < menuItems.size(); ++i) {
            if (menuItems[i].id == menu) {
                lastSelectedIdx = static_cast<int>(i);
                break;
            }
        }

        if (menu == 0) {
            ui::clearScreen();
            ui::renderHeader("Keluar");
            ui::renderStatus(ui::STATUS_SUCCESS, "Terima kasih telah menggunakan Toko Sayur Online!");
            std::cout << "\n";
            break;
        }

        ui::clearScreen();
        switch (menu) {
            case 1:
                ui::renderHeader("Semua Katalog");
                printAll(Toko);
                break;
            case 2:
                ui::renderHeader("Tambah Kategori");
                handleTambahKategori(Toko);
                break;
            case 3:
                ui::renderHeader("Hapus Kategori");
                handleHapusKategori(Toko);
                break;
            case 4:
                ui::renderHeader("Cari Kategori");
                handleCariKategori(Toko);
                break;
            case 5:
                ui::renderHeader("Daftar Kategori");
                printParent(Toko);
                break;
            case 6:
                ui::renderHeader("Tambah Sayur");
                handleTambahSayur(Toko);
                break;
            case 7:
                ui::renderHeader("Hapus Sayur");
                handleHapusSayur(Toko);
                break;
            case 8:
                ui::renderHeader("Cari Sayur");
                handleCariSayur(Toko);
                break;
            case 9:
                ui::renderHeader("Sayur per Kategori");
                handleLihatSayurKategori(Toko);
                break;
            case 10:
                ui::renderHeader("Beli Sayur");
                handleBeliSayur(Toko);
                break;
            case 11:
                ui::renderHeader("Laporan Total Aset");
                hitungAset(Toko);
                break;
            default:
                ui::renderHeader("Error");
                ui::renderStatus(ui::STATUS_ERROR, "Menu tidak tersedia! Pilih angka 0-11.");
                break;
        }

        ui::pauseScreen();
    } while (menu != 0);

    destroyList(Toko);
    return 0;
}
