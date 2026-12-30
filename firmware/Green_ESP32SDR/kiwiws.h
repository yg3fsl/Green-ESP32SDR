#pragma once
// Klien WebSocket minimal (tanpa TLS) untuk KiwiSDR.
// Versi class: bisa beberapa koneksi sekaligus (audio SND + waterfall W/F).
#include <Arduino.h>
#include <WiFi.h>

typedef void (*KwsMsgCb)(uint8_t opcode, const uint8_t* data, size_t len);   // opcode 1 = teks, 2 = biner

class Kws {
public:
  static const size_t RX_MAX = 4096;        // pesan lengkap maksimum (paket SND / baris W/F ~1 kB)

  // Buka TCP + handshake HTTP (memblokir s.d. ~9 dtk). true = tersambung; bila gagal 'err' berisi alasannya.
  bool open(const char* host, uint16_t port, const char* path, KwsMsgCb cb, char* err, size_t errCap);
  // Panggil sesering mungkin. false = koneksi berakhir (alasan di closeReason()).
  bool poll();
  bool sendText(const char* s);
  void close();                             // tutup bersih dari sisi ESP32
  bool isOpen() const { return opened; }
  const char* closeReason() const { return reason; }
  uint32_t connectMs = 0, handshakeMs = 0;  // durasi pembukaan terakhir (kira-kira ping)

private:
  WiFiClient cl;
  bool      opened = false;
  KwsMsgCb  onMsg = nullptr;
  char      reason[96] = "";
  enum { S_HDR, S_EXT, S_BODY };
  uint8_t  state = S_HDR;
  uint8_t  hdr[2], ext[12];
  uint8_t  hdrHave = 0, extNeed = 0, extHave = 0;
  uint8_t  fOp = 0, fFin = 0, fMasked = 0, mkey[4];
  uint32_t fLen = 0, fGot = 0;
  bool     fDiscard = false;
  uint8_t  rx[RX_MAX];
  size_t   rxLen = 0;
  uint8_t  msgOp = 0;
  bool     msgDrop = false;
  uint8_t  ctl[128];
  uint32_t nFrames = 0;

  void setReason(const char* fmt, ...) __attribute__((format(printf, 2, 3)));
  void resetParser();
  void hardClose();
  bool sendFrame(uint8_t op, const uint8_t* p, size_t n);
  void deliver();
  void frameDone();
  void beginBody();
};

// ---- API lama untuk koneksi audio (dipakai kiwi.cpp) ----
extern Kws kwsSnd;
inline bool kwsOpen(const char* h, uint16_t p, const char* path, KwsMsgCb cb, char* e, size_t c) { return kwsSnd.open(h, p, path, cb, e, c); }
inline bool kwsPoll()                    { return kwsSnd.poll(); }
inline bool kwsSendText(const char* s)   { return kwsSnd.sendText(s); }
inline void kwsClose()                   { kwsSnd.close(); }
inline bool kwsIsOpen()                  { return kwsSnd.isOpen(); }
inline const char* kwsCloseReason()      { return kwsSnd.closeReason(); }
#define kwsConnectMs   (kwsSnd.connectMs)
#define kwsHandshakeMs (kwsSnd.handshakeMs)
