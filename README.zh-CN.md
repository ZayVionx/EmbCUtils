<div align="center">

# EmbEssentials

**面向嵌入式 C 开发的基础组件库**

[English](README.md) · **简体中文**

![C](https://img.shields.io/badge/language-C-00599C?style=flat-square)
![In development](https://img.shields.io/badge/status-in%20development-B45309?style=flat-square)
[![Apache 2.0](https://img.shields.io/badge/license-Apache%202.0-167467?style=flat-square)](LICENSE)

[模块概览](#模块概览) · [快速开始](#快速开始) · [工程集成](#工程集成) · [开发文档](#开发文档) · [更新记录](CHANGELOG.md)

</div>

EmbEssentials 是面向嵌入式系统的模块化 C 语言库。分级日志、运行时断言和侵入式双向链表只需包含头文件。定长元素 FIFO 使用调用方提供的缓冲区，还需编译一个 C 源文件。

## 模块概览

下表列出当前源码支持的功能。模块链接指向对应的使用说明。

| 模块 | 头文件 | 支持的功能 |
| --- | --- | --- |
| [分级日志](docs/02-core/logging.md) | `emb.h` | 输出 `INFO`、`WARN` 和 `ERROR` 三级日志，可选 ANSI 颜色。 |
| [运行时断言](docs/02-core/assertion.md) | `emb.h` | 检查程序内部条件。启用诊断输出后，检查失败时报告源文件、行号和表达式。 |
| [侵入式链表](docs/03-utilities/list.md) | `emb_list.h` | 插入、移动和摘除节点，通过节点获取宿主对象。 |
| [定长元素 FIFO](docs/03-utilities/fifo.md) | `emb_fifo.h` | 单个或批量读写元素、查看队首、查询状态和复位队列。 |
| [按键时序](docs/04-components/button.md) | `emb_config.h` | 提供扫描周期、消抖、单击、双击和长按相关的时序配置参数。 |

## 快速开始

将以下程序保存为仓库根目录下的 `logging.c`。程序通过默认输出函数 `printf` 打印一组模拟的串口通信日志，无需连接开发板或串口设备。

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

在仓库根目录下使用 GCC 的 GNU C11 模式编译。

```sh
gcc -std=gnu11 -Wall -Wextra -I. logging.c -o logging
```

使用 MinGW-w64 时，在 PowerShell 中运行 `.\logging.exe`。在 Linux 中运行 `./logging`。程序输出四行日志，退出码为 `0`。最后一条 `ERROR` 日志用于演示传输失败时的输出。

![两条 INFO 日志显示串口就绪和 48 MHz 时钟频率，WARN 提示第 1 次重试，ERROR 显示传输失败及错误码 -5。](docs/pictures/logging.png)

<details>
<summary>查看关闭 ANSI 颜色后的输出</summary>

如果终端直接显示转义序列，请在编译命令中加入 `-D__EMB_CONFIG_ANSI_COLOR_ENABLE__=0`。

![关闭颜色后，四行日志均保留级别前缀。](docs/pictures/logging-plain.png)

</details>

## 工程集成

将仓库根目录加入编译器的头文件搜索路径。请确保 [`emb_common.h`](emb_common.h)、[`emb_arch_port.h`](emb_arch_port.h) 和 [`emb_config.h`](emb_config.h) 与 [`emb.h`](emb.h) 位于同一目录。

- **诊断功能** — 包含 `emb.h`。在目标板上，先初始化输出设备，再打印日志。可重定向 `printf`，也可将 `__EMB_PRINTF__` 映射到兼容的格式化输出函数。输出固定文本时使用 `emb_log_info("%s", "ready")`。
- **链表** — 将 [`utils/include`](utils/include/) 加入搜索路径。在 `emb_list.h` 前包含 `<stddef.h>`，为 `emb_list_entry` 提供 `offsetof`。
- **FIFO** — 添加 [`utils/include`](utils/include/) 搜索路径，并编译 [`emb_fifo.c`](utils/source/emb_fifo.c)。批量操作可能只完成部分传输，请检查返回的**元素数**，不要按字节数处理。参见 [FIFO 读写示例](docs/03-utilities/fifo.md#验证读写和复位)。

### 编译期配置

在工程级编译选项中统一定义下列宏，或修改 [`emb_config.h`](emb_config.h) 中的默认值。配置变更后，重新编译应用和库的全部源文件。

| 配置宏 | 默认值 | 设为 `0` 后的行为 |
| --- | :---: | --- |
| `__EMB_CONFIG_LOG_ENABLE__` | `1` | 关闭日志和默认断言输出。 |
| `__EMB_CONFIG_ANSI_COLOR_ENABLE__` | `1` | 移除诊断输出中的颜色控制序列。 |
| `__EMB_CONFIG_ASSERT_ENABLE__` | `1` | 跳过断言检查，断言表达式不再求值。 |
| `__EMB_CONFIG_CRITICAL_ENABLE__` | `0` | 不提供内部同步。共享 FIFO 时，应用须串行化对同一实例的所有访问。 |

> [!IMPORTANT]
> 关闭日志后，断言仍然有效。断言失败时，当前执行流可能在没有输出的情况下停止。请将必须执行的操作放在日志和断言调用之外。

要让一个生产者和一个消费者并发访问 FIFO，请设置 `__EMB_CONFIG_CRITICAL_ENABLE__=1` 并实现[平台临界区接口](docs/01-guide/04-porting.md#4-保护共享对象)。同一端的调用仍须串行执行，`peek` 属于消费端。初始化和复位要求独占访问。共享链表仍由应用单独保护。

## 开发文档

[文档首页](docs/README.md) 汇总了简体中文接入指南和模块参考。

[模块选型](docs/01-guide/01-introduction.md) · [GCC 与 Keil µVision 接入](docs/01-guide/02-getting-started.md) · [配置参考](docs/01-guide/03-configuration.md) · [平台移植](docs/01-guide/04-porting.md)

[更新记录](CHANGELOG.md#100)概述本次正式发布包含的功能。

## 参与贡献

[提交问题](https://github.com/ZayVionx/EmbEssentials/issues)时，请提供目标芯片、编译器版本、编译选项和最小复现示例。提交 [Pull Request](https://github.com/ZayVionx/EmbEssentials/pulls) 时，请说明改动内容和验证方法。

## 开源协议

EmbEssentials 采用 [Apache License 2.0](LICENSE) 开源。
