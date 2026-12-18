# Silver Palace Launcher untuk Mac: FAQ

[English](FAQ.en.md) · [한국어](FAQ.ko.md) · [日本語](FAQ.ja.md) · [简体中文](FAQ.zh-Hans.md) · [繁體中文](FAQ.zh-Hant.md) · [ไทย](FAQ.th.md) · [Français](FAQ.fr.md) · [Deutsch](FAQ.de.md) · [Español](FAQ.es.md) · [Русский](FAQ.ru.md) · [Português (Brasil)](FAQ.pt-BR.md) · **Bahasa Indonesia**

Masalah umum dan cara mengatasinya. Jika tidak ada yang membantu, kirim laporan dari launcher atau tanya di [Discord](https://discord.gg/y9mxJv2ctT).

## Pemasangan dan unduhan

### 1. macOS memblokir aplikasi saat pertama kali dibuka

Buka dari folder Aplikasi. Aplikasi ini belum dinotarisasi, jadi macOS memblokir pembukaan pertama: buka **Pengaturan Sistem > Privasi & Keamanan**, lalu klik **Tetap Buka** sekali.

### 2. Unduhan macet di “Memeriksa file instalasi resmi”, atau bilang tidak dapat terhubung ke alamat file instalasi resmi

Dari beberapa jaringan, server resmi tidak menjawab. Sejak 0.3.34 launcher menunggu paling lama 45 detik per percobaan, lalu mengunduh file instalasi langsung dari jaringan unduhan resmi (CDN), jadi perbarui launcher dulu. Kalau masih gagal, unduh sendiri file instalasi PC dari situs resmi lalu pilih dengan **Pengaturan > Game > Game terpasang > Pasang dari file instalasi…**.

### 3. Muncul “Unduhan macet” padahal launcher resmi menampilkan “Memasang” (misalnya berhenti di 44,1 GB)

Unduhan sudah selesai dan launcher resmi sedang memeriksa dan mengekstrak file. Pada tahap ini folder unduhan tidak bertambah, sehingga versi lama salah mengira unduhan macet. Sejak 0.3.33 yang muncul adalah “Mengekstrak file game”. Jangan tekan Lanjutkan; tunggu sampai selesai. Mengekstrak juga butuh ruang disk, jadi sisakan ruang kosong yang cukup.

### 4. Saat memasang ke disk eksternal, file instalasi menampilkan `Storage available: -1B`

Ini terjadi kalau data launcher sudah dipindah ke disk eksternal dan folder pemasangan berupa jalur `Z:\Volumes\…`. Sudah diperbaiki di Silver Wine sp12 (launcher 0.3.30): pastikan di **Pengaturan > Wine** bahwa runtime-nya sp12 atau lebih baru. Biarkan folder pemasangan bawaan `C:\Program Files\SilverPalaceLauncherGlobal`: folder ini disimpan di disk yang berisi data launcher, jadi tetap berada di disk eksternal.

### 5. Game sudah terpasang, tapi launcher minta mengunduh lagi (sekitar 123 GB)

Launcher kehilangan lokasi game. Sejak 0.3.29 launcher mencari lagi setiap 30 detik selama terbuka. Untuk mencari sekarang juga, tekan **Pengaturan > Game > Game terpasang > Cari lagi**. Kalau masih tidak ketemu, kirim laporan sebelum mengunduh ulang. ([#11](https://github.com/SELCORE/silver-palace-launcher/issues/11))

## Membuka game

### 6. Menekan Main tidak terjadi apa-apa, dan Tampilkan launcher menampilkan “no Qt platform plugin could be initialized”

Saat mesin grafis diganti ke D3DMetal, d3d9.dll yang dibutuhkan jendela launcher resmi ikut terhapus. Sudah diperbaiki di 0.3.29: setelah memperbarui, file itu kembali sendiri saat Anda menekan Main. Kalau masih terjadi, tekan **Pengaturan > Lanjutan > Pemecahan masalah > Perbaiki Launcher**.

### 7. Jendela game tidak pernah muncul dan memori terus bertambah

Terjadi di macOS 26.2 dan yang lebih lama (15 juga). Setelah macOS diperbarui ke 27, game bisa terbuka.

### 8. Layar game hitam atau tampak macet

Klik jendela game untuk membawanya ke depan. Saat tertutup jendela lain, game berhenti menggambar.

### 9. Membuka User Center memunculkan “fatal error” lalu game tertutup

Halaman web di dalam game (User Center, jendela login) digambar oleh browser bawaan yang tidak bisa memakai GPU di Wine. Sejak 0.3.32 launcher membuat game menggambar halaman ini tanpa GPU (`r.CEFGPUAcceleration=0` di Engine.ini) sebelum setiap mulai. Perbarui launcher. ([#12](https://github.com/SELCORE/silver-palace-launcher/issues/12))

## Login

### 10. Login berakhir dengan "Autentikasi gagal"

Login game terbuka di browser default. Dengan Safari sebagai default login gagal; setelah browser lain seperti Chrome dijadikan default, berhasil.

### 11. Jendela login di dalam game hitam

Terjadi dengan DX11. Ubah Pengaturan > Game > DirectX ke Otomatis atau DX12.

### 12. Login gagal dengan error -21001, atau halaman login terus memuat

Game tidak bisa terhubung ke server konfigurasi atau server login-nya. Pemain Windows juga mengalaminya, jadi ini masalah jaringan, bukan launcher atau Wine. Cek apakah `login.elementagames.com` terbuka di browser, lalu coba jaringan lain (hotspot ponsel) atau VPN ke Singapura atau Jepang. Pemain yang gagal lewat Wi-Fi berhasil login memakai hotspot ponsel.

## Gambar dan grafis

### 13. Tampilan game pudar, terlalu terang dan keabu-abuan

Ini bisa terjadi jika output HDR game menyala. Mulai 0.3.31, launcher mematikan HDR setiap kali memulai game. Tutup game lalu mulai lagi dari launcher. Jika masih pudar, ganti mesin ke D3DMetal di Pengaturan > Grafis.

### 14. Bintik hitam atau lubang pada pohon, rambut, pilar, dan objek lain

Ini masalah yang sudah diketahui pada engine DXMT. Di **Pengaturan > Grafis**, ubah Engine grafis > Engine menjadi **D3DMetal** (bawaan), lalu buka game lagi. Detail: [#10](https://github.com/SELCORE/silver-palace-launcher/issues/10)

### 15. Di monitor 4K game dirender di 8K

Matikan "Resolusi Retina" di Pengaturan > Grafis. Sejak 0.3.21 fitur ini mati sendiri saat skala layar macOS 1x.

### 16. Dengan MetalFX (DLSS) menyala, game macet lalu tertutup di adegan dialog

Ini dilaporkan sebagai GPU timeout dengan pengaturan berat seperti 4K Sangat Tinggi. Matikan MetalFX di Pengaturan > Grafis, pilih TSR atau FSR sebagai anti-aliasing di game, dan turunkan kualitas kabut dan pencahayaan volumetrik ke Sedang.

## Kontroler dan chat

### 17. Kontroler tidak terdeteksi, atau petunjuk tombol terus berganti antara kontroler dan keyboard

Periksa di Pengaturan > Wine bahwa runtime-nya sp11 atau lebih baru, lalu sambungkan ulang kontroler. Jika masih terjadi, kirim laporan.

### 18. Pakai DualSense tapi yang muncul tombol Xbox (Y A X)

Pilih PlayStation di Pengaturan > Lanjutan > Kontroler > Ikon tombol. Berlaku saat game ditutup.

### 19. Di chat, huruf Korea baru muncul setelah menekan Spasi

Masih diperbaiki. Tekan Spasi sekali sebelum Enter agar huruf terakhir ikut masuk.

## Performa

### 20. Memori kurang dari 16 GB, dan game patah-patah atau tertutup

Game merekomendasikan 16 GB atau lebih. Tutup aplikasi lain saat bermain, dan coba Spesifikasi rendah di Pengaturan > Wine.

## Masih belum beres?

- Kirim laporan lewat **Pengaturan > Lanjutan > Laporkan masalah…**. Boleh ditulis dalam bahasa Indonesia.
- Tanya di [komunitas Discord](https://discord.gg/y9mxJv2ctT).
- Masalah yang sudah diketahui dan laporan lain: [GitHub Issues](https://github.com/SELCORE/silver-palace-launcher/issues)
