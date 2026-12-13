# Sistem Toko Sayur Online (C++ TUI)

Aplikasi manajemen toko sayur berbasis terminal (Terminal User Interface / TUI) yang dibuat dengan C++ menggunakan struktur data **Multi-Linked List (Parent-Child)** untuk mengelola kategori dan produk sayur.

## Fitur Utama

- **Dashboard Interaktif**: Menampilkan ringkasan live jumlah kategori, jenis sayur, total stok, dan total valuasi aset.
- **Navigasi Keyboard-First**: Mendukung tombol panah `↑`/`↓` (atau `W`/`S`, `J`/`K`), `Enter` untuk memilih, shortcut cepat (`1`-`9`, `B` untuk Beli, `L` untuk Laporan Aset, `Q`/`0`/`Esc` untuk Keluar), serta fallback input angka pada mode non-TTY.
- **Manajemen Kategori (Parent)**: Tambah, cari, lihat daftar, dan hapus kategori (dengan konfirmasi `[y/N]`).
- **Manajemen Sayur (Child)**: Tambah, cari, lihat per kategori, dan hapus produk sayur dengan validasi ID (`K*` / `S*`), harga, dan stok.
- **Transaksi & Struk Pembelian**: Pembelian sayur dengan pengurangan stok otomatis dan tampilan kartu struk pembelian.
- **Laporan Total Aset**: Ringkasan total stok dan nilai aset toko dalam format Rupiah (`Rp`).

## Struktur Project

- `main.cpp` — Entry point aplikasi, alur menu interaktif, dan handler input pengguna.
- `toko.h` / `toko.cpp` — Definisi struktur data Multi-Linked List (`Kategori` & `Produk`), logika bisnis, validasi, dan tampilan tabel/kartu data.
- `ui.h` / `ui.cpp` — Modul TUI zero-dependency (deteksi UTF-8 & ANSI color, format Rupiah, komponen tabel/kartu, navigasi keyboard).
- `SistemTokoOnlinee.cbp` — File project Code::Blocks.

## Cara Menjalankan

### 1. Menggunakan g++ (Terminal / Command Prompt)

Pastikan compiler `g++` (MinGW di Windows atau GCC/Clang di Linux/macOS) sudah terpasang:

```bash
g++ -Wall -fexceptions main.cpp toko.cpp ui.cpp -o SistemTokoOnlinee
```

Lalu jalankan aplikasinya:

- **Windows (Command Prompt / PowerShell / Windows Terminal):**
  ```powershell
  .\SistemTokoOnlinee.exe
  ```
- **Linux / macOS:**
  ```bash
  ./SistemTokoOnlinee
  ```

### 2. Menggunakan Code::Blocks

1. Buka file `SistemTokoOnlinee.cbp` di **Code::Blocks**.
2. Klik **Build and Run** (`F9`).

## Contributors

- [@Salumita-A](https://github.com/Salumita-A)
- [@dwiwulanr](https://github.com/dwiwulanr)
- [@aisyahheriska-spec](https://github.com/aisyahheriska-spec)
- [@Khilma-A](https://github.com/Khilma-A)

