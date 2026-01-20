UW PICO 5.09                                                      File: boot/bootasm.S                                                       
Modified

# /*
#  * xv6 启动第一阶段：实模式初始化
#  * 1. 关闭中断，设置段寄存器
#  * 2. 使能 A20 地址线
#  * 3. 加载 GDT，切换到保护模式
#  * 4. 设置栈指针，跳转到 bootmain.c
#  */
#-------------------------------------------
#   # 设置段寄存器为 0
#   xorw    %ax,%ax
#   movw    %ax,%ds
#   movw    %ax,%es
#   movw    %ax,%ss
#   seta20.1:
#     inb     $0x64,%al               # 读取状态端口
#     testb   $0x2,%al                # 检查输入缓冲区是否满
#     jnz     seta20.1                # 等待缓冲区空闲
#     movb    $0xd1,%al               # 发送使能 A20 命令
#     outb    %al,$0x64
