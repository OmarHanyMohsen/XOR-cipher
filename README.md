# XOR-cipher

![Language](https://img.shields.io/badge/language-C11-blue.svg)
![License](https://img.shields.io/badge/license-MIT-green.svg)

#### Video Demo: <URL HERE>

#### Description:

**XOR-cipher** is a lightweight, cross-platform command-line file encryption and decryption utility written in C11. Unlike basic textbook cipher exercises that only shift printable ASCII characters in memory, XOR-cipher operates directly on raw binary streams using a repeating multi-character key, allowing users to encrypt and restore any file type—including plain text documents, images, PDFs, archives, and compiled executables—without newline translation or null-byte truncation.

---

### Features

- **Repeating-Key XOR Encryption:** Cycles continuously across every byte of a multi-character user password rather than relying on a single static byte key.
- **Binary-Safe File I/O:** Opens both source and destination files in explicit binary mode (`rb` and `wb`), preserving every byte of arbitrary binary formats intact.
- **Dual Execution Modes:** Supports fast, scriptable command-line arguments (`argc == 4`) for automated workflows as well as a guided interactive prompt mode (`argc == 1`) when launched without arguments.
- **Path & Input Validation:** Rejects empty encryption keys, malformed argument counts, and identical input/output file paths to prevent accidentally truncating or overwriting the source file before its contents are read.
- **Zero External Dependencies:** Built purely with the C11 standard library (`stdio.h`, `stdlib.h`, `string.h`, `stdbool.h`), making it trivial to compile on Linux, Windows, and macOS.

---

### How It Works

The bitwise exclusive-OR (`^`) operation compares corresponding bits of two operands and evaluates to `1` only when the bits differ. Because XOR is both associative and its own inverse (`(A ^ B) ^ B == A`), the exact same transformation handles both encryption and decryption when supplied with the same password:

- **Encrypt:** `Plaintext Byte ^ Key[i % key_len] = Ciphertext Byte`
- **Decrypt:** `Ciphertext Byte ^ Key[i % key_len] = Plaintext Byte`

During processing, the program tracks a persistent key index across buffer reads so that multi-chunk or byte-by-byte stream processing stays synchronized with the password length from the first byte of the file to `EOF`.

---

### Project Structure & File Breakdown

- **`xor_cipher.c`:** Contains the complete C11 implementation of the utility, organized into modular helper responsibilities:
  - **Argument & Interactive Input Handling (`main`):** Inspects `argc` to determine whether the user passed `<input_file> <output_file> <key>` directly via CLI flags or launched the executable without arguments. In interactive mode, inputs are read safely with `fgets` and stripped of trailing newline characters (`\r` and `\n`) so carriage returns are never inadvertently treated as part of the encryption key or file path.
  - **Safety & Pre-Flight Checks:** Validates that the password length is greater than zero and compares the normalized input and output paths (`strcmp`) before opening `wb` on the destination file, preventing data loss from self-overwriting.
  - **Stream Processing (`processe`):** Opens the source file in `rb` mode and the destination file in `wb` mode, applies the repeating-key XOR transformation across the stream while maintaining key alignment, verifies clean file closure, and returns a boolean status indicator so `main` can report success or clean up gracefully on I/O errors.
- **`Makefile`:** Automates compilation using `gcc` with strict warning flags (`-Wall -Wextra -std=c11 -O2`) and provides a `clean` target to remove compiled build artifacts.
- **`README.md`:** Documents the project architecture, cryptographic model, build steps, and usage instructions.
- **`LICENSE`:** Releases the project under the permissive MIT License.

---

### Design Decisions & Trade-Offs

1. **Disallowing In-Place Overwrites:** Opening the same path simultaneously in `rb` and `wb` mode immediately truncates the file to zero bytes in C before any data is read. Rather than silently corrupting user files or buffering entire multi-gigabyte files into RAM, XOR-cipher explicitly blocks matching input and output paths and requires a distinct destination path.
2. **Symmetric Single-Command Design:** Because XOR encryption and decryption are mathematically identical operations, separating them into two flags (`-e` and `-d`) would add unnecessary CLI friction without changing the underlying logic. Keeping a single unified workflow simplifies both interactive prompts and shell scripting.
3. **Security Scope Disclaimer:** A repeating-key XOR cipher is vulnerable to Kasiski examination and frequency analysis when the key length is much shorter than the file size. This tool is built for educational purposes, lightweight obfuscation, and demonstrating low-level binary file handling in C rather than high-security cryptographic storage.

---

### Build & Usage

#### Compile with `make` or `gcc`
```bash
# Using Make (Linux / macOS / Git Bash)
make

# Or compile directly with GCC
gcc -Wall -Wextra -std=c11 -O2 -o xor_cipher xor_cipher.c
