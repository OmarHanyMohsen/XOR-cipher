# File Encryption & Decryption CLI Tool (XOR Cipher)

A fast, lightweight command-line tool written in C that encrypts and decrypts binary or plain text files using a custom secret key and bitwise XOR operation.

---

### 🚀 Features

- **Symmetric Encryption:** Uses the bitwise XOR operator (`^`) so the same key encrypts and decrypts files.
- **Binary Safe:** Handles any file format (`.txt`, `.bin`, images, or documents) using binary stream reading (`rb`/`wb`).
- **Memory Safe:** Implements bounds-checking key indexing to prevent memory leaks or overflows.

**best**