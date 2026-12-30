# Panduan pemakaian

🇬🇧 [English version](../en/USER_GUIDE.md) · [← Kembali ke README](../../README.id.md)

## Cara kerja

Green ESP32SDR tidak menerima sinyal radio sendiri. Alat ini adalah **IP SDR monitor**: ia masuk ke penerima KiwiSDR di internet (atau di jaringan lokal Anda) dengan cara yang sama seperti browser, lewat WebSocket di port 8073, meminta audio pada frekuensi dan mode yang Anda pilih, lalu memutarnya. Versi TFT juga meminta data waterfall dari KiwiSDR yang sama. Bagi KiwiSDR, alat ini dihitung sebagai satu pendengar.

Daftar KiwiSDR publik ada di **http://rx.linkfanel.net** dan **http://kiwisdr.com/public/**. Hormati batas waktu dan jumlah kanal yang ditetapkan tiap pemilik.

## Booting pertama (setup WiFi)

1. Jika belum ada WiFi tersimpan, radio masuk **MODE SETUP** dan membuka hotspot **`ESP32SDR-Setup`** (password **`esp32sdr`**).
2. Sambung dari HP atau laptop lalu buka **`192.168.4.1`** (kebanyakan HP membukanya sendiri).
3. **Pindai** menampilkan jaringan di sekitar beserta kekuatan sinyalnya. Pilih jaringan Anda, isi password, tekan **Sambungkan**.
4. Radio menguji koneksi. Jika berhasil, disimpan lalu restart. Jika gagal, penyebabnya ditampilkan: password salah, jaringan tidak ditemukan, tidak mendapat IP dari router, dan seterusnya.
5. Setelah restart, layar menampilkan alamat web beberapa detik: IP dan **`esp32sdr.local`**.

Untuk masuk mode setup lagi nanti: **tahan tombol encoder saat menyalakan**.

## Menambah server KiwiSDR

Di halaman web, kartu **Server KiwiSDR**: isi host atau IP (misalnya `kiwi.contoh.com`), port (biasanya `8073`), nama tampilan (opsional), dan password jika penerimanya memakai password. Maksimal 10 server tersimpan. **Pakai** menyambung ke server tersebut, **Hapus** menghapusnya. Server juga bisa dipilih dari knob (lihat di bawah).

Hanya alamat KiwiSDR `ws://` yang bisa dipakai (tanpa TLS / `https`).

## Kontrol

| Gerakan | Fungsi |
|---|---|
| Putar knob | Mengubah fungsi aktif (bawaan: frekuensi) |
| Klik knob | Fungsi berikutnya: **Frekuensi → Step → Mode → Volume → Band → Server → Frekuensi** |
| Klik saat di Server | Menyambung ke server yang dipilih |
| Tekan lama (0,6 dtk) | Kembali ke tuning frekuensi (di Server: batal) |
| Tekan sangat lama (2 dtk) | Menampilkan alamat web |
| **Klik K0** (versi TFT) | **Band berikutnya** |
| **Tahan K0 0,7 dtk** (versi TFT) | **Mute / unmute** (kotak volume menjadi merah "MUTE") |

Setelah 6 detik tidak menyentuh knob, fungsi kembali ke tuning frekuensi.

- **Step:** 10 Hz, 100 Hz, 1 kHz, 5 kHz, 10 kHz
- **Mode:** LSB, USB, AM, CW, FM (NBFM)
- **Band:** 160 m, 80 m, 40 m, WWV 10 MHz, 30 m, 20 m, 17 m, 15 m, 12 m, 11 m AM (27.185), 11 m USB (27.555), 10 m

## Layar

**Versi 1 (OLED):** baris atas berisi mode, step, dan volume (yang aktif disorot) serta sinyal WiFi; frekuensi dengan angka besar; skala S-meter S1…S9 / +20…+60 dengan bar dan peak hold; baris bawah berisi nilai S, nama server, dan dBm. Saat Band atau Server aktif, baris bawah berubah menjadi pemilih ◂ ▸.

**Versi 2 (TFT):** bilah atas berisi RX, mode, step, volume, status waterfall, status Kiwi, dan sinyal WiFi; dial 7-segmen dengan band, nilai S, dan dBm di kanan; S-meter dengan zona +dB merah; waterfall; bilah bawah berisi nama server dan jam UTC. Dua tata letak, dipilih dari web:

- **Dengan waterfall** (bawaan)
- **Full (dial besar)**: dial besar, S-meter tebal, dan nilai S / dBm besar, tanpa waterfall

Dua tema untuk layar dan halaman web: **Oranye** (fosfor oranye, bawaan) dan **Hijau** (fosfor hijau).

## Waterfall (versi TFT)

- Diambil lewat koneksi kedua ke KiwiSDR yang sama (`/kiwi/<id>/W/F`), dengan ID yang sama seperti audio, jadi tetap dihitung satu pendengar.
- **Lebar** (dari web): ±3,6 kHz (bawaan), ±7, ±15, ±30, ±60 sampai ±117 kHz (kira-kira satu band 40 m penuh). Skala kHz menyesuaikan otomatis. Tampilan lebar tidak menambah beban RAM atau WiFi: Kiwi selalu mengirim 1024 titik per baris, yang berubah hanya kHz per piksel.
- **Kecepatan** (dari web): Lambat / Sedang / **Cepat** (bawaan) / Maks. Makin cepat makin lancar, tetapi datanya makin besar (Maks ≈ 23 baris/detik, ±24 KB/s). Turunkan jika audio putus-putus.
- **Warna** standar SDR di kedua tema: biru tua = derau → biru / cyan = lemah → hijau / kuning = sedang → oranye / merah = kuat → putih = sangat kuat.
- Garis titik di tengah = frekuensi tala, bilah di atasnya = passband mode.
- **WF tidak tersedia:** KiwiSDR menolak atau tidak mengirim data waterfall (dibatasi pemiliknya, atau firmware KiwiSDR lama). Audio tetap jalan.
- **WF dijeda:** audio putus 3 kali dalam 60 detik, jadi waterfall berhenti 2 menit supaya audio diprioritaskan.

## Halaman web

Buka IP di layar atau **`http://esp32sdr.local`** dari browser di jaringan yang sama.

![Halaman web di komputer](../images/web_desktop.png)

| Kartu | Fungsi |
|---|---|
| **Kontrol Radio** | Frekuensi, S-meter, − / + / **Tala**, mode, step, volume, band. Scroll mouse atau tombol panah untuk tuning. |
| **Audio & Buffer** | Isi buffer, audio putus, buffer minimum, buffer otomatis, ADPCM. |
| **Tampilan** | Tema, tata letak TFT, waterfall on/off, kecepatan dan lebar, kecerahan, mute, **Kalibrasi layar**. |
| **Server KiwiSDR** | Pakai, hapus, dan tambah server. |
| **Jaringan WiFi** | Status, penyebab gagal terakhir, pindai dan sambung. |
| **Diagnostik** | Penyebab audio putus, restart. |

## Mengatasi masalah

| Gejala | Yang dilakukan |
|---|---|
| **WIFI GAGAL** di layar | Penyebabnya tampil di bawahnya. Periksa password, pakai jaringan 2,4 GHz (ESP32 tidak mendukung 5 GHz). |
| "Menyambung Kiwi…" lama sekali | KiwiSDR mungkin penuh, offline, atau dibatasi. Pilih server lain. |
| Audio putus-putus | Pilih KiwiSDR yang lebih dekat, turunkan kecepatan waterfall, atau nyalakan **Buffer otomatis**. |
| Tidak ada suara tetapi S-meter bergerak | Volume, mute (tahan K0), wiring audio. |
| Frekuensi bergerak terbalik | Tukar kabel A dan B encoder. |
| Warna atau arah TFT salah | Lihat [kalibrasi layar](BUILD_TFT18.md#4-booting-pertama-dan-kalibrasi-layar). |

Serial monitor 115200 baud menampilkan pesan log (`[wf]` untuk waterfall).

## Catatan protokol

- Audio: `/kiwi/<id>/SND`. Waterfall: `/kiwi/<id>/W/F` (header 16 byte + 1024 bin, dBm = nilai − 255).
- Login: `SET auth t=kiwi p=<password>` (`#` = tanpa password).
