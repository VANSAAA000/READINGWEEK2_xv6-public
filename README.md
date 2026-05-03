实验内容说明：
第一层（全部3个任务）+ 第二层（任务1：新增 `getpid_plus` 系统调用）
第一层任务1:系统调用路径跟踪（`write`）
第一层任务2:调度过程观察（`scheduler` 日志）
第一层任务3:内存分配观察（`kalloc` 日志）
第二层任务1:新增 `getpid_plus` 系统调用

实现过程及运行截图：
`user/trace.c`：调用 `write` 前输出 `[USER] calling write`
`Makefile`：UPROGS添加 `_trace`
`syscall.c`：syscall()添加 `cprintf("[KERNEL] enter syscall, num = %d\n", num);`
`sysfile.c`：sys_write()添加 `cprintf("[KERNEL] sys_write invoked\n");`
proc.c：在 scheduler(） switchuvm(p)后添加 cprintf("[SCHED] switch to pid=%d\n", p->pid);
user/spin.c：空转循环占用 CPU
Makefile：proc.c：在 scheduler() 函数中 switchuvm(p); 之后添加 cprintf("[SCHED] switch to pid=%d\n", p->pid);
user/spin.c（新建）：空转循环占用 CPU
Makefile：UPROGS添加 _spin
kalloc.c：在 kalloc() return (char*)r; 前添加 cprintf("[MEM] alloc page at 0x%x\n", r);
syscall.h：添加 #define SYS_getpid_plus 23
syscall.c：添加 extern int sys_getpid_plus(void); 并在 syscalls[] 中注册
sysproc.c：实现 int sys_getpid_plus(void) { return myproc()->pid + 1; }
user.h：添加 int getpid_plus(void);
usys.S：添加 SYSCALL(getpid_plus)
user/test.c（新建）：调用 getpid() 和 getpid_plus() 并打印
Makefile：添加 _test 到 UPROGS

<img width="537" height="332" alt="截屏2026-05-03 17 47 45" src="https://github.com/user-attachments/assets/48be7cc7-df7f-40b9-a154-901eace9a2e2" />
<img width="1707" height="1072" alt="截屏2026-05-03 18 10 30" src="https://github.com/user-attachments/assets/770ccf0a-fb5d-4b43-8c24-6c5016074224" />
<img width="1204" height="939" alt="截屏2026-05-03 18 03 47" src="https://github.com/user-attachments/assets/db1ef79d-63c8-4a1e-8231-ae282320458f" />
<img width="1706" height="1099" alt="截屏2026-05-03 18 10 43" src="https://github.com/user-attachments/assets/16c751d0-6d78-437b-b681-24c009e99b76" />
<img width="715" height="418" alt="截屏2026-05-03 18 46 27" src="https://github.com/user-attachments/assets/792c1467-b063-43ca-aeee-b93fc7c5e68c" />




遇到问题解决方法

问题1：在 Apple Silicon Mac 上直接编译 xv6 失败，i386-elf-gcc 工具链不兼容，且 QEMU 启动后卡在 “Booting from Hard Disk...”。
解决方法：使用 Docker 容器构建 xv6-x86 镜像，在容器内统一使用 i386-elf-gcc 编译，并通过 -v 挂载源码目录，成功运行。
问题2:调度日志没有输出。
解决方法：确保在 xv6 shell 中使用 & 后台运行多个 spin 进程，否则单进程不会触发调度器切换。
问题3：cprintf 编译时报隐式声明警告。
解决方法：在文件开头添加 #include "defs.h"。



实践心得
通过本次实验，理解了操作系统核心机制的具体实现。用户程序调用 write，到 usys.S 中的 SYSCALL 宏触发 int $T_SYSCALL 陷入内核， syscall.c 中根据系统调用号分派到 sys_write，最后返回用户态。添加调试输出展示了“陷入-服务-返回”过程。进程 pid 交替出现，且同一进程不会连续运行两次。同当进程执行 I/O（如 ls）时会主动让出 CPU，体现了协作式调度的思想。kalloc() 管理物理页框，每次分配 4096 字节。分配地址连续递增，释放后再分配会复用地址，第二层只做了简单的新增系统调用，但我通过阅读 spinlock.c 和 sleeplock.c 了解了 xv6 如何避免竞态条件。自旋锁适用于短临界区，而睡眠锁适用于可能阻塞的操作。

