# Recover — JPEG Recovery from Raw Memory in C

**Recover deleted JPEG files from a raw memory card image by scanning for JPEG magic bytes and writing each found image to a numbered file.**

## The Problem

When files are "deleted," the file system marks the space as free but the data remains until overwritten. A forensic recovery tool can scan the raw bytes of a storage device and reconstruct files by recognising their format signatures.

## What It Does

Reads a `.raw` memory card dump in 512-byte blocks (the size of one FAT file system sector). Scans for the 4-byte JPEG header signature (`0xFF 0xD8 0xFF 0xE_`). Each new signature starts a new image; all subsequent blocks until the next signature belong to the current image. Writes recovered images as `000.jpg`, `001.jpg`, etc.

## Tech Stack

`C` · `stdio.h` · `stdint.h` · Binary file I/O (`fread`/`fwrite`)

## The Hard Part

Managing the open output file across iterations of the read loop: when a new JPEG header is found mid-scan, the previous file must be closed before opening the next one. The `file != NULL` guard on close handles the first-header edge case where no file is open yet. Using `uint8_t buffer[512]` for byte-level access makes the magic-byte comparison straightforward.

## How to Run

```bash
make recover
./recover card.raw
```

Produces `000.jpg` through `049.jpg` (or however many JPEGs are on the card).

---
*CS50x — Week 4: Memory*
