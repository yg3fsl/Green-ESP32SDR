#pragma once

// apMode = true : membuat WiFi "ESP32SDR-Setup" (portal captive) untuk mengatur jaringan.
// apMode = false: radio sudah tersambung ke WiFi Anda; halaman tersedia di IP-nya dan di esp32sdr.local
void webStart(bool apMode);
void webLoop();    // panggil di loop()
