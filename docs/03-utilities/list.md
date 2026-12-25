# 侵入式双向循环链表

[文档首页](../README.md) / 通用工具 / 链表

把 `emb_list_t` 作为成员嵌入任务、定时器等对象，即可将对象加入链表。应用负责分配和释放宿主对象。从插入节点到摘除节点，宿主对象的地址必须保持不变。

**头文件与内联实现** [emb_list.h](../../utils/include/emb_list.h) · **公共依赖** [emb_common.h](../../emb_common.h)

## 头节点与宿主对象

头节点 `head` 是遍历的起点和终点，不承载业务数据。蓝色箭头表示后继指针 `next`，绿色箭头表示前驱指针 `prev`。

![空表中 head 的两个指针都指向自身。非空表沿 next 从 head 经 a.link、b.link 回到 head，沿 prev 反向遍历。](../pictures/list-links.png)

- 空表满足 `head.next == &head` 且 `head.prev == &head`。
- 非空表的首节点为 `head.next`，尾节点为 `head.prev`。
- 正向遍历在回到 `&head` 时结束。等待 `NULL` 会导致循环无法结束。
- 对任意已链接节点 `p`，应有 `p->next->prev == p` 和 `p->prev->next == p`。

## 接口参考

对于声明为 `emb_list_t head;` 的表头，先调用 `emb_list_init(&head)` 初始化。下表用 `ptHead` 表示表头指针，用 `ptNode` 表示节点指针。两者的类型均为 `emb_list_t *`，不得传入 `NULL`。所有操作函数均返回 `void`。

| 接口 | 调用前提 | 完成后的状态 |
| --- | --- | --- |
| `emb_list_init(ptNode)` | 新表头、新节点或已摘除的节点 | 前驱和后继均指向自身 |
| `emb_list_add_head(ptHead, ptNode)` | 目标表已初始化，节点未挂入任何表 | 节点成为首节点 |
| `emb_list_add_tail(ptHead, ptNode)` | 目标表已初始化，节点未挂入任何表 | 节点成为尾节点 |
| `emb_list_del_node(ptNode)` | 指针关系有效，节点不是表头 | 修复前后邻接关系，摘下的节点恢复自环 |
| `emb_list_move_head(ptHead, ptNode)` | 目标表已初始化，源节点可安全摘除 | 先摘除，再移到目标表首部 |
| `emb_list_move_tail(ptHead, ptNode)` | 目标表已初始化，源节点可安全摘除 | 先摘除，再移到目标表尾部 |

### 从节点获取宿主对象

`emb_list_entry(ptr, type, member)` 返回宿主对象的指针，类型为 `type *`。例如，若 `node` 指向任务的 `link` 成员，可用 `emb_list_entry(node, job_t, link)` 取得该任务。

在使用该宏的文件中显式包含 `<stddef.h>`。`ptr` 必须指向一个实际存在的 `type` 对象中的 `member` 成员。传入表头、错误类型或错误成员名都无法得到有效的宿主对象。

## 调整任务顺序并摘除已完成任务

示例将任务 `a`、`b` 和 `c` 依次插入表尾，再将 `c` 移到表头之后。遍历时摘除已完成的 `c` 和 `a`，确认仅剩 `b` 后再将其摘除。

```c
#include <stddef.h>
#include "emb_list.h"

typedef struct {
    bool done;
    emb_list_t link;
} job_t;

int main(void)
{
    emb_list_t head;
    job_t a = { .done = true };
    job_t b = { .done = false };
    job_t c = { .done = true };

    emb_list_init(&head);
    emb_list_add_tail(&head, &a.link);
    emb_list_add_tail(&head, &b.link);
    emb_list_add_tail(&head, &c.link);
    emb_list_move_head(&head, &c.link);

    if (head.next != &c.link || head.prev != &b.link) {
        return 1;
    }

    emb_list_t *node = head.next;
    while (node != &head) {
        emb_list_t *next = node->next;
        job_t *job = emb_list_entry(node, job_t, link);

        if (job->done) {
            emb_list_del_node(node);
        }
        node = next;
    }

    if (head.next != &b.link || head.prev != &b.link ||
        b.link.next != &head || b.link.prev != &head) {
        return 2;
    }

    emb_list_del_node(&b.link);
    return (head.next == &head && head.prev == &head) ? 0 : 3;
}
```

将示例保存为 `list.c`，从仓库根目录构建并运行。正常运行时没有日志，退出码为 `0`。

```powershell
gcc -std=gnu11 -Wall -Wextra -I. -Iutils/include list.c -o list.exe
.\list.exe
$LASTEXITCODE
```

> [!IMPORTANT]
> 摘除前先保存 `node->next`。`emb_list_del_node(node)` 会把 `node->next` 和 `node->prev` 都改为指向自身。如果删除后再读取后继，遍历就会停在原节点上。

退出码 `1` 表示移动后的首尾节点不符合预期，`2` 表示遍历摘除后剩余节点的链接异常，`3` 表示摘除最后一个节点后未恢复空表状态。

## 生命周期与并发

| 情况 | 正确处理 |
| --- | --- |
| 同一任务要同时进入两张表 | 在任务结构体中嵌入两个独立节点，用对应的成员名取回宿主对象 |
| 任务已在表中，需要调整位置 | 调用 `emb_list_move_head` 或 `emb_list_move_tail`，避免重复插入同一节点 |
| 准备释放、搬移或复用任务内存 | 先从所有链表摘除该对象的节点，再处理对象本身 |
| 其他任务或中断也会删除节点 | 对遍历和修改使用相同的同步策略。保存后继指针无法防止其他执行流释放对应对象 |

首次插入新节点时使用 `emb_list_add_head` 或 `emb_list_add_tail`。已知节点地址时，移动或摘除的时间复杂度为 O(1)。按业务条件查找节点通常需要遍历，最坏时间复杂度为 O(n)。

---

上一篇 [定长元素 FIFO](fifo.md) · [返回目录](../README.md) · 下一篇 [按键时序参数](../04-components/button.md)
