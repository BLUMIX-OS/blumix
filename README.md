Blumix OS
=========

![License](https://img.shields.io/badge/license-GPLv3-blue.svg)

## About the project

**Blumix OS** is an experimental, MINIX-inspired operating system ecosystem designed to turn the **Super Nintendo Entertainment System (SNES)** into a thin client connected to a server.

By combining a microkernel-based operating system, an ESP32 communication bridge, and custom SNES software, Blumix explores a different approach to distributed computing and retro hardware integration.

The idea is simple: the **SNES is the terminal**, the **ESP32 is the bridge**, and the **server performs the computing**.

The project follows **POSIX** principles to provide Unix-compatible interfaces. It is still under active development and is not yet a fully POSIX-compatible or production-ready system.

## Ecosystem architecture

### Blumix Server

The Blumix Server is the computing core of the ecosystem. It runs on a 32-bit x86 server environment and provides the operating environment used by the connected SNES terminal.

- MINIX-inspired microkernel architecture
- Designed for i386/x86 32-bit servers, with x86_64 compatibility through 32-bit support
- POSIX compatibility
- Kernel and system services
- Designed to isolate drivers and system services
- Runs the applications and performs the main computing tasks

ARM and other server architectures are not currently targeted.

### Blumix ESP

The ESP32 acts as the communication bridge between the SNES and the server. It handles hardware interfacing and network communication, allowing the console to interact with the server without implementing the entire networking stack.

The ESP32 is not the server and does not run Blumix OS.

### Blumix SNES

The SNES component provides the terminal-side software. Instead of performing the main computing tasks locally, the console acts as a lightweight interface to the Blumix Server.

## Project structure

| Repository | Purpose |
| --- | --- |
| [blumix](https://github.com/BLUMIX-OS/blumix) | Server operating system and kernel |
| [blumix-esp](https://github.com/BLUMIX-OS/blumix-esp) | ESP32 firmware and communication bridge |
| [blumix-snes](https://github.com/BLUMIX-OS/blumix-snes) | SNES terminal software |

## How to run

### Prerequisites

On Debian or Ubuntu, install the required tools:

```bash
sudo apt update
sudo apt install build-essential nasm mold grub-pc-bin grub-common xorriso qemu-system-x86
```

### Build

Clone the repository and generate the ISO image:

```bash
git clone https://github.com/BLUMIX-OS/blumix.git
cd blumix
make
```

The bootable image will be created at `build/kernel.iso`.

### Run with QEMU

After building, start Blumix OS with:

```bash
make run
```

This command launches QEMU in i386 mode using `build/kernel.iso`.

To perform a clean build:

```bash
make clean
make
```

## Contributing

Blumix OS is open to community contributions. You can help by reporting bugs, fixing issues, implementing features, reviewing code, or improving the documentation.

1. Fork the project.
2. Create a branch for your change.
3. Commit it with a clear description.
4. Open a pull request.

Before submitting a contribution, run the project's available checks and tests.

## Support the project

If you like Blumix OS or believe in the idea behind it, please consider [leaving a **star**](https://github.com/BLUMIX-OS/blumix). It helps the project gain visibility and encourages more contributions.

## Documentation

For additional documentation, visit [docs.blumix.dpdns.org](https://docs.blumix.dpdns.org/).
