# 运行时断言

[文档首页](../README.md) / 核心功能 / 断言

使用 `emb_assert(expr)` 检查程序内部必须成立的条件，例如数组下标有效、对象已经初始化或当前状态允许执行操作。对于输入错误、设备忙或通信超时等可恢复情况，应返回错误状态，由调用方决定如何处理。

**头文件** [emb.h](../../emb.h) · **宏定义** [emb_common.h](../../emb_common.h) · **配置** [emb_config.h](../../emb_config.h)

## 调用约定

将 `emb_assert(expr);` 作为独立语句使用。`expr` 必须是标量表达式。条件为真时继续执行，条件为假时不再返回调用点。该宏不提供返回值。

| 条件 | 表达式求值次数 | 后续行为 |
| --- | ---: | --- |
| 断言开启，表达式非零 | 1 | 执行下一条语句 |
| 断言开启，表达式为零 | 1 | 尝试输出故障信息。若平台断点处理返回，当前执行流进入无限循环 |
| 断言关闭 | 0 | 跳过整个检查 |

`__EMB_CONFIG_ASSERT_ENABLE__` 是此宏的开关。只定义标准库的 `NDEBUG` 不会关闭 `emb_assert`。

## 区分输入错误和内部约束

`payload_size` 从帧长中扣除 2 字节帧头。若输出指针为空或帧长不足 2 字节，函数返回 `false` 且不写入结果。输入有效时，断言检查有效载荷长度是否小于原帧长。

```c
#include <stddef.h>
#include "emb.h"

static bool payload_size(size_t frame_size, size_t *result)
{
    const size_t header_size = 2U;

    if (result == NULL || frame_size < header_size) {
        return false;
    }

    *result = frame_size - header_size;
    emb_assert(*result < frame_size);
    return true;
}

int main(void)
{
    size_t size = 0U;

    if (payload_size(1U, &size)) {
        return 1;
    }
    if (!payload_size(8U, &size) || size != 6U) {
        return 2;
    }
    return 0;
}
```

将示例保存为 `assertion.c`，在 PowerShell 中分别验证开启和关闭断言时的行为。

```powershell
gcc -std=gnu11 -Wall -Wextra -I. assertion.c -o assertion.exe
.\assertion.exe
$LASTEXITCODE
gcc -std=gnu11 -Wall -Wextra -I. -D__EMB_CONFIG_ASSERT_ENABLE__=0 assertion.c -o assertion-off.exe
.\assertion-off.exe
$LASTEXITCODE
```

两次运行都应无日志输出，退出码均为 `0`。退出码 `1` 表示程序接受了过短的帧，`2` 表示有效帧检查或载荷长度计算失败。

> [!CAUTION]
> 避免把必须执行的操作放进断言。例如 `emb_assert(device_init())` 会在关闭断言时连同设备初始化一起消失。先调用初始化函数，再根据返回值处理错误。

## 定位断言失败

以下是独立的故障示例。假设 `sensor.c` 第 42 行的 `index < count` 检查失败，且默认诊断输出可用，终端将报告失败位置和条件。

![断言失败，sensor.c 第 42 行的 index < count 条件不成立。](../pictures/assertion.png)

<details>
<summary>查看关闭 ANSI 颜色后的输出</summary>

![单色断言报告，sensor.c 第 42 行，失败表达式为 index < count。](../pictures/assertion-plain.png)

</details>

1. 从 `[FILE]` 找到触发断言的源文件和行号。如果多个目录有同名文件，用调试器的调用栈区分。
2. `[FAIL]` 记录的是表达式文本。查看当前栈帧中的 `index` 和 `count`，再追溯最后一次改变它们的操作。
3. 若命中断点，继续运行通常会进入宏末尾的无限循环。排除原因后复位并重新验证。

## 排查无输出的断言故障

先核对[断言与日志的组合行为](../01-guide/03-configuration.md#断言与日志的组合行为)。使用默认输出接口时，`__EMB_CONFIG_LOG_ENABLE__=0` 会抑制断言输出。若日志已开启，请检查串口是否完成初始化、输出函数是否阻塞，以及异步发送队列是否仍能工作。

断言的无限循环只约束当前执行流。中断、其他任务或看门狗仍可能运行。涉及电机、电源等外设时，需由系统另外定义故障处置策略。

---

上一篇 [平台移植](../01-guide/04-porting.md) · [返回目录](../README.md) · 下一篇 [分级日志](logging.md)
