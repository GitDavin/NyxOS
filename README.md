# NyxOS (`nyx` kernel)

A lightweight, bare-metal x86 operating system written from scratch in **C** and **x86 Assembly**. It boots directly via GRUB Multiboot with zero Linux dependencies and features a custom interactive shell, an in-memory filesystem (`ramfs`), a live package/kernel updater (`nyxpkg`), a built-in `neofetch`, and custom BSOD crash handlers.

## Features
- **Custom Bare-Metal Kernel (`nyx`):** Freestanding 32-bit x86 protected-mode kernel with zero host OS dependencies.
- **Interactive Shell (`nyx@nyxos:~$`):** PS/2 keyboard driver with Shift key support, screen scrolling, and live color themes (`green`, `cyan`, `amber`).
- **In-Memory Filesystem (`ramfs`):** Create, write, read, list, and delete files in memory (`ls`, `touch`, `write`, `cat`, `rm`).
- **Built-in `neofetch` & `sysinfo`:** Detects real physical RAM directly from the Multiboot memory map and renders a large ASCII `nyxOS` logo alongside live hardware specs.
- **`nyxpkg` Live Updater (`update`):** Simulates downloading and patching `.nyxa` kernel and shell packages live.
- **Custom BSOD Crash Screens:**
  - Booting with **less than 8 MB of RAM** triggers `INSUFFICIENT_RAM_PANIC (0x00000004)`.
  - Deleting `system32` (`rm system32` or `del system32`) triggers `CRITICAL_SYSTEM32_DELETED (0x00000032)`.

## Quick Start (How to Run `nyxos.iso`)

### QEMU
```bash
# Normal boot (8 MB RAM minimum, works up to 16 GB+)
qemu-system-i386 -m 16M -cdrom nyxos.iso

# Trigger the low-RAM BSOD (< 8 MB RAM)
qemu-system-i386 -m 4M -cdrom nyxos.iso
```

### VirtualBox / VMware
1. Create a new VM (**Type:** `Other`, **Version:** `Other/Unknown (32-bit)`).
2. Allocate between **8 MB and 16 GB** of RAM (no hard drive needed).
3. Mount `nyxos.iso` as the optical CD/DVD drive and start the VM.

## Built-in Commands

| Command | Description |
| :--- | :--- |
| `help` | List all available commands |
| `neofetch` | Display the `nyxOS` ASCII logo and live hardware/RAM specs |
| `sysinfo` | Show OS, kernel, package manager, and detected RAM info |
| `update` | Upgrade the `nyx` kernel and `nyxpkg` version live |
| `nyxpkg list` | Show installed `.nyxa` packages |
| `ls` | List all files in the in-memory filesystem |
| `touch <file>` | Create a new empty file |
| `write <file> <text>` | Write text into an existing file |
| `cat <file>` | Print the contents of a file |
| `rm <file>` | Delete a file (`rm system32` triggers a BSOD) |
| `color <green\|cyan\|amber>` | Switch terminal color themes |
| `echo <text>` | Print text to the screen |
| `clear` | Clear the VGA screen |
| `reboot` | Reboot the machine |

## Building from Source
If you want to compile `nyxos.iso` yourself on Linux or ChromeOS, you need `nasm`, `gcc` (`gcc-multilib`), `ld`, `grub-pc-bin`, and `xorriso`:

```bash
nasm -f elf32 boot.asm -o boot.o
gcc -m32 -ffreestanding -fno-pie -fno-stack-protector -c kernel.c -o kernel.o
ld -m elf_i386 -T linker.ld -o kernel.bin boot.o kernel.o
mkdir -p isodir/boot/grub
cp kernel.bin isodir/boot/kernel.bin
grub-mkrescue -o nyxos.iso isodir
```

## License
This project is licensed under the **MIT License**.
