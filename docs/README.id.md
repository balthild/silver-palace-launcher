# Silver Palace Launcher untuk Mac (tidak resmi, eksperimental)

[English](../README.md) · [한국어](README.ko.md) · [日本語](README.ja.md) · [简体中文](README.zh-Hans.md) · [繁體中文](README.zh-Hant.md) · [ไทย](README.th.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [Русский](README.ru.md) · [Português (Brasil)](README.pt-BR.md) · **Bahasa Indonesia**

Pertanyaan dan masalah: gabung ke [komunitas Discord](https://discord.gg/y9mxJv2ctT).

Launcher untuk menjalankan Silver Palace versi PC di Mac dengan chip Apple menggunakan Wine dan D3DMetal (Apple GPTK).
Proyek tidak resmi dan tidak berafiliasi dengan Elementa Games, Apple, atau CodeWeavers. Segala risiko terhadap akun game Anda menjadi tanggung jawab Anda sendiri.

## Yang dibutuhkan

| | |
|---|---|
| Chip | Chip Apple (M1 atau lebih baru). Mac Intel tidak didukung |
| macOS | Disarankan 27. Game terbukti bisa dibuka di 26.6 atau yang lebih baru. Di macOS 26.2 jendela game tidak pernah muncul dan memorinya terus bertambah ([#6](https://github.com/SELCORE/silver-palace-launcher/issues/6)); Mac yang sama bisa membuka game setelah diperbarui ke macOS 27. 26.3 sampai 26.5 belum diuji. Launcher sendiri bisa dibuka mulai 14 Sonoma dan, di bawah 27, menyarankan pembaruan sekali sebelum main |
| Rosetta 2 | Wajib. Di Terminal: `softwareupdate --install-rosetta --agree-to-license` |
| Ruang disk | 115 GB untuk game (persyaratan resmi PC, sekitar 124 GB menurut hitungan macOS) dan sekitar 1 GB untuk Wine. Launcher memeriksa ruang kosong sebelum mengunduh game |
| Apple GPTK | Disarankan (lihat [D3DMetal](#d3dmetal-apple-gptk) di bawah) |

### Perkiraan spesifikasi Mac (estimasi)

Ini perkiraan, bukan batas yang sudah diuji. Angkanya mengikuti laporan di tabel [Kompatibilitas Mac](#kompatibilitas-mac-laporan-yang-masuk-sejauh-ini) di bawah, yang akan diisi angka di lapangan dan saat bertarung seiring laporan masuk. Game ini adalah game PC Windows yang berjalan lewat Wine dan Rosetta 2, jadi Mac perlu lebih longgar daripada spesifikasi Windows resmi (minimum GTX 1060 dan RAM 12 GB, disarankan RTX 3060 dan 16 GB).

| | Minimum (estimasi) | Rekomendasi (estimasi) | Diuji |
|---|---|---|---|
| Chip | M1 Pro, M2 Pro, M3, atau M4 | M3 Max, M4 Pro, M5 Pro atau lebih baru | M5 Pro (GPU 16 inti) |
| Memori | 16 GB (Mac 8 GB diperkirakan tidak lancar) | 24 GB atau lebih | |
| macOS | 26.6 | 27 atau lebih baru | 27 |
| Ruang kosong | 115 GB untuk game + sekitar 1 GB untuk Wine | Sama, plus ruang untuk patch | |
| Silver Wine | Ringan (unduhan sekitar 56 MB, sekitar 1 GB lebih hemat disk; tidak lebih cepat) | Standar | Keduanya |
| Pengaturan | Kualitas rendah, upscaler aktif, batas 30 FPS | Kualitas tinggi, DLSS (MetalFX), 60 FPS | Layar judul 3600x2338, kualitas tinggi: 60 FPS pada 60 Hz (GPU sekitar 12 ms per frame); 107-120 FPS pada 120 Hz dengan DLSS (MetalFX). Pada 60 FPS game memakai sekitar 2,2-2,8 GB memori dan 1,5-2,5 inti CPU |

### Kompatibilitas Mac (laporan yang masuk sejauh ini)

Hasil yang dilihat pemain dan pengembang di Mac mereka sendiri. Satu baris satu laporan; Mac yang tidak ada di tabel tetap mungkin bisa.

| Mac | Chip | Memori | macOS | Grafis | Hasil | Keterangan | Sumber |
|---|---|---|---|---|---|---|---|
| MacBook Pro (Mac17,9) | M5 Pro, 16-core GPU | 24 GB | 27.0.1 | DXMT | ✅ Bisa dimainkan | Main tanggal 14/12, diukur dengan Metal HUD (adegan tidak dicatat, frame mentok di 60): rata-rata 50-58 FPS; di sesi yang lebih panjang detik terburuk 10-36 FPS. Memori proses menurut Metal HUD paling tinggi sekitar 16 GB | pengembang |
| Mac17,2 | M5 | 16 GB | 27.2.1 | D3DMetal 4.0 beta 4 | ✅ Bisa dimainkan | Mac yang sama dengan baris 26.2, setelah macOS diperbarui. Halaman web dalam game (User Center) menutup game di DX11 sampai v0.3.32 | [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6), [#12](https://github.com/SELCORE/silver-palace-launcher/issues/12) |
| Mac mini | M6 (as reported) | 16 GB | 27.2 | D3DMetal 4.0 beta 4 | ✅ Bisa dimainkan | Layar 4K skala 1x: 3840x2160 dengan MetalFX sejak v0.3.21 | [#8](https://github.com/SELCORE/silver-palace-launcher/issues/8) |
| Mac16,9 | M4 Max | 64 GB | 27.2.1, 26.6.2 | DXMT, D3DMetal 3.0 | ⚠️ Bisa dimainkan, ada masalah | Jendela game muncul di keduanya. Login baru berhasil setelah browser default diganti dari Safari ke Chrome | [#7](https://github.com/SELCORE/silver-palace-launcher/issues/7) |
| MacBook Pro | M5 Max, 32-core GPU | — | 27.2.1 | D3DMetal 3.0 | ⚠️ Bisa dimainkan, ada masalah | 4K Sangat tinggi dengan DLSS Kualitas: GPU macet di adegan dialog setelah sekitar 15 menit. Aman dengan MetalFX mati serta kabut dan pencahayaan volumetrik di Sedang | Reddit |
| — | M4 Pro | — | 27.2.1 | D3DMetal, DX11 | ⚠️ Bisa dimainkan, ada masalah | Halaman login dalam game hitam di DX11. Aman dengan DirectX di Otomatis atau DX12 | Discord |
| Mac17,3 | M5 | 16 GB | 26.6.2 | DXMT | ✅ Bisa dimainkan | Pelapor sudah bermain dan bilang lancar | [#11](https://github.com/SELCORE/silver-palace-launcher/issues/11) |
| Mac17,2 | M5 | 16 GB | 26.2 | DXMT, D3DMetal | ❌ Jendela game tidak muncul | Memori naik sekitar 125 MB per detik dan jendela tidak pernah muncul, dengan kedua mesin | [#5](https://github.com/SELCORE/silver-palace-launcher/issues/5), [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6) |
| Mac16,6 | M4 Max | 36 GB | 15.5 | D3DMetal 3.0 | ❌ Jendela game tidak muncul | Memori naik sekitar 100 MB per detik sampai 27 GB dan jendela tidak muncul | [#9](https://github.com/SELCORE/silver-palace-launcher/issues/9) |

Belum ada laporan: macOS 26.3 sampai 26.5, Mac dengan 8 GB, chip M1 dan M2, serta FPS dan memori di lapangan dan saat bertarung. **Tambahkan Mac kamu:** nyalakan **Pengaturan > Grafis > Metal HUD**, main sebentar dengan game di depan, lalu pilih **Laporkan masalah > Berjalan: bagikan hasil Mac saya**. Laporan berisi Mac, macOS, dan pengaturanmu, serta memori, CPU, dan FPS tiap menit dari permainan terakhir (5 menit pertama setelah jendela muncul, biasanya layar judul dan login, dihitung terpisah). Tanpa Metal HUD hanya ada memori dan CPU.

## Instalasi

1. Unduh `SilverPalaceLauncher.dmg` dari [Releases](https://github.com/SELCORE/silver-palace-launcher/releases/latest).
2. Buka image disk, lalu seret **Silver Palace Launcher** ke folder **Aplikasi**.
3. Buka dari folder Aplikasi. Aplikasi ini belum dinotarisasi, jadi macOS memblokir pembukaan pertama: buka **Pengaturan Sistem > Privasi & Keamanan**, lalu klik **Tetap Buka** sekali.

## Memulai

Saat pertama kali dibuka, launcher akan menanyakan bahasa. Anda bisa memilih dari 12 bahasa yang didukung game dan menggantinya nanti di **Pengaturan > Launcher**.

Tombol besar di kanan bawah menunjukkan langkah berikutnya. Cukup tekan sesuai urutan.

1. **Siapkan**: mengunduh Wine yang dibuat untuk Silver Palace (Silver Wine) dan membuat lingkungan Windows.
2. **Unduh**: mengunduh penginstal PC dari [situs resmi](https://silverpalace.elementagames.com), menjalankannya di Wine untuk memasang launcher resmi, lalu langsung lanjut ke langkah 3. Ikuti sendiri langkah-langkah di jendela penginstal, termasuk menyetujui ketentuan.
3. **Unduh game**: launcher resmi mengunduh game (sekitar 42 GB) di latar belakang dengan jendela tersembunyi. Progresnya tampil di kartu sebelah kiri.
4. **Main**: launcher resmi yang tersembunyi menjalankan game. Game hanya bisa berjalan jika dijalankan oleh launcher resmi, jadi launcher ini menekan tombol mulai milik launcher resmi untuk Anda. Login akun dilakukan di dalam game.

Pembaruan game juga dilakukan oleh launcher resmi di latar belakang. Untuk melihat layarnya, tekan **Tampilkan launcher**.

## D3DMetal (Apple GPTK)

Silver Palace adalah game Unreal Engine 5, jadi mesin grafis bawaannya adalah D3DMetal yang mendukung DirectX 12. D3DMetal tidak boleh didistribusikan ulang, jadi Anda perlu mengunduhnya sendiri: di [developer.apple.com](https://developer.apple.com/download/all/?q=Evaluation%20environment%20for%20Windows%20games), unduh "Evaluation environment for Windows games" dengan akun Apple Anda lalu impor di **Pengaturan > Grafis**. Tanpa itu, game berjalan dalam mode DirectX 11 dengan DXMT.

## Pengaturan (⌘,)

- **Game**: game dan launcher resmi yang terpasang, pemeriksaan folder game, DirectX (otomatis/DX11/DX12), argumen game
- **Wine**: Wine yang sedang dipakai, winecfg, terminal Wine, drive C
- **Grafis**: D3DMetal/DXMT, MetalFX, impor D3DMetal, Retina, Metal HUD, Mode Game macOS
- **Launcher**: bahasa, tindakan setelah game selesai, ikon di bar menu dan pintasan, waktu bermain, latar belakang, pembaruan
- **Lanjutan**: input, pemecahan masalah, anti-cheat, folder data, pembersihan, pencopotan

**Kompatibilitas tpshell** di **Lanjutan > Anti-cheat** mati pada instalasi baru (sejak 0.3.27; pengaturan yang sudah ada tidak berubah). Fitur ini memberi shell pelindung Tencent pengganti untuk dua fungsi ntdll; jika anti-cheat menganggapnya sebagai perusakan, akun bisa diblokir.

## Fitur praktis

- **Ikon di bar menu**: status dan waktu bermain hari ini, Main, tangkapan layar, paksa keluar, laporkan masalah
- **Pintasan**: ⌘⇧9 menangkap jendela game (disimpan di Gambar > Silver Palace), ⌃⌥⌘G memaksa keluar game, launcher resmi, dan Wine
- **Saat bermain**: jendela launcher turun ke Dock dan muncul lagi saat game selesai (bisa diubah)
- **Waktu bermain**: hari ini, 7 hari terakhir, dan total. Hanya disimpan di Mac ini
- **Deteksi macet**: memberi tahu jika jendela game tidak merespons lebih dari 30 detik, dan jika Anda mau, menutup game setelah satu menit lagi
- **Penjaga memori**: sampai jendela game muncul, launcher menjumlahkan memori semua proses Wine yang dijalankannya (game, launcher resmi, layanan Wine), dihitung seperti di Monitor Aktivitas. Jika melewati 70% memori Mac (40% saat tekanan memori kritis) dan game masih belum punya jendela, launcher menjeda game, menyimpan laporan memori untuk laporan masalah, lalu menutup game sebelum macOS mulai menjeda aplikasi. Game yang sudah menampilkan jendelanya tidak pernah ditutup karena pemakaian memorinya
- **Log diagnostik dan pemeriksaan grafis**: jika jendela game tidak pernah muncul, aktifkan Pengaturan > Lanjutan > Log diagnostik lalu tekan Main sekali. Launcher mencatat apa yang dilakukan Wine dan mesin grafis (galat, fitur yang belum ada, DLL yang dimuat, exception) dalam log yang ukurannya dibatasi. Setiap laporan masalah juga menjalankan pemeriksaan grafis singkat tanpa game (apakah jam GPU menjawab, apa yang dilaporkan mesin grafis) dan diawali ringkasan baris-baris terpenting, agar tetap ada saat laporan dipendekkan untuk tautan GitHub. File game tidak disentuh.
- **Laporkan masalah**: membuat laporan berbahasa Inggris dengan data pribadi disembunyikan untuk dikirim sebagai issue GitHub. Deskripsinya boleh ditulis dalam bahasa Indonesia
- **Perbaikan input teks**: mencegah teks Korea, Jepang, dan Tionghoa yang diketik di game terpecah
- **Penyimpanan**: memindahkan folder data (Wine, lingkungan Windows, game) ke SSD eksternal, membersihkan, atau mencopot pemasangan

## Pembaruan launcher

Saat dibuka, launcher memeriksa versi baru; jika ada, launcher menampilkan perubahannya lalu memperbarui diri. File yang diunduh diperiksa checksum dan tanda tangannya, dan versi sebelumnya disimpan sehingga bisa dikembalikan di **Pengaturan > Launcher**.

## Jika ada masalah

- Jika layar game hitam atau tampak macet, klik jendela game untuk membawanya ke depan. Saat tertutup jendela lain, game berhenti menggambar.
- Jika masih bermasalah, kirim laporan lewat **Pengaturan > Lanjutan > Laporkan masalah…**
- Detail teknis (baris perintah, build, runtime Wine) ada di [README bahasa Inggris](../README.md).
