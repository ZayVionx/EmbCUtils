<div align="center">

# EmbEssentials

**Essential building blocks for embedded C development.**

**English** · [简体中文](README.zh-CN.md)

![C](https://img.shields.io/badge/language-C-00599C?style=flat-square)
![Release](https://img.shields.io/badge/status-release-167467?style=flat-square)
[![Apache 2.0](https://img.shields.io/badge/license-Apache%202.0-167467?style=flat-square)](LICENSE)

[Modules](#modules) · [Quick start](#quick-start) · [Integration](#integration) · [Documentation](#documentation) · [Changelog](CHANGELOG.md)

</div>

EmbEssentials is a modular C library for embedded systems. Logging, runtime assertions, and intrusive lists are header-only. The FIFO stores fixed-size elements in a caller-provided buffer and requires one C source file.

## Modules

The table describes the source files in this repository. The module guides are in Simplified Chinese.

| Module | Header | Supported operations |
| --- | --- | --- |
| [Diagnostic logging](docs/02-core/logging.md) | `emb.h` | Write `INFO`, `WARN`, and `ERROR` messages with optional ANSI colors. |
| [Runtime assertions](docs/02-core/assertion.md) | `emb.h` | Check internal conditions. When diagnostic output is enabled, report the source location and failed expression. |
| [Intrusive list](docs/03-utilities/list.md) | `emb_list.h` | Insert, move, and remove nodes. Retrieve the object that contains a node. |
| [Fixed-capacity FIFO](docs/03-utilities/fifo.md) | `emb_fifo.h` | Read or write one or more elements, peek at the oldest element, query queue status, and reset the queue. |
| [Button timing](docs/04-components/button.md) | `emb_config.h` | Button timing parameters for scan period, debounce, click, double-click, and long-press intervals. |

## Quick start

Save the following program as `logging.c` in the repository root. It prints a sample UART diagnostic sequence using the default `printf` backend. No board or UART connection is required.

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

Compile with GCC in GNU C11 mode.

```sh
gcc -std=gnu11 -Wall -Wextra -I. logging.c -o logging
```

With MinGW-w64, run `.\logging.exe` in PowerShell. On Linux, run `./logging`. The program prints four lines and exits with status `0`. The final `ERROR` message illustrates a failed transfer.

![Two INFO messages report UART readiness and a 48 MHz clock. WARN reports retry 1 of 3. ERROR reports transfer failure with code -5.](docs/pictures/logging.png)

<details>
<summary>Output without ANSI colors</summary>

For terminals that display escape sequences, add `-D__EMB_CONFIG_ANSI_COLOR_ENABLE__=0` to the build command.

![All four messages retain their level prefixes without color.](docs/pictures/logging-plain.png)

</details>

## Integration

Add the repository root to the compiler's include path. Keep [`emb_common.h`](emb_common.h), [`emb_arch_port.h`](emb_arch_port.h), and [`emb_config.h`](emb_config.h) alongside [`emb.h`](emb.h).

- **Diagnostics** — Include `emb.h`. On the target, initialize the output device before the first log call. Redirect `printf` or map `__EMB_PRINTF__` to a compatible function. For a literal message, use `emb_log_info("%s", "ready")`.
- **List** — Add [`utils/include`](utils/include/) to the include path. Include `<stddef.h>` before `emb_list.h` to make `offsetof` available to `emb_list_entry`.
- **FIFO** — Add [`utils/include`](utils/include/) to the include path and compile [`emb_fifo.c`](utils/source/emb_fifo.c). Bulk transfers can be partial. Check the returned **element count**, not a byte count. See the [FIFO example](docs/03-utilities/fifo.md#验证读写和复位).

### Compile-time configuration

Define the following macros in the build settings for all translation units, or edit their defaults in [`emb_config.h`](emb_config.h). Rebuild the application and library after changing the configuration.

| Macro | Default | Effect when set to `0` |
| --- | :---: | --- |
| `__EMB_CONFIG_LOG_ENABLE__` | `1` | Disables log calls and the default assertion output. |
| `__EMB_CONFIG_ANSI_COLOR_ENABLE__` | `1` | Removes color sequences from diagnostic output. |
| `__EMB_CONFIG_ASSERT_ENABLE__` | `1` | Disables assertion checks and skips evaluation of their arguments. |
| `__EMB_CONFIG_CRITICAL_ENABLE__` | `0` | Disables internal synchronization. Serialize all access to a shared FIFO externally. |

> [!IMPORTANT]
> Disabling logging leaves assertion checks enabled. A failed assertion can stop the current execution path without producing a message. Keep required operations outside log and assertion arguments.

For one producer and one consumer to access a FIFO concurrently, set `__EMB_CONFIG_CRITICAL_ENABLE__=1` and provide the [platform hooks](docs/01-guide/04-porting.md#4-保护共享对象). Serialize calls on the same side, including `peek` on the consumer side. Initialization and reset require exclusive access. The application must protect shared lists separately.

## Documentation

The [developer guide](docs/README.md) is available in Simplified Chinese.

[Module selection](docs/01-guide/01-introduction.md) · [GCC and Keil µVision setup](docs/01-guide/02-getting-started.md) · [Configuration reference](docs/01-guide/03-configuration.md) · [Porting guide](docs/01-guide/04-porting.md)

See the [changelog](CHANGELOG.md#100) for the release overview.

## Contributing

When [reporting an issue](https://github.com/ZayVionx/EmbEssentials/issues), include the target MCU, compiler version, build options, and a minimal reproducer. For [pull requests](https://github.com/ZayVionx/EmbEssentials/pulls), describe the change and how you verified it.

## License

EmbEssentials is licensed under the [Apache License 2.0](LICENSE).
