# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture adalah plugin OBS Studio gratis untuk Windows. Seret untuk memilih area layar: plugin mendeteksi jendela sasaran secara otomatis dan mengikuti area itu ketika jendela dipindahkan. Jika jendela hilang, plugin tidak otomatis beralih ke tangkapan desktop.

**Diuji oleh pengembang pada Windows 10 64-bit dan OBS Studio 32.0.4. Versi lain belum diverifikasi. **

## Fitur

Deteksi jendela otomatis, pelacakan gerakan dan penghapusan pilihan. Tangkapan serta gambar siaga yang terlalu besar diperkecil sesuai rasio agar muat di kanvas dasar OBS, tanpa memperbesar konten kecil.

## Pemasangan (Windows 64-bit)

Tutup OBS sepenuhnya. Unduh `Region_Capture_Manual_v1.0.0.zip` dari Releases, ekstrak lalu salin folder `obs-region-capture` ke `C:\ProgramData\obs-studio\plugins\`. Pastikan `bin\64bit\obs-region-capture.dll` dan 15 berkas `.ini` dalam `data\locale` ada, lalu buka kembali OBS. Jika tersedia, gunakan juga penginstal `Region_Capture_Setup_v1.0.0.exe`.

## Penggunaan

Tambahkan Region Capture pada Sumber OBS, buka Properti, lalu klik “Seret pada layar untuk memilih area”. Seret untuk memilih area dan konfirmasi dengan tanda centang hijau. Gunakan Esc, klik kanan, atau tombol batal untuk membatalkan. “Hapus pilihan area tangkapan” menghapus sasaran dan koordinat potong.

## Gambar siaga

Pilih berkas PNG/JPEG lokal. Gambar tampil sebelum memilih, setelah pilihan dihapus atau saat jendela sasaran ditutup. Saat diminimalkan atau terjadi gangguan sementara, keluaran transparan. Atur ukuran dan posisi di OBS; keduanya disimpan terpisah dari tangkapan. Menghapus pengaturan tidak menghapus berkas.

## Batasan

Tidak ada mode tangkapan sebagian desktop. Sumber tangkapan layar OBS yang lain tetap dapat menampilkan desktop. Perubahan judul jendela, minimisasi, dan beberapa game bisa menghentikan tangkapan. Area potong tidak berubah secara proporsional saat ukuran jendela diubah. Uji dengan rekaman lokal sebelum siaran langsung.

## Lisensi

Gratis dan bersumber terbuka, disertai kode sumber yang sesuai serta teks lisensi GNU GPL versi 2. Bukan produk resmi atau dukungan OBS Project maupun XSplit. Peninjauan terjemahan sangat dihargai.


## Dukung pengembangan

Semua fitur Region Capture tetap gratis, baik Anda berdonasi maupun tidak. Jika ingin mendukung pengembangan, lihat [dukungan sukarela](../SUPPORT.md). Donasi tidak membuka fitur tambahan atau memberikan dukungan prioritas.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
