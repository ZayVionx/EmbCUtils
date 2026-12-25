# 按键时序参数

[文档首页](../README.md) / 软件组件 / 按键

## 参数参考

所有时间均以毫秒（ms）为单位。默认值取自 `emb_config.h`，建议范围来自 Keil µVision 的配置向导（Configuration Wizard）标记。

| 配置宏 | 默认值（ms） | 向导范围（ms） | 用途 |
| --- | ---: | ---: | --- |
| `__EMB_CONFIG_BTN_SCAN_PERIOD_MS__` | 1 | 1–20 | 相邻两次按键扫描的目标间隔 |
| `__EMB_CONFIG_BTN_DEFAULT_DEBOUNCE_MS__` | 20 | 10–50 | 消抖所需的稳定时间 |
| `__EMB_CONFIG_BTN_DEFAULT_CLICK_MS__` | 30 | 20–1000 | 单次点击判定的最长时间 |
| `__EMB_CONFIG_BTN_DEFAULT_DOUBLE_CLICK_MS__` | 50 | 20–1000 | 两次点击归为双击的时间窗口 |
| `__EMB_CONFIG_BTN_DEFAULT_LONG_PRESS_MS__` | 1000 | 100–5000 | 持续按下达到长按条件的时间阈值 |
| `__EMB_CONFIG_BTN_DEFAULT_LONG_PRESS_REPEAT_MS__` | 500 | 10–2000 | 长按持续期间重复事件的目标间隔 |

## 选取参数时的注意事项

- 扫描周期应与计划使用的任务周期一致。取值不得为零。
- 使用[编译选项](../01-guide/03-configuration.md)覆盖默认值时，请逐项核对上表范围。编译器不会验证所有参数。
- 默认单击时间窗为 30 ms，双击时间窗为 50 ms。评估交互需求时，请结合扫描周期和目标输入设备调整时间窗。

---

上一篇 [侵入式双向循环链表](../03-utilities/list.md) · [返回目录](../README.md) · 相关文档 [编译期配置](../01-guide/03-configuration.md)
