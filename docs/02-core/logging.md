# 分级日志

[文档首页](../README.md) / 核心功能 / 日志

日志宏为每条消息添加级别前缀和 CRLF 行尾，默认调用 `printf` 输出。三个级别共用编译期开关 `__EMB_CONFIG_LOG_ENABLE__`。当前不支持在运行时按级别过滤。

**头文件** [emb.h](../../emb.h) · **宏定义** [emb_common.h](../../emb_common.h) · **输出配置** [emb_config.h](../../emb_config.h)

## 选择日志级别

| 接口 | 前缀 | 默认颜色 | 适用情况 |
| --- | --- | --- | --- |
| `emb_log_info(fmt, ...)` | `[INFO]` | 绿色 | 正常状态变化，例如外设初始化完成 |
| `emb_log_warn(fmt, ...)` | `[WARN]` | 黄色 | 发生异常但仍可继续，例如通信重试 |
| `emb_log_error(fmt, ...)` | `[ERROR]` | 红色 | 本次操作失败，需要调用方处理 |

调用 `emb_log_error` 只记录故障。返回错误、重试或复位均由应用决定。

## 验证日志输出

将以下示例保存为 `logging.c`。程序打印模拟的 UART 诊断信息，无需连接硬件。

```c
#include <inttypes.h>
#include "emb.h"

int main(void)
{
    const uint32_t clock_hz = 48000000U;

    emb_log_info("%s", "UART ready");
    emb_log_info("Clock: %" PRIu32 " Hz", clock_hz);
    emb_log_warn("Retry %u of %u", 1U, 3U);
    emb_log_error("Transfer failed, code=%d", -5);
    return 0;
}
```

在仓库根目录下使用 PowerShell 构建并运行。

```powershell
gcc -std=gnu11 -Wall -Wextra -I. logging.c -o logging.exe
.\logging.exe
$LASTEXITCODE
```

终端应显示两条 `INFO`、一条 `WARN` 和一条 `ERROR`，程序退出码为 `0`。日志中的 `-5` 是模拟的错误码。

![日志输出包含两条 INFO、一条 WARN 和一条 ERROR，分别以绿色、黄色和红色显示。](../pictures/logging.png)

<details>
<summary>查看关闭 ANSI 颜色后的输出</summary>

加入 `-D__EMB_CONFIG_ANSI_COLOR_ENABLE__=0` 后重新编译。

![UART ready、Clock: 48000000 Hz、Retry 1 of 3 和 Transfer failed, code=-5 的单色日志。](../pictures/logging-plain.png)

</details>

## 格式字符串与参数

格式字符串应使用字符串字面量或能展开为字符串字面量的宏。运行时生成的文本请通过 `%s` 传入。

> [!IMPORTANT]
> 输出固定文本时使用 `emb_log_info("%s", "ready")`。启用日志时，直接写 `emb_log_info("ready")` 可能导致编译失败。

| 要输出的内容 | 推荐写法 | 原因 |
| --- | --- | --- |
| 运行时字符串 | `emb_log_info("%s", message)` | `message` 必须指向有效且以空字符结尾的字符串 |
| `uint32_t` 数值 | `emb_log_info("id=%" PRIu32, id)` | 使用 `<inttypes.h>` 的格式宏适配底层整数类型 |
| 百分比 | `emb_log_info("load=%u%%", 75U)` | `%%` 产生一个百分号 |
| 模块名称 | `emb_log_warn("[%s] retry", "SPI")` | 在现有级别之后增加便于检索的来源标记 |

关闭 `__EMB_CONFIG_LOG_ENABLE__` 时，日志参数不求值。计数、读取寄存器和清除状态等操作应在日志调用之前完成。

## 串口输出排查

| 现象 | 处理建议 |
| --- | --- |
| 终端显示转义序列 | 关闭 ANSI 颜色。若字符仍异常，核对串口波特率和帧格式 |
| 行间出现多余空行 | 从格式字符串中移除末尾的 `\n`，检查运行库或驱动是否重复转换行尾 |
| 多个任务的日志交错 | 由应用串行化输出。使用日志任务时，明确队列已满时的处理策略 |
| 周期任务超时 | 测量输出函数耗时和队列积压情况，评估降低输出频率或异步发送的效果 |

在 115200 bit/s、8N1 配置下，发送 64 字节约占用 5.56 ms 的线路时间。统计字节数时应计入前缀、行尾和颜色控制序列。异步输出能缩短调用方的等待时间，串口带宽仍受波特率限制。

---

上一篇 [运行时断言](assertion.md) · [返回目录](../README.md) · 下一篇 [定长元素 FIFO](../03-utilities/fifo.md)
