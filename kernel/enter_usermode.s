.code32

.section .text

.globl enter_usermode
.type enter_usermode, @function
enter_usermode:
  movl 4(%esp), %ebx
  movl 8(%esp), %ecx

  cli

  mov  $0x23, %ax
  mov  %ax, %ds
  mov  %ax, %es
  mov  %ax, %fs
  mov  %ax, %gs

  pushl $0x23
  pushl %ecx
  pushfl
  orl  $0x200, (%esp)
  pushl $0x1B
  pushl %ebx

  iret

.size enter_usermode, . - enter_usermode
