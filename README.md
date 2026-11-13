# XOR-cipher

![Language](https://img.shields.io/badge/language-C11-blue.svg)
![License](https://img.shields.io/badge/license-MIT-green.svg)

A lightweight command-line file encryption and decryption tool written in C using a repeating-key XOR cipher.

## Features

- **Repeating-Key XOR Encryption:** Cycles through multi-character passwords rather than a single static byte.
- **Binary-Safe File I/O:** Reads and writes in binary mode (`rb` / `wb`), preserving plain text, images, PDFs, and executables without newline or control-byte corruption.
- **Dual Interface:** Supports fast command-line arguments as well as interactive prompts when launched with no arguments.
- **Overwrite Protection:** Prevents accidentally wiping files when input and output paths match.

## How It Works

The bitwise XOR (`^`) operation is symmetric—applying the same key twice restores the original bytes:

- **Encrypt:** `Plaintext ^ Key = Ciphertext`
- **Decrypt:** `Ciphertext ^ Key = Plaintext`

## Build

Compile directly with GCC:
```bash
gcc -Wall -Wextra -std=c11 -O2 -o xor_cipher xor_cipher.c