#pragma once
#include "state.h"

void kiwiConnect();        // (re)conecta al servidor actual de cfg; vale tambien para cambiar de servidor
void kiwiDisconnect();     // corta la conexion
void kiwiLoop();           // llamar en loop()
void kiwiRequestTune();    // marca que hay que enviar modo/frecuencia (con limite de ritmo)

// Dipakai klien waterfall: ID sesi koneksi audio (agar Kiwi memasangkan SND + W/F) dan password ter-encode.
uint32_t kiwiSessionId();
void     kiwiAuthPass(char* out, size_t cap);
