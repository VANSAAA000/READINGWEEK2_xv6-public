/*
 * 内核入口点：
 * - 设置栈指针
 * - 清零 BSS 段
 * - 调用 main 函数
 */
.text
.globl _start
_start:
# 设置栈指针为 0x7c00（bootloader 栈顶）
    movl    $0x7c00, %esp
    # 清零 BSS 段（未初始化数据）
    movl    $edata, %edi
    movl    $end, %ecx
    subl    %edi, %ecx
    xorl    %eax, %eax
    cld
    rep stosb
    # 跳转到 main 函数
    call    main
# The xv6 kernel starts executing in this file. This file is linked with
# the kernel C code, so it can refer to kernel symbols such as main().
# The boot block (bootasm.S and bootmain.c) jumps to entry below.
        
# Multiboot header, for multiboot boot loaders like GNU Grub.
# http://www.gnu.org/software/grub/manual/multiboot/multiboot.html
#
# Using GRUB 2, you can boot xv6 from a file stored in a
# Linux file system by copying kernel or kernelmemfs to /boot
# and then adding this menu entry:
#
# menuentry "xv6" {
# 	insmod ext2
# 	set root='(hd0,msdos1)'
# 	set kernel='/boot/kernel'
# 	echo "Loading ${kernel}..."
# 	multiboot ${kernel} ${kernel}
# 	boot
# }




#include "asm.h"
#include "memlayout.h"
#include "mmu.h"
#include "param.h"

# Multiboot header.  Data to direct multiboot loader.
.p2align 2
.text
.globl multiboot_header
multiboot_header:
  #define magic 0x1badb002
  #define flags 0
  .long magic
  .long flags
  .long (-magic-flags)

# By convention, the _start symbol specifies the ELF entry point.
# Since we haven't set up virtual memory yet, our entry point is
# the physical address of 'entry'.
.globl _start
_start = V2P_WO(entry)


# 任务3：在 entry.S 中标记内核入口
#  bootloader 跳转的内核入口
# 注意：此时分页尚未开启，使用物理地址
# 内核入口标记
# 功能：进入 xv6 内核
.globl entry
entry:
 
  movl    %cr4, %eax
  orl     $(CR4_PSE), %eax
  movl    %eax, %cr4
  
  # 设置页目录基址寄存器 CR3
  movl    $(V2P_WO(entrypgdir)), %eax  # 将 entrypgdir 物理地址加载到 eax
  movl    %eax, %cr3                    # 设置 CR3 寄存器
  
  # 设置控制寄存器 CR0，开启分页和写保护
  movl    %cr0, %eax                    # 读取当前 CR0
  orl     $(CR0_PG|CR0_WP), %eax        # 设置 PG（分页）和 WP（写保护）位
  movl    %eax, %cr0                    # 写回 CR0，开启分页

  # 设置栈指针到内核栈顶
  movl $(stack + KSTACKSIZE), %esp

  # 跳转到 main()，并切换到高地址执行
  # 间接跳转是因为汇编器会为直接跳转生成 PC 相对指令
  mov $main, %eax
  jmp *%eax

.comm stack, KSTACKSIZE

#include "asm.h"
#include "memlayout.h"
#include "mmu.h"
#include "param.h"

# Multiboot header.  Data to direct multiboot loader.
.p2align 2
.text
.globl multiboot_header
multiboot_header:
  #define magic 0x1badb002
  #define flags 0
  .long magic
  .long flags
  .long (-magic-flags)

# By convention, the _start symbol specifies the ELF entry point.
# Since we haven't set up virtual memory yet, our entry point is
# the physical address of 'entry'.
.globl _start
_start = V2P_WO(entry)

# Entering xv6 on boot processor, with paging off.
.globl entry
entry:
  # Turn on page size extension for 4Mbyte pages
  movl    %cr4, %eax
  orl     $(CR4_PSE), %eax
  movl    %eax, %cr4
  # Set page directory
  movl    $(V2P_WO(entrypgdir)), %eax
  movl    %eax, %cr3
  # Turn on paging.
  movl    %cr0, %eax
  orl     $(CR0_PG|CR0_WP), %eax
  movl    %eax, %cr0

  # Set up the stack pointer.
  movl $(stack + KSTACKSIZE), %esp

  # Jump to main(), and switch to executing at
  # high addresses. The indirect call is needed because
  # the assembler produces a PC-relative instruction
  # for a direct jump.
  mov $main, %eax
  jmp *%eax

.comm stack, KSTACKSIZE
