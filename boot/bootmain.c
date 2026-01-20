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
