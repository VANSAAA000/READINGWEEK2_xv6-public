/* 
 * 启动第二阶段：加载内核
 * 1. 从硬盘读取 ELF 头
 * 2. 验证 ELF 魔数
 * 3. 加载程序段到内存
 * 4. 跳转到内核入口点
 */
void bootmain(void)
{
    cprintf("[BOOT] enter bootmain\n");  // 任务3的打印

