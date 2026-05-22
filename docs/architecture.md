# Arsitektur MinerProject

Diagram modul:
Stratum Client ──► C Core ──► Assembly Mining ──► Target Check
│ ▲
└───────────────── Submit Solution ─┘

- **Stratum Client**: koneksi TCP, parsing JSON, update header & target  
- **C Core**: loop utama, thread management, submit hasil  
- **Assembly Mining**: implementasi SHA‑256 & loop nonce  
- **Wallet**: key management, signing header sebelum submit  
