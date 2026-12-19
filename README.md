# OS

A hobby operating system written from scratch for 32-bit x86, booted with GRUB.

This is a learning project: I'm building it to understand how an operating system works, from the lowest level up.

## Current Features

- Text output to the screen
- `printk` function for formatted kernel output
- Global Descriptor Table (GDT)
- Interrupt Descriptor Table (IDT)
- Handlers for the first 32 CPU exceptions
- Keyboard input via hardware interrupt
- Malloc & Free
- A basic shell with 2 Commands

## Roadmap

## Roadmap

### Done
- [x] Physical memory manager (PMM)
- [x] Virtual memory manager (VMM)
- [x] Paging
- [x] Memory allocator (custom `kmalloc`)
- [x] IDT and exception handlers
- [x] Timer and `sleep`
- [x] Keyboard input
- [x] Shell
- [x] Pong game

### Next
- [ ] User mode (ring 3)
  - [x] TSS (GDT-Eintrag + ltr)
  - [ ] User-Segmente (DPL 3) in der GDT
  - [ ] User-Pages mit U/S-Bit mappen
  - [ ] Sprung nach Ring 3 per iret (Test mit fest eingebauter Funktion)
  - [ ] Syscalls (`int 0x80`, IDT-Eintrag mit DPL 3)
  - [ ] Per-process address spaces
  - [ ] Eigener Kernel-Stack pro Prozess (tss_set_kernel_stack)
  - [ ] ELF loader
  - [ ] Shell and Pong as userspace programs
- [ ] Filesystem
  - [ ] VFS layer
  - [ ] initrd (TAR) with `ls` and `cat`
  - [ ] ATA driver
  - [ ] FAT32 or ext2

### Long-term
- [ ] Custom bootloader (to replace GRUB)

## Building and Running

<!-- Add your build steps here, e.g.: -->
<!--
Requirements: i686-elf cross compiler, NASM, GRUB, QEMU

make
make run
-->

## Resources

- [OSDev Wiki](https://wiki.osdev.org)
