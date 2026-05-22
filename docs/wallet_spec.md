# Wallet Specification

- **Private Key**: 32 bytes random (read dari /dev/urandom)  
- **Public Key**: secp256k1 compressed (33 bytes)  
- **Address**:  
  1. SHA‑256(pub) → 32 bytes  
  2. RIPEMD‑160(hasil) → 20 bytes  
  3. Prepend version 0x00 → 21 bytes  
  4. Double SHA‑256 → ambil 4 byte checksum  
  5. Concatenate & Base58Check encode → string  

- **Signing**:  
  - Input: data (header)  
  - Hash: SHA‑256(data)  
  - ECDSA sign di secp256k1  
  - Output: 64‑byte compact signature