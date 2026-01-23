/* 
 * 启动第二阶段：加载内核
 * 1. 从硬盘读取 ELF 头
 * 2. 验证 ELF 魔数
 * 3. 加载程序段到内存
 * 4. 跳转到内核入口点
 */
void bootmain(void)
{
   // 进入 bootmain
    cprintf("[BOOT] ========================================\n");
    cprintf("[BOOT] Stage 2: Enter bootmain()\n");
    cprintf("[BOOT] ========================================\n");
    
    // 读取 ELF 头后
    struct elfhdr *elf = (struct elfhdr*)0x10000;
    readseg((uchar*)elf, 4096, 0);
    
    if(elf->magic != ELF_MAGIC) {
        cprintf("[BOOT] ERROR: Invalid ELF magic\n");
        return;
    }
    cprintf("[BOOT] ✓ ELF header loaded at 0x%x\n", (uint)elf);
    
    // 加载每个程序段
    struct proghdr *ph, *eph;
    ph = (struct proghdr*)((uchar*)elf + elf->phoff);
    eph = ph + elf->phnum;
    
    for(; ph < eph; ph++) {
        readseg(ph->p_va, ph->p_memsz, ph->p_offset);
        cprintf("[BOOT]   Loading segment: va=0x%x, size=%d bytes\n", 
                ph->p_va, ph->p_memsz);
    }
    
    // 跳转到内核前
    cprintf("[BOOT] ========================================\n");
    cprintf("[BOOT] ✓ Kernel loaded successfully\n");
    cprintf("[BOOT] Jumping to kernel entry: 0x%x\n", elf->entry);
    cprintf("[BOOT] ========================================\n");
    
    // 跳转到内核入口
    ((void(*)(void)) (elf->entry))();
   cprintf("[BOOT] enter bootmain\n");  // 任务3的打印

}


#include "types.h"
#include "elf.h"
#include "x86.h"
#include "memlayout.h"

#define SECTSIZE  512

void readseg(uchar*, uint, uint);

void
bootmain(void)
{
  struct elfhdr *elf;
  struct proghdr *ph, *eph;
  void (*entry)(void);
  uchar* pa;


  // 第一个打印：[BOOT] enter bootmain
  cprintf("[BOOT] enter bootmain\n");

  elf = (struct elfhdr*)0x10000;  // scratch space

  // Read 1st page off disk
  readseg((uchar*)elf, 4096, 0);

  // Is this an ELF executable?
  if(elf->magic != ELF_MAGIC)
    return;  // let bootasm.S handle error

  // 第二个打印：[BOOT] elf header loaded
  cprintf("[BOOT] elf header loaded\n");

  // Load each program segment (ignores ph flags).
  ph = (struct proghdr*)((uchar*)elf + elf->phoff);
  eph = ph + elf->phnum;
  for(; ph < eph; ph++){
    pa = (uchar*)ph->paddr;
    readseg(pa, ph->filesz, ph->off);
    if(ph->memsz > ph->filesz)
      stosb(pa + ph->filesz, 0, ph->memsz - ph->filesz);
  }

 
  // 第三个打印：[BOOT] kernel loaded
  cprintf("[BOOT] kernel loaded\n");

  // Call the entry point from the ELF header.
  // Does not return!
  entry = (void(*)(void))(elf->entry);
  entry();
}

void
waitdisk(void)
{
  // Wait for disk ready.
  while((inb(0x1F7) & 0xC0) != 0x40)
    ;
}

// Read a single sector at offset into dst.
void
readsect(void *dst, uint offset)
{
  // Issue command.
  waitdisk();
  outb(0x1F2, 1);   // count = 1
  outb(0x1F3, offset);
  outb(0x1F4, offset >> 8);
  outb(0x1F5, offset >> 16);
  outb(0x1F6, (offset >> 24) | 0xE0);
  outb(0x1F7, 0x20);  // cmd 0x20 - read sectors

  // Read data.
  waitdisk();
  insl(0x1F0, dst, SECTSIZE/4);
}

// Read 'count' bytes at 'offset' from kernel into physical address 'pa'.
// Might copy more than asked.
void
readseg(uchar* pa, uint count, uint offset)
{
  uchar* epa;

  epa = pa + count;

  // Round down to sector boundary.
  pa -= offset % SECTSIZE;

  // Translate from bytes to sectors; kernel starts at sector 1.
  offset = (offset / SECTSIZE) + 1;

  // If this is too slow, we could read lots of sectors at a time.
  // We'd write more to memory than asked, but it doesn't matter --
  // we load in increasing order.
  for(; pa < epa; pa += SECTSIZE, offset++)
    readsect(pa, offset);
}
