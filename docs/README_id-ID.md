# Region Capture · v1.0.1

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture adalah plugin OBS Studio gratis untuk Windows. Seret untuk memilih area layar: plugin mendeteksi jendela sasaran secara otomatis dan mengikuti area itu ketika jendela dipindahkan. Jika jendela hilang, plugin tidak otomatis beralih ke tangkapan desktop.

**Diuji oleh pengembang pada Windows 10 64-bit dan OBS Studio 32.0.4. Versi lain belum diverifikasi. **

## Fitur

Deteksi jendela otomatis, pelacakan gerakan dan penghapusan pilihan. Tangkapan serta gambar siaga yang terlalu besar diperkecil sesuai rasio agar muat di kanvas dasar OBS, tanpa memperbesar konten kecil.

## Pemasangan (Windows 64-bit)

Tutup OBS sepenuhnya. Unduh `Region_Capture_Manual_v1.0.1.zip` dari Releases, ekstrak lalu salin folder `obs-region-capture` ke `C:\ProgramData\obs-studio\plugins\`. Pastikan `bin\64bit\obs-region-capture.dll` dan 15 berkas `.ini` dalam `data\locale` ada, lalu buka kembali OBS. Jika tersedia, gunakan juga penginstal `Region_Capture_Setup_v1.0.1.exe`.

Saat memperbarui hasil build lokal, ganti DLL dan seluruh 15 berkas bahasa di `obs-region-capture\data\locale\` dengan berkas dari paket sumber yang sama. Jika hanya DLL yang disalin, terjemahan kontrol baru tidak tersedia. Skrip `Install-Windows.ps1` yang disertakan memasang keduanya.

**Persyaratan:** OBS Studio 32 atau lebih baru (64-bit). Versi OBS yang lebih lama tidak dapat memuat plugin ini.

**SmartScreen:** Pemasang dan DLL tidak ditandatangani secara digital, sehingga Windows SmartScreen mungkin menampilkan peringatan. Unduh hanya dari GitHub Releases resmi dan bandingkan nilai SHA256 di `SHA256SUMS.txt`.

**Mencopot pemasangan:** Versi pemasang: tutup OBS, lalu copot "Region Capture (OBS Plugin)" di Pengaturan > Aplikasi Windows. Versi ZIP manual: tutup OBS, lalu hapus folder `C:\ProgramData\obs-studio\plugins\obs-region-capture`. Hanya folder Region Capture yang dihapus; OBS, plugin lain, dan koleksi adegan tidak terpengaruh.

## Penggunaan

Tambahkan Region Capture ke Sumber OBS dan buka Properti. Klik **Seret pada layar untuk memilih area**, lalu seret persegi panjang pada jendela target. Selesaikan pemilihan dengan centang hijau ✓ atau Enter; batalkan dengan tombol batal, ×, klik kanan, atau Esc.

**Terapkan area tangkapan segera** menentukan kapan pilihan diterapkan.

- **Nonaktif (bawaan):** ✓ kembali ke Properti. Periksa area baru pada pratinjau bagian atas dan klik **OK** di jendela itu untuk menerapkan. Batal, Esc, atau menutup Properti membuang calon area yang belum diterapkan.
- **Aktif:** ✓ segera menerapkan area dan menutup Properti melalui tindakan OK standar OBS.

Opsi disimpan per sumber. Properti Region Capture menggunakan latar abu-abu arang, judul, dan bingkai pratinjau; sumber lain tetap memakai tema OBS. Sebelum diterapkan, calon area hanya ditampilkan di Properti, bukan di keluaran sumber. Tidak ada jendela konfirmasi terpisah.

Saat memeriksa, koordinat calon area ditampilkan di atas pratinjau; bidang angka pemotongan disembunyikan dan tombol pengaturan bawaan dinonaktifkan. Seret lagi untuk mengganti calon area. Metode tangkapan, kursor, dan gambar siaga dapat diubah seperti biasa dan tercermin pada pratinjau. **Batal** membuang calon area dan memulihkan pengaturan saat Properti dibuka. **Hapus pilihan area tangkapan** membuang calon area dan mereset target serta koordinat, tetapi mempertahankan gambar siaga. Di luar pemeriksaan, bidang angka berlaku langsung.

## Gambar siaga

Pilih berkas PNG/JPEG lokal. Gambar tampil sebelum memilih, setelah pilihan dihapus, saat jendela asli diminimalkan atau ditutup, atau ketika judul atau kelasnya berubah (misalnya setelah tab browser dipisahkan). Saat terjadi gangguan sementara, keluaran transparan. Atur ukuran dan posisi di OBS; keduanya disimpan terpisah dari tangkapan. Menghapus pengaturan tidak menghapus berkas.

## Batasan

Tidak ada mode tangkapan sebagian desktop. Sumber tangkapan layar OBS yang lain tetap dapat menampilkan desktop. Perubahan judul jendela, minimisasi, dan beberapa game bisa menghentikan tangkapan. Area potong tidak berubah secara proporsional saat ukuran jendela diubah. Uji dengan rekaman lokal sebelum siaran langsung.

- **Setelah dimulai ulang:** Jika hanya OBS yang dimulai ulang dan jendela target tetap terbuka, penangkapan berlanjut. Setelah aplikasi target atau Windows dimulai ulang, penangkapan tidak dipulihkan otomatis (gambar siaga atau transparan); pilih ulang wilayahnya. Jendela lain tidak akan pernah ditampilkan sebagai gantinya.
- **Jendela dengan judul sama:** OBS mencari jendela berdasarkan judul, kelas, dan file eksekusi, bukan berdasarkan pengenal unik. Jika ada jendela lain dengan judul yang persis sama, pemilihan ditolak atau keluaran tetap transparan hingga hanya tersisa satu jendela. Selama disembunyikan, peringatan beserta petunjuk muncul di bagian atas properti sumber.
- Jendela tersembunyi, misalnya di desktop virtual lain, tidak dapat dipilih.
- **Metode tangkap:** Otomatis mengutamakan WGC jika tersedia di OBS; jika tidak, pemilihan otomatis OBS tetap digunakan (biasanya BitBlt). Layar hitam tidak selalu dapat terdeteksi sebagai kegagalan. Jika bermasalah, pilih BitBlt atau WGC secara manual. Beberapa versi Windows menampilkan bingkai kuning saat WGC digunakan. Sumber tangkapan jendela/game yang sudah ada tetap menggunakan pengaturannya sendiri.
- **Audio tidak ditangkap.** Tambahkan sumber audio OBS secara terpisah (misalnya Tangkap Audio Aplikasi).
- **Tangkap kursor** juga mengubah pengaturan kursor pada sumber tangkapan game/jendela yang sudah ada dan dipakai ulang oleh Region Capture; perubahan tetap ada setelah Region Capture dihapus.
- Wilayah tidak dapat dipilih jika persegi panjang yang mencakup semua monitor melebihi 40 juta piksel.

## Lisensi

Gratis dan bersumber terbuka, disertai kode sumber yang sesuai serta teks lisensi GNU GPL versi 2. Bukan produk resmi atau dukungan OBS Project. Peninjauan terjemahan sangat dihargai.

Copyright (C) 2026 ninniku4410. Dilisensikan di bawah GNU GPL versi 2 atau (sesuai pilihan Anda) versi yang lebih baru, tanpa jaminan apa pun. Semua paket menyertakan kode sumber lengkap yang bersesuaian, termasuk skrip build dan pengemasan serta skrip pemasang (`installer.iss`). Komponen pihak ketiga hanya libobs dari OBS Studio (GPL-2.0-or-later), Qt 6 yang disertakan OBS dan runtime Microsoft Visual C++; pemasang dibuat dengan Inno Setup.


## Dukung pengembangan

Semua fitur Region Capture tetap gratis, baik Anda berdonasi maupun tidak. Jika ingin mendukung pengembangan, lihat [dukungan sukarela](../SUPPORT.md). Donasi tidak membuka fitur tambahan atau memberikan dukungan prioritas.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
