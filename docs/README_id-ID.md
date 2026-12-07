# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture adalah plugin OBS Studio gratis untuk Windows. Seret untuk memilih area layar: plugin mendeteksi jendela sasaran secara otomatis dan mengikuti area itu ketika jendela dipindahkan. Jika jendela hilang, plugin tidak otomatis beralih ke tangkapan desktop.

**Diuji oleh pengembang pada Windows 10 64-bit dan OBS Studio 32.0.4. Versi lain belum diverifikasi. **

## Fitur

Deteksi jendela otomatis, pelacakan gerakan dan penghapusan pilihan. Tangkapan serta gambar siaga yang terlalu besar diperkecil sesuai rasio agar muat di kanvas dasar OBS, tanpa memperbesar konten kecil.

## Pemasangan (Windows 64-bit)

Tutup OBS sepenuhnya. Unduh `Region_Capture_Manual_v1.0.0.zip` dari Releases, ekstrak lalu salin folder `obs-region-capture` ke `C:\ProgramData\obs-studio\plugins\`. Pastikan `bin\64bit\obs-region-capture.dll` dan 15 berkas `.ini` dalam `data\locale` ada, lalu buka kembali OBS. Jika tersedia, gunakan juga penginstal `Region_Capture_Setup_v1.0.0.exe`.

**Persyaratan:** OBS Studio 32 atau lebih baru (64-bit). Versi OBS yang lebih lama tidak dapat memuat plugin ini.

**SmartScreen:** Pemasang dan DLL tidak ditandatangani secara digital, sehingga Windows SmartScreen mungkin menampilkan peringatan. Unduh hanya dari GitHub Releases resmi dan bandingkan nilai SHA256 di `SHA256SUMS.txt`.

**Mencopot pemasangan:** Versi pemasang: tutup OBS, lalu copot "Region Capture (OBS Plugin)" di Pengaturan > Aplikasi Windows. Versi ZIP manual: tutup OBS, lalu hapus folder `C:\ProgramData\obs-studio\plugins\obs-region-capture`. Hanya folder Region Capture yang dihapus; OBS, plugin lain, dan koleksi adegan tidak terpengaruh.

## Penggunaan

Tambahkan Region Capture pada Sumber OBS, buka Properti, lalu klik “Seret pada layar untuk memilih area”. Seret untuk memilih area dan konfirmasi dengan tanda centang hijau. Gunakan Esc, klik kanan, atau tombol batal untuk membatalkan. “Hapus pilihan area tangkapan” menghapus sasaran dan koordinat potong.

## Gambar siaga

Pilih berkas PNG/JPEG lokal. Gambar tampil sebelum memilih, setelah pilihan dihapus, selama jendela sasaran diminimalkan, atau saat jendela itu ditutup. Saat terjadi gangguan sementara, keluaran transparan. Atur ukuran dan posisi di OBS; keduanya disimpan terpisah dari tangkapan. Menghapus pengaturan tidak menghapus berkas.

## Batasan

Tidak ada mode tangkapan sebagian desktop. Sumber tangkapan layar OBS yang lain tetap dapat menampilkan desktop. Perubahan judul jendela, minimisasi, dan beberapa game bisa menghentikan tangkapan. Area potong tidak berubah secara proporsional saat ukuran jendela diubah. Uji dengan rekaman lokal sebelum siaran langsung.

- **Setelah dimulai ulang:** Jika hanya OBS yang dimulai ulang dan jendela target tetap terbuka, penangkapan berlanjut. Setelah aplikasi target atau Windows dimulai ulang, penangkapan tidak dipulihkan otomatis (gambar siaga atau transparan); pilih ulang wilayahnya. Jendela lain tidak akan pernah ditampilkan sebagai gantinya.
- **Jendela dengan judul sama:** OBS mencari jendela berdasarkan judul, kelas, dan file eksekusi, bukan berdasarkan pengenal unik. Jika ada jendela lain dengan judul yang persis sama, pemilihan ditolak atau keluaran tetap transparan hingga hanya tersisa satu jendela. Selama disembunyikan, peringatan beserta petunjuk muncul di bagian atas properti sumber.
- Jendela tersembunyi, misalnya di desktop virtual lain, tidak dapat dipilih.
- **Metode tangkap:** Jika game atau jendela lain tampak hitam, atur Metode tangkap ke **WGC** di properti sumber. Otomatis sudah memakai WGC untuk browser (Chrome, Edge, Firefox) dan Office. Pada beberapa versi Windows, bingkai kuning dapat muncul di sekitar jendela yang ditangkap saat memakai WGC (perilaku Windows). Jika sumber tangkapan jendela/game yang sudah ada dipakai ulang, metode sumber itu yang digunakan.
- **Audio tidak ditangkap.** Tambahkan sumber audio OBS secara terpisah (misalnya Tangkap Audio Aplikasi).
- **Tangkap kursor** juga mengubah pengaturan kursor pada sumber tangkapan game/jendela yang sudah ada dan dipakai ulang oleh Region Capture; perubahan tetap ada setelah Region Capture dihapus.
- Wilayah tidak dapat dipilih jika persegi panjang yang mencakup semua monitor melebihi 40 juta piksel.

## Lisensi

Gratis dan bersumber terbuka, disertai kode sumber yang sesuai serta teks lisensi GNU GPL versi 2. Bukan produk resmi atau dukungan OBS Project. Peninjauan terjemahan sangat dihargai.

Copyright (C) 2026 ninniku4410. Dilisensikan di bawah GNU GPL versi 2 atau (sesuai pilihan Anda) versi yang lebih baru, tanpa jaminan apa pun. Semua paket menyertakan kode sumber lengkap yang bersesuaian, termasuk skrip build dan pengemasan serta skrip pemasang (`installer.iss`). Komponen pihak ketiga hanya libobs dari OBS Studio (GPL-2.0-or-later) dan runtime Microsoft Visual C++; pemasang dibuat dengan Inno Setup.


## Dukung pengembangan

Semua fitur Region Capture tetap gratis, baik Anda berdonasi maupun tidak. Jika ingin mendukung pengembangan, lihat [dukungan sukarela](../SUPPORT.md). Donasi tidak membuka fitur tambahan atau memberikan dukungan prioritas.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
