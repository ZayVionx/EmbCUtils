# 编译期配置

[文档首页](../README.md) / 接入指南 / 03

[emb_config.h](../../emb_config.h) 定义日志、断言、临界区和组件参数的默认值。这些设置在编译时生效。更改配置后，请重新编译所有引用库头文件的源文件。

## 选择配置方式

同一构建目标的应用代码和库代码应使用一致的配置。需要维护调试版和发布版时，优先在目标级编译选项中分别定义各自的宏。

| 方式 | 使用场景 | 操作 |
| --- | --- | --- |
| 工程级编译定义 | 同一份源码需要多套构建配置 | GCC 或 Arm Compiler 6 使用 `-D名称=值`，µVision 在目标的 **Define** 中填写 `名称=值` |
| 工程公共配置头 | 多个目标共享输出函数等平台接口 | 在任何库头文件之前包含，也可用编译器的 `-include` 强制包含 |
| 修改默认配置 | 工程独立维护一份库源码 | 编辑 `emb_config.h`，或在支持该功能的 µVision 版本中打开 **Configuration Wizard** |

在加载 `emb_config.h` 前已定义的宏优先于文件内的默认值。例如，若工程选项中指定了 `__EMB_CONFIG_LOG_ENABLE__=0`，请删除该定义或改为 `1` 后重新构建，才能恢复日志。

> [!NOTE]
> 通过 CMSIS-Pack 集成时，工程目录与安装目录可能同时包含 `emb_config.h` 和 `emb_arch_port.h`。如果修改配置后行为没有变化，请检查编译器的头文件包含记录，确认应用和库实际使用的是哪一份文件。

## 诊断开关

| 宏 | 默认值 | 设为 `0` 后的行为 |
| --- | ---: | --- |
| `__EMB_CONFIG_ASSERT_ENABLE__` | `1` | 不对 `expr` 求值，也不执行断言失败处理 |
| `__EMB_CONFIG_LOG_ENABLE__` | `1` | 不对日志参数求值，默认输出接口不再发送诊断信息 |
| `__EMB_CONFIG_ANSI_COLOR_ENABLE__` | `1` | 保留文本、日志级别和换行，移除 ANSI 颜色控制序列 |

### 断言与日志的组合行为

下表适用于默认的 `__EMB_PRINTF__`。断言失败时，平台决定断点的处理方式。若断点处理返回，当前执行流进入无限循环。

| 断言 | 日志 | 普通日志 | `emb_assert` 条件为假时 |
| :---: | :---: | --- | --- |
| 1 | 1 | 输出 | 尝试输出失败信息，然后执行断点处理 |
| 1 | 0 | 无输出 | 跳过输出，仍执行断点处理 |
| 0 | 1 | 输出 | 不检查条件 |
| 0 | 0 | 无输出 | 不检查条件 |

> [!IMPORTANT]
> 自定义 `__EMB_PRINTF__` 后，断言直接调用该接口。此时即使关闭日志，断言仍可能输出诊断信息。普通 `emb_log_*` 宏仍受日志开关控制。

## 常用配置

### 开发板串口调试

若串口终端不支持 ANSI 颜色，可保留断言和日志，单独关闭颜色。将以下定义写入 `options.h`，并在所有库头文件之前包含它。

```c
#define __EMB_CONFIG_ASSERT_ENABLE__      1
#define __EMB_CONFIG_LOG_ENABLE__         1
#define __EMB_CONFIG_ANSI_COLOR_ENABLE__  0
```

### 关闭日志和断言

使用[快速开始](02-getting-started.md)的 `main.c`，通过工程级定义关闭日志和断言。以下命令只编译，不生成可执行程序。

```sh
gcc -std=gnu11 -I. -D__EMB_CONFIG_LOG_ENABLE__=0 -D__EMB_CONFIG_ASSERT_ENABLE__=0 -c main.c -o main.o
```

> [!WARNING]
> 关闭断言或日志会跳过对应参数的求值。设备初始化、计数器更新和对读后清零寄存器的访问必须独立于诊断宏执行。

## 临界区配置

`__EMB_CONFIG_CRITICAL_ENABLE__` 控制 FIFO 的内部同步。请为应用和 `utils/source/emb_fifo.c` 使用相同的配置：状态查询在头文件中内联，读写操作在源文件中实现。

| 开关值 | 平台定义 | 适用场景 |
| ---: | --- | --- |
| `0`（默认） | 不定义下列三个宏 | 单一执行上下文，或应用已将对同一实例的所有访问串行化 |
| `1` | 必须同时定义下列三个宏 | 允许一个生产者和一个消费者并发访问，见[平台移植](04-porting.md#4-保护共享对象) |

| 平台宏 | 要求 |
| --- | --- |
| `EMB_CRITICAL_STATE_TYPE` | 保存进入前状态的类型。库据此定义 `emb_critical_state_t` |
| `EMB_ENTER_CRITICAL(state)` | 进入临界区，将原状态保存到调用方提供的局部变量 `state` |
| `EMB_EXIT_CRITICAL(state)` | 使用同一次进入操作保存的 `state` 恢复原状态 |

若开关为 `1` 但缺少任一宏，或开关为 `0` 却提供了任一宏，`emb_config.h` 会报告编译错误。开关只接受 `0` 和 `1`。配置宏与适配宏需按本文所列定义，并在应用及库源文件中保持一致。

## 平台接口与组件参数

| 接口 | 默认行为 | 接入说明 |
| --- | --- | --- |
| `__EMB_PRINTF__` | 启用日志时调用 `printf` | 自定义函数需兼容格式化输出，见[平台移植](04-porting.md) |
| `EMB_PORT_ALIGNOF(type)` | 未启用 | 编译器没有适用的内置分支时，提供类型对齐查询 |

按键模块的五项时间参数均以毫秒为单位。完整宏名、默认值和取值范围见[按键时序参数](../04-components/button.md)。

## 检查实际生效的宏

以下命令在 PowerShell 中列出 [`main.c`](02-getting-started.md) 预处理后的开关值。排查实际工程时，请使用目标源文件的搜索路径、宏定义和强制包含选项。

```powershell
gcc -std=gnu11 -I. -D__EMB_CONFIG_ANSI_COLOR_ENABLE__=0 -dM -E main.c |
    Select-String '^#define __EMB_CONFIG_(ASSERT|LOG|ANSI_COLOR|CRITICAL)_ENABLE__ '
```

使用仓库默认配置执行上述命令时，断言和日志为 `1`，颜色和临界区保护为 `0`。如果应用文件和库文件的结果不同，先统一编译选项和头文件路径，再完整重编译。

---

上一篇 [快速开始](02-getting-started.md) · [返回目录](../README.md) · 下一篇 [平台移植](04-porting.md)
