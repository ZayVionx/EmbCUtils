# 定长元素 FIFO

[文档首页](../README.md) / 通用工具 / FIFO

定长元素 FIFO 使用调用方提供的连续缓冲区。每个实例的元素大小和容量在初始化时确定。容量、长度和剩余空间均以**元素**为单位，存储空间以**字节**为单位。

**头文件** [emb_fifo.h](../../utils/include/emb_fifo.h) · **实现** [emb_fifo.c](../../utils/source/emb_fifo.c)

将仓库根目录和 `utils/include` 加入头文件搜索路径，包含 `emb_fifo.h` 并编译 `utils/source/emb_fifo.c`。单线程接入可直接运行[读写示例](#验证读写和复位)。任务和中断共享队列前，请先确认[并发限制](#并发限制)。

## 分配存储空间

为队列实例 `emb_fifo_t` 和缓冲区分别分配空间。用 `emb_fifo_cfg_t` 指定缓冲区起始地址、元素大小和容量。

| 配置成员 | 类型 | 调用方应满足的条件 |
| --- | --- | --- |
| `pchBuffer` | `uint8_t *` | 指向可写的连续存储区，队列使用期间地址保持有效 |
| `wElemBytes` | `uint32_t` | 单个元素的字节数，大于零，通常取 `sizeof(元素类型)` |
| `wFifoDepth` | `uint32_t` | 最多容纳的元素数，大于零，可用满全部槽位，无需为 2 的幂 |

最小缓冲区字节数为 `wElemBytes × wFifoDepth`。例如，保存 16 个 `uint16_t` 需要 32 字节缓冲区，另需为 `emb_fifo_t` 实例分配空间。结构体元素应使用 `sizeof` 计算，以计入对齐填充。

调用方负责检查缓冲区大小。若实际可用字节数为 `buffer_bytes`，先确认 `wElemBytes > 0`，再检查 `wFifoDepth <= buffer_bytes / wElemBytes`。初始化函数无法检测缓冲区过小的情况。

## 初始化

`bool emb_fifo_init(emb_fifo_t *ptThis, const emb_fifo_cfg_t *ptCFG)`

`ptThis` 指向待初始化的队列实例，`ptCFG` 指向配置对象。成功时，函数复制配置并将队列置空。缓冲区中的原始字节保持不变。

| 输入情况 | 开启断言 | 关闭断言 |
| --- | --- | --- |
| 实例、配置或缓冲区指针为空 | 触发断言 | 返回 `false` |
| 元素大小或容量为零 | 触发断言 | 返回 `false` |
| 所需字节数超过 `SIZE_MAX` | 返回 `false` | 返回 `false` |
| 上述检查均通过 | 返回 `true` | 返回 `true` |

初始化成功后，配置对象可以离开作用域。队列实例和缓冲区在使用期间必须保持有效。不要复制已初始化的实例：两个副本会共享缓冲区，却各自维护队列状态。

## 读写和复位

以下调用中，`fifo` 是已初始化的实例，`src` 和 `dst` 分别指向源和目标缓冲区，`n` 是请求传输的**元素数**。缓冲区应能容纳请求的全部元素，且不得与 FIFO 的底层存储区重叠。

| 调用 | 返回类型 | 行为 |
| --- | --- | --- |
| `emb_fifo_put(&fifo, src)` | `bool` | 将一个元素复制到队尾。成功返回 `true`；已满时返回 `false`，不覆盖旧元素 |
| `emb_fifo_get(&fifo, dst)` | `bool` | 复制并移除队首元素。成功返回 `true`；为空时返回 `false`，不修改目标缓冲区 |
| `emb_fifo_peek(&fifo, dst)` | `bool` | 与 `get` 相同，但不移除队首元素 |
| `emb_fifo_in(&fifo, src, n)` | `size_t` | 按源数组顺序写入，返回实际写入的元素数。队满时返回 `0` |
| `emb_fifo_out(&fifo, dst, n)` | `size_t` | 从队首依次复制并移除元素，返回实际读出的元素数。队空时返回 `0`，未写入的目标区域保持原值 |
| `emb_fifo_skip(&fifo, n)` | `size_t` | 不复制数据，丢弃队首最多 `n` 个元素，返回实际丢弃数 |
| `emb_fifo_reset(&fifo)` | `void` | 丢弃全部元素，保留配置，不擦除底层存储区。调用时必须独占实例 |

批量操作可能只完成一部分。例如，写入 5 个样本时只剩 2 个空位，`emb_fifo_in` 返回 `2`。若要重试，应从第 3 个样本开始，而不是重新发送整个数组。读取时只处理 `emb_fifo_out` 返回的元素数。无需读取数据时，可调用 `emb_fifo_skip` 丢弃队首元素；它最多丢弃当前长度，并返回实际丢弃数。

所有指针都必须有效。即使 `n == 0`，也要传入非空缓冲区指针，此时批量操作返回 `0`。传入空指针会触发运行时断言；关闭断言后，单元素操作返回 `false`，批量操作返回 `0`，复位直接返回。

## 状态查询

所有查询函数均接收指向已初始化实例的非空指针，参数类型为 `const emb_fifo_t *`。下表以容量为 16 的空队列为例。

| 查询接口 | 返回类型 | 含义 | 容量为 16 时的初始值 |
| --- | --- | --- | ---: |
| `emb_fifo_size(&fifo)` | `size_t` | 总容量 | `16` |
| `emb_fifo_len(&fifo)` | `size_t` | 已存元素数 | `0` |
| `emb_fifo_avail(&fifo)` | `size_t` | 剩余槽位数 | `16` |
| `emb_fifo_is_empty(&fifo)` | `bool` | 当前占用量为零 | `true` |
| `emb_fifo_is_full(&fifo)` | `bool` | 当前占用量等于容量 | `false` |

## 并发限制

默认 `__EMB_CONFIG_CRITICAL_ENABLE__=0`，库不提供内部同步。若多个任务或中断共享同一实例，应用必须串行化所有访问，包括状态查询。要让生产端与消费端并发执行，请设置 `__EMB_CONFIG_CRITICAL_ENABLE__=1` 并实现[平台临界区接口](../01-guide/04-porting.md#4-保护共享对象)。

| 操作 | 启用并正确移植临界区后的要求 |
| --- | --- |
| 生产端：`put`、`in` | 同一时刻只能有一个写入操作，可与消费端并发 |
| 消费端：`get`、`out`、`peek` | 同一时刻只能有一个消费端操作。即使 `peek` 不移除元素，也不能与另一个消费端操作重叠 |
| 状态查询 | 每次查询只返回一次快照。若两次调用之间队列发生变化，`len` 与 `avail` 的返回值之和不一定等于容量 |
| `init`、`reset` | 必须独占实例，不能与读写、查看队首或查询操作重叠 |

例如，串口接收中断负责写入、主循环负责读取，属于单生产者、单消费者（SPSC）模式。若另一个任务也要写入，应用必须将两个写入方的完整调用串行化。FIFO 的内部临界区只保护占用量，不包含数据复制。

## 验证读写和复位

将下面的程序保存为仓库根目录下的 `fifo.c`。示例先写入并取出一个元素，使下一次批量写入从缓冲区的第二个槽位开始。随后向容量为 16 的队列写入 17 个样本，检查跨越缓冲区末尾时的顺序和部分传输的返回值。

```c
#include "emb_fifo.h"

enum { CAPACITY = 16 };
static uint8_t storage[CAPACITY * sizeof(uint16_t)];
static emb_fifo_t fifo;

int main(void)
{
    const emb_fifo_cfg_t cfg = {
        .pchBuffer  = storage,
        .wElemBytes = sizeof(uint16_t),
        .wFifoDepth = CAPACITY
    };
    uint16_t src[CAPACITY + 1];
    uint16_t dst[CAPACITY + 1] = {0};
    uint16_t value = 0;
    for (size_t i = 0; i <= CAPACITY; ++i) {
        src[i] = (uint16_t)(i + 1);
    }

    if (!emb_fifo_init(&fifo, &cfg) || !emb_fifo_is_empty(&fifo) ||
        emb_fifo_size(&fifo) != CAPACITY || emb_fifo_avail(&fifo) != CAPACITY) {
        return 1;
    }
    if (!emb_fifo_put(&fifo, src) || !emb_fifo_peek(&fifo, &value) ||
        value != src[0] || emb_fifo_len(&fifo) != 1 ||
        !emb_fifo_get(&fifo, &value) || value != src[0]) {
        return 2;
    }

    size_t written = emb_fifo_in(&fifo, src, CAPACITY + 1);
    if (written != CAPACITY || !emb_fifo_is_full(&fifo) ||
        emb_fifo_put(&fifo, &src[written])) {
        return 3;
    }
    if (!emb_fifo_get(&fifo, &value) || value != src[0] ||
        !emb_fifo_put(&fifo, &src[written])) {
        return 4;
    }
    if (emb_fifo_out(&fifo, dst, CAPACITY + 1) != CAPACITY ||
        dst[CAPACITY] != 0 || !emb_fifo_is_empty(&fifo)) {
        return 5;
    }
    for (size_t i = 0; i < CAPACITY; ++i) {
        if (dst[i] != src[i + 1]) {
            return 6;
        }
    }
    if (!emb_fifo_put(&fifo, src) || !emb_fifo_peek(&fifo, &value) ||
        value != src[0]) {
        return 7;
    }
    emb_fifo_reset(&fifo);
    if (!emb_fifo_is_empty(&fifo) || emb_fifo_avail(&fifo) != CAPACITY) {
        return 8;
    }
    return 0;
}
```

从仓库根目录构建并运行：

```powershell
gcc -std=gnu11 -Wall -Wextra -Werror -I. -Iutils/include -D__EMB_CONFIG_ANSI_COLOR_ENABLE__=0 fifo.c utils/source/emb_fifo.c -o fifo.exe
.\fifo.exe
$LASTEXITCODE
```

默认启用日志时，初始化日志显示每个元素占 2 字节、容量为 16。示例取出样本 `1` 后补写样本 `17`，批量读出的值应依次为 `2` 到 `17`。**退出码 `0`** 表示所有检查通过。此示例在单线程中运行，不验证平台同步实现。

| 退出码 | 检查失败的位置 |
| ---: | --- |
| `1` | 初始化或初始容量 |
| `2` | 单元素读写或查看队首 |
| `3`、`4` | 部分写入、队满拒写或腾出空间后补写 |
| `5`、`6` | 部分读取、目标缓冲区尾部或元素顺序 |
| `7`、`8` | 读空后复用队列或复位 |

![FIFO 初始化成功，每个元素占 2 字节，容量为 16 个元素，进程退出码为 0。](../pictures/fifo-init.png)

<details>
<summary>查看开启 ANSI 颜色后的输出</summary>

![绿色 FIFO 初始化日志显示元素大小为 2 字节、容量为 16，下一行退出码为 0。](../pictures/fifo-init-ansi.png)

</details>

---

上一篇 [分级日志](../02-core/logging.md) · [返回目录](../README.md) · 下一篇 [侵入式双向循环链表](list.md)
