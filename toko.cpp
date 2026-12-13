#include "toko.h"
#include <cctype>

string toUpperStr(string s) {
    for (size_t i = 0; i < s.length(); i++) {
        s[i] = toupper(static_cast<unsigned char>(s[i]));
    }
    return s;
}

bool isValidIdKategori(string id) {
    if (id.length() < 2) return false;
    if (toupper(static_cast<unsigned char>(id[0])) != 'K') return false;
    for (size_t i = 1; i < id.length(); i++) {
        if (!isdigit(static_cast<unsigned char>(id[i]))) return false;
    }
    return true;
}

bool isValidIdSayur(string id) {
    if (id.length() < 2) return false;
    if (toupper(static_cast<unsigned char>(id[0])) != 'S') return false;
    for (size_t i = 1; i < id.length(); i++) {
        if (!isdigit(static_cast<unsigned char>(id[i]))) return false;
    }
    return true;
}

bool isValidNama(string nama) {
    bool adaHuruf = false;
    for (size_t i = 0; i < nama.length(); i++) {
        unsigned char c = static_cast<unsigned char>(nama[i]);
        if (isalpha(c)) {
            adaHuruf = true;
        } else if (c != ' ') {
            return false;
        }
    }
    return adaHuruf;
}

// ================= PARENT (KATEGORI) =================

void createList(ListParent &L) {
    L.first = nullptr;
}

adrParent createParent(string id, string nama) {
    adrParent P = new Kategori;
    P->id = toUpperStr(id);
    P->nama = nama;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

adrParent findParent(ListParent L, string id) {
    string target = toUpperStr(id);
    adrParent P = L.first;
    while (P != nullptr) {
        if (P->id == target) return P;
        P = P->next;
    }
    return nullptr;
}

void insertParent(ListParent &L, adrParent P) {
    if (!isValidIdKategori(P->id)) {
        ui::renderStatus(ui::STATUS_ERROR, "Format ID Kategori harus 'K' diikuti angka (cth: K4)!");
        delete P;
        return;
    }
    if (!isValidNama(P->nama)) {
        ui::renderStatus(ui::STATUS_ERROR, "Nama kategori hanya boleh berisi huruf dan spasi!");
        delete P;
        return;
    }
    if (findParent(L, P->id) != nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "ID Kategori '" + P->id + "' sudah ada!");
        delete P;
        return;
    }
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrParent Q = L.first;
        while (Q->next != nullptr) Q = Q->next;
        Q->next = P;
    }
}

void deleteParent(ListParent &L, string id) {
    if (L.first == nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "Daftar kategori masih kosong!");
        return;
    }
    string target = toUpperStr(id);
    adrParent P = L.first, prev = nullptr;
    while (P != nullptr && P->id != target) {
        prev = P;
        P = P->next;
    }
    if (P == nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "Kategori '" + target + "' tidak ditemukan!");
        return;
    }

    adrChild C = P->firstChild;
    while (C != nullptr) {
        adrChild hapus = C;
        C = C->next;
        delete hapus;
    }

    if (prev == nullptr) L.first = P->next;
    else prev->next = P->next;

    ui::renderStatus(ui::STATUS_SUCCESS, "Kategori '" + P->nama + "' beserta daftar sayurnya berhasil dihapus.");
    delete P;
}

void printParent(ListParent L) {
    adrParent P = L.first;
    if (P == nullptr) {
        ui::renderStatus(ui::STATUS_INFO, "Kategori kosong.");
        return;
    }

    ui::renderSectionTitle("DAFTAR KATEGORI SAYUR");
    std::cout << "\n  "
              << ui::dim(ui::padRight("ID", 6))
              << ui::dim(ui::padRight("Nama Kategori", 26))
              << ui::dim(ui::padLeft("Jenis", 8))
              << ui::dim(ui::padLeft("Total Stok", 12)) << "\n";
    ui::renderDivider(54);

    while (P != nullptr) {
        int jenis = 0;
        int stokKat = 0;
        adrChild C = P->firstChild;
        while (C != nullptr) {
            ++jenis;
            stokKat += C->stok;
            C = C->next;
        }
        std::cout << "  "
                  << ui::cyan(ui::bold(ui::padRight(P->id, 6)))
                  << ui::padRight(P->nama, 26)
                  << ui::padLeft(std::to_string(jenis), 8)
                  << ui::padLeft(std::to_string(stokKat), 12) << "\n";
        P = P->next;
    }
}

adrChild createChild(string id, string nama, int harga, int stok) {
    adrChild C = new Produk;
    C->id = toUpperStr(id);
    C->nama = nama;
    C->harga = harga;
    C->stok = stok;
    C->next = nullptr;
    return C;
}

adrChild findChild(adrParent P, string id) {
    if (P == nullptr) return nullptr;
    string target = toUpperStr(id);
    adrChild C = P->firstChild;
    while (C != nullptr) {
        if (C->id == target) return C;
        C = C->next;
    }
    return nullptr;
}

void insertChild(adrParent P, adrChild C) {
    if (P == nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "Kategori tujuan tidak ditemukan!");
        delete C;
        return;
    }
    if (!isValidIdSayur(C->id)) {
        ui::renderStatus(ui::STATUS_ERROR, "Format ID Sayur harus 'S' diikuti angka (cth: S7)!");
        delete C;
        return;
    }
    if (!isValidNama(C->nama)) {
        ui::renderStatus(ui::STATUS_ERROR, "Nama sayur hanya boleh berisi huruf dan spasi!");
        delete C;
        return;
    }
    if (findChild(P, C->id) != nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "ID Sayur '" + C->id + "' sudah ada di kategori ini!");
        delete C;
        return;
    }
    if (C->harga <= 0 || C->stok < 0) {
        ui::renderStatus(ui::STATUS_ERROR, "Harga harus > 0 dan stok tidak boleh negatif!");
        delete C;
        return;
    }
    if (P->firstChild == nullptr) {
        P->firstChild = C;
    } else {
        adrChild Q = P->firstChild;
        while (Q->next != nullptr) Q = Q->next;
        Q->next = C;
    }
}

void deleteChild(adrParent P, string id) {
    if (P == nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "Kategori tidak ditemukan!");
        return;
    }
    if (P->firstChild == nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "Daftar sayur pada kategori ini kosong!");
        return;
    }
    string target = toUpperStr(id);
    adrChild C = P->firstChild, prev = nullptr;
    while (C != nullptr && C->id != target) {
        prev = C;
        C = C->next;
    }
    if (C == nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "Sayur '" + target + "' tidak ditemukan!");
        return;
    }

    if (prev == nullptr) P->firstChild = C->next;
    else prev->next = C->next;

    ui::renderStatus(ui::STATUS_SUCCESS, "Sayur '" + C->nama + "' berhasil dihapus.");
    delete C;
}

void printChild(adrParent P) {
    if (P == nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "Kategori tidak ditemukan!");
        return;
    }
    std::cout << "\n  " << ui::cyan(ui::bold("[" + P->id + "]")) << " " << ui::bold(P->nama) << "\n";
    adrChild C = P->firstChild;
    if (C == nullptr) {
        std::cout << "  " << ui::dim("  (Belum ada sayur pada kategori ini)") << "\n";
        return;
    }

    std::cout << "  "
              << ui::dim(ui::padRight("ID", 6))
              << ui::dim(ui::padRight("Nama Sayur", 20))
              << ui::dim(ui::padLeft("Harga", 14))
              << ui::dim(ui::padLeft("Stok", 10))
              << "   "
              << ui::dim("Status") << "\n";
    ui::renderDivider(64);

    while (C != nullptr) {
        std::string statusBadge;
        if (C->stok == 0) {
            statusBadge = ui::red(ui::supportsUtf8() ? "\xE2\x9C\x97 Habis" : "[Habis]");
        } else if (C->stok <= 5) {
            statusBadge = ui::yellow("! Menipis");
        } else {
            statusBadge = ui::green(ui::supportsUtf8() ? "\xE2\x97\x8F Aman" : "* Aman");
        }

        std::cout << "  "
                  << ui::cyan(ui::padRight(C->id, 6))
                  << ui::padRight(C->nama, 20)
                  << ui::padLeft(ui::formatRupiah(C->harga), 14)
                  << ui::padLeft(std::to_string(C->stok), 10)
                  << "   "
                  << statusBadge << "\n";
        C = C->next;
    }
}

void printAll(ListParent L) {
    ui::renderSectionTitle("KATALOG TOKO SAYUR ONLINE");
    adrParent P = L.first;
    if (P == nullptr) {
        ui::renderStatus(ui::STATUS_INFO, "Data toko kosong.");
        return;
    }
    while (P != nullptr) {
        printChild(P);
        P = P->next;
    }
}

void beliProduk(ListParent L, string idKat, string idProd, int qty) {
    adrParent P = findParent(L, idKat);
    if (P == nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "Kategori '" + toUpperStr(idKat) + "' tidak ditemukan!");
        return;
    }
    adrChild C = findChild(P, idProd);
    if (C == nullptr) {
        ui::renderStatus(ui::STATUS_ERROR, "Sayur '" + toUpperStr(idProd) + "' tidak ditemukan di kategori " + P->nama + "!");
    } else if (qty <= 0) {
        ui::renderStatus(ui::STATUS_ERROR, "Jumlah beli minimal 1!");
    } else if (C->stok < qty) {
        ui::renderStatus(ui::STATUS_ERROR, "Stok tidak mencukupi (Sisa stok: " + std::to_string(C->stok) + ")!");
    } else {
        C->stok -= qty;
        long long total = static_cast<long long>(C->harga) * qty;
        std::vector<std::string> lines;
        lines.push_back(ui::dim("Kategori   : ") + P->nama + " (" + P->id + ")");
        lines.push_back(ui::dim("Produk     : ") + ui::bold(C->nama) + " (" + C->id + ")");
        lines.push_back(ui::dim("Harga      : ") + ui::formatRupiah(C->harga) + " x " + std::to_string(qty));
        lines.push_back(ui::dim("Total Bayar: ") + ui::green(ui::bold(ui::formatRupiah(total))));
        lines.push_back(ui::dim("Sisa Stok  : ") + std::to_string(C->stok) + " item");
        ui::renderCard("STRUK PEMBELIAN", lines, ui::STATUS_SUCCESS);
    }
}

void hitungAset(ListParent L) {
    ui::DashboardStats stats = getDashboardStats(L);
    std::vector<std::string> lines;
    lines.push_back(ui::dim("Total Kategori   : ") + ui::bold(std::to_string(stats.totalKategori)));
    lines.push_back(ui::dim("Total Jenis Sayur: ") + ui::bold(std::to_string(stats.totalProduk)));
    lines.push_back(ui::dim("Total Stok Sayur : ") + ui::bold(std::to_string(stats.totalStok)) + " item");
    lines.push_back(ui::dim("Total Nilai Aset : ") + ui::green(ui::bold(ui::formatRupiah(stats.totalAset))));
    ui::renderCard("RINGKASAN ASET TOKO SAYUR", lines, ui::STATUS_INFO);
}

ui::DashboardStats getDashboardStats(ListParent L) {
    ui::DashboardStats stats = {0, 0, 0, 0};
    adrParent P = L.first;
    while (P != nullptr) {
        ++stats.totalKategori;
        adrChild C = P->firstChild;
        while (C != nullptr) {
            ++stats.totalProduk;
            stats.totalStok += C->stok;
            stats.totalAset += static_cast<long long>(C->harga) * C->stok;
            C = C->next;
        }
        P = P->next;
    }
    return stats;
}

void destroyList(ListParent &L) {
    adrParent P = L.first;
    while (P != nullptr) {
        adrChild C = P->firstChild;
        while (C != nullptr) {
            adrChild nextC = C->next;
            delete C;
            C = nextC;
        }
        adrParent nextP = P->next;
        delete P;
        P = nextP;
    }
    L.first = nullptr;
}

void dataAwal(ListParent &L) {
    adrParent k1 = createParent("K1", "Sayur Daun");
    adrParent k2 = createParent("K2", "Sayur Umbi");
    adrParent k3 = createParent("K3", "Sayur Buah");

    insertParent(L, k1);
    insertParent(L, k2);
    insertParent(L, k3);

    insertChild(k1, createChild("S1", "Bayam", 5000, 20));
    insertChild(k1, createChild("S2", "Kangkung", 4000, 25));
    insertChild(k2, createChild("S3", "Wortel", 8000, 15));
    insertChild(k2, createChild("S4", "Kentang", 12000, 10));
    insertChild(k3, createChild("S5", "Tomat", 6000, 18));
    insertChild(k3, createChild("S6", "Terong", 7000, 12));
}
