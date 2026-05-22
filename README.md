# MinerProject

Proyek ini adalah simulator penambangan Proof‑of‑Work (PoW) berbasis SHA‑256 dalam Assembly (x86‑64 Linux) yang terintegrasi dengan pool Stratum dan modul wallet.

## Fitur
- Implementasi SHA‑256 murni di Assembly  
- Loop penambangan di Assembly dengan optimasi  
- Klien Stratum (JSON‑RPC over TCP) di C  
- Modul Wallet (keygen, address Base58Check, ECDSA signing) di C  
- Makefile & skrip otomatisasi build/run  
- Unit tests untuk SHA‑256 dan wallet  
- Dokumentasi arsitektur, protokol Stratum, dan spesifikasi wallet

## Cara Build & Run
```bash
# Build semua komponen
./scripts/build.sh

# Jalankan miner (ganti pool dan file wallet sesuai)
./scripts/run.sh --server pool.example.com:3333 --wallet wallet.dat
