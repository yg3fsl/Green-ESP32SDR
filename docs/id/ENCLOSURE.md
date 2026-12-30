# Enclosure — Versi 2 (TFT 1,8")

🇬🇧 [English version](../en/ENCLOSURE.md) · [← Kembali ke README](../../README.id.md)

![Render enclosure](../images/enclosure_render.png)

Kotak kecil cetak 3D untuk modul TFT 1,8" + EC11 dan ESP32-DevKitC 38 pin: **88 × 52 × 50 mm** (knob menambah 14 mm di depan). Tiga bagian cetak, semuanya bisa dicetak **tanpa support**, sekitar **60 g** filamen.

## File

| File | Kegunaan |
|---|---|
| [`enclosure/Green_ESP32SDR_enclosure_print.3mf`](../../enclosure/Green_ESP32SDR_enclosure_print.3mf) | Ketiga bagian sudah tertata di bed lengkap dengan pengaturan cetaknya. Buka di PrusaSlicer, Bambu Studio, atau OrcaSlicer. |
| [`enclosure/stl/`](../../enclosure/stl/) | Satu STL per bagian, sudah diputar ke sisi yang menempel di bed. |
| [`enclosure/step/`](../../enclosure/step/) | File STEP untuk diedit di Fusion 360, FreeCAD, Onshape, dan lainnya, plus rakitan lengkap dengan modulnya. |

| Bagian | STL | Sisi di bed |
|---|---|---|
| Cangkang (depan, atas, bawah, samping) | `Green_ESP32SDR_shell.stl` | muka depan di bawah |
| Pelat belakang (menahan ESP32) | `Green_ESP32SDR_back_plate.stl` | muka luar di bawah |
| Tutup tombol K0 | `Green_ESP32SDR_k0_button_cap.stl` | flens di bawah |

## Pengaturan cetak

- PLA atau PETG, nozzle 0,4 mm, layer 0,2 mm
- Cangkang: 3 dinding, infill 20 %. Pelat belakang: 3 dinding, 25 %. Tutup tombol: 3 dinding, 100 %.
- Tanpa support, tidak perlu brim. Tepi depan punya chamfer 1 mm untuk mencegah elephant's foot.

## Baut dan perlengkapan

- 4 × sekrup tap M3 × 8, kepala bulat (modul layar ke tiang panel depan)
- 4 × sekrup tap M3 × 8, kepala benam (dinding samping ke tiang pelat belakang)
- 4 × karet kaki 12 × 3,5 mm
- Opsional: jack panel 3,5 mm PJ-392 (ulir M6) dan modul DAC PCM5102A

## Perakitan

1. **Tutup K0:** dari dalam, masukkan tutup oranye ke lubangnya di panel depan. Flensnya tetap di dalam.
2. **Modul layar:** masukkan ke cangkang dari belakang: layar ke jendela, bushing encoder ke lubang bulat, switch K0 tepat di belakang tutupnya. Kencangkan dengan 4 sekrup M3 × 8 kepala bulat ke tiangnya. Jangan terlalu keras: tiangnya plastik.
3. **ESP32:** selipkan papan ke dua rel di pelat belakang dari sisi kanan, komponen menghadap ke depan (menjauhi pelat), soket USB di ujung kanan, sampai mentok di penahan kiri.
4. **Wiring:** ikuti [wiring TFT](BUILD_TFT18.md). Jarak antara pin ESP32 dan pelat belakang hanya sekitar 9 mm, jadi **solder kabel langsung ke pin ESP32**: konektor Dupont terlalu tinggi untuk kotak ini. Di sisi modul layar masih cukup ruang untuk konektor Dupont.
5. **Audio:** kotak ini tidak punya kisi speaker. Pakai DAC **PCM5102A**: tempelkan di sisi kiri dalam dengan selotip dua sisi dan sambungkan pad L / G / R-nya ke jack PJ-392 di lubang pelat belakang. Jika memakai MAX98357A, sambungkan jack itu hanya ke speaker pasif, dan jauhkan kedua kontak jack dari GND.
6. **Tutup:** dorong pelat belakang ke bukaan belakang (tiang sudut di dalam), lalu kencangkan dengan 4 sekrup M3 × 8 kepala benam lewat lubang samping.
7. Tempel 4 karet kaki di bawah kotak. Kabel USB masuk dari sisi kanan.

## Periksa ukuran ini sebelum mencetak

Model dibuat dari gambar ukuran modul (PCB 79 × 43 mm, lubang baut 73 × 38 mm) dan tinggi komponen yang umum. Ukur modul Anda dan ubah file STEP bila perlu:

| Ukuran di model | Nilai |
|---|---|
| Jarak lubang baut modul | 73 × 38 mm |
| Tinggi badan EC11 di atas PCB | 6,5 mm |
| Tinggi layar (backlight + kaca) di atas PCB | 4 mm |
| Tinggi switch K0 di atas PCB | 5 mm |
| Papan ESP32-DevKitC | 54,4 × 27,9 mm |

Enclosure ini dirancang untuk ESP32-DevKitC 38 pin. Papan DevKit V1 30 pin lebih pendek dan bisa longgar di relnya.
