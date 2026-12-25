# 快速开始

[文档首页](../README.md) / 接入指南 / 02

此示例检查头文件搜索路径、断言配置和日志输出。使用主机上的 GCC 验证时无需开发板，也无需编译 `utils/source` 下的文件。

## 1. 准备源文件

将示例保存为仓库根目录下的 `main.c`。如果工程已有入口函数，请保留原有启动流程和主循环，将采样率设置、断言和日志调用放在输出设备初始化之后。

```c
#include "emb.h"

int main(void)
{
    const unsigned int sample_rate_hz = 1000U;

    emb_assert(sample_rate_hz > 0U);
    emb_log_info("Sample rate: %u Hz", sample_rate_hz);
    return 0;
}
```

断言通过时不产生输出。程序应打印一条 `INFO` 日志。

## 2. 选择构建环境

### Windows · PowerShell 与 GCC

在已配置 MinGW-w64 的 PowerShell 中执行以下命令。`-I.` 将仓库根目录加入搜索路径。此处关闭 ANSI 颜色，以便直接核对日志文本。

```powershell
gcc -std=gnu11 -Wall -Wextra -I. -D__EMB_CONFIG_ANSI_COLOR_ENABLE__=0 main.c -o demo.exe
.\demo.exe
$LASTEXITCODE
```

### Linux · GCC

```sh
gcc -std=gnu11 -Wall -Wextra -I. -D__EMB_CONFIG_ANSI_COLOR_ENABLE__=0 main.c -o demo
./demo
echo $?
```

### Keil µVision · Arm Compiler 6

1. 在已有的目标板工程中打开 **Options for Target → C/C++ (AC6)**，将包含 `emb.h` 的目录加入 **Include Paths**。
2. 选择支持 C11 和 GNU 扩展的编译模式。在 **Define** 中加入 `__EMB_CONFIG_ANSI_COLOR_ENABLE__=0`。
3. 将 `printf` 重定向到可用的调试通道，或按[平台移植](04-porting.md)接入板级输出函数。先初始化该通道，再调用日志宏。
4. 重新构建目标，在调试器或串口终端核对输出。裸机入口请保留原工程的主循环和启动流程。

## 3. 核对结果

终端应显示 `[INFO] Sample rate: 1000 Hz`。主机示例的退出码应为 `0`。下图仅显示程序输出，不含终端查询的退出码。

![INFO 日志显示采样率为 1000 Hz。](../pictures/quick-start.png)

<details>
<summary>查看开启 ANSI 颜色后的输出</summary>

![绿色 INFO 日志显示 Sample rate: 1000 Hz。](../pictures/quick-start-ansi.png)

</details>

要单独验证日志开关，可在 GCC 命令中加入 `-D__EMB_CONFIG_LOG_ENABLE__=0` 后重新构建。程序应静默退出并返回 `0`，断言仍然有效。

## 4. 按需加入工具模块

| 模块 | 额外搜索路径 | 构建说明 |
| --- | --- | --- |
| [链表](../03-utilities/list.md) | `utils/include` | 在 `emb_list.h` 前包含 `<stddef.h>`，提供 `offsetof` |
| [FIFO](../03-utilities/fifo.md) | `utils/include` | 包含 `emb_fifo.h`，编译 `utils/source/emb_fifo.c`，运行[读写示例](../03-utilities/fifo.md#验证读写和复位) |

> [!IMPORTANT]
> FIFO 默认不提供内部同步。任务和中断共享实例前，请先核对[并发限制](../03-utilities/fifo.md#并发限制)，并为应用和 `emb_fifo.c` 使用相同的[临界区配置](03-configuration.md#临界区配置)。

## 常见问题

| 现象 | 检查方法 |
| --- | --- |
| 找不到 `emb_common.h` | 检查搜索路径是否包含仓库根目录，尤其是只加入了 `utils/include` 的工程 |
| 找不到 `emb_fifo_init` 的定义 | 将 `utils/source/emb_fifo.c` 加入当前构建目标，并确认该文件已参与链接 |
| 调用 `emb_log_info("ready")` 时出现语法错误 | 使用 `emb_log_info("%s", "ready")`，详见[日志参数](../02-core/logging.md) |
| 主机正常，开发板没有输出 | 在同一位置直接测试板级输出函数，检查初始化顺序、串口参数和标准输出重定向 |
| 修改开关后部分文件行为未变 | 检查文件级编译选项、重复头文件路径和旧目标文件，然后完整重编译 |

---

上一篇 [项目介绍](01-introduction.md) · [返回目录](../README.md) · 下一篇 [编译期配置](03-configuration.md)
