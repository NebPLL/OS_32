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
- [ ] Multitasking
  - [ ] Kernel threads and context switch (cooperative, `yield()`)
  - [ ] Preemptive round-robin scheduler
  - [ ] Blocking `sleep`
  - [ ] Spinlocks and mutexes
- [ ] Filesystem
  - [ ] VFS layer
  - [ ] initrd (TAR) with `ls` and `cat`
  - [ ] ATA driver
  - [ ] FAT32 or ext2

### Later
- [ ] User mode (ring 3)
  - [ ] TSS and syscalls (`int 0x80`)
  - [ ] Per-process address spaces
  - [ ] ELF loader
  - [ ] Shell and Pong as userspace programs
- [ ] Framebuffer graphics (instead of VGA text mode)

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
