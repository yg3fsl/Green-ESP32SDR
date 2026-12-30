#pragma once
// Green ESP32SDR - waterfall sempit dari KiwiSDR (koneksi W/F terpisah, berjalan di task sendiri)
#include <Arduino.h>

#define WF_W     160        // lebar waterfall (piksel layar)
#define WF_ROWS  34         // tinggi riwayat (baris)

// Riwayat waterfall: nilai 0..63 (indeks warna). Baris terbaru di wfHead, yang lebih lama wfHead-1, dst.
extern uint8_t           wfBuf[WF_ROWS][WF_W];
extern volatile uint16_t wfHead;
extern volatile uint32_t wfLines;      // jumlah baris yang diterima (untuk menggambar ulang layar)
extern volatile float    wfSpanKhz;    // rentang frekuensi selebar layar (kHz)

void wfInit();                         // jalankan task waterfall (core 0). Hanya untuk build TFT.
