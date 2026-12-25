# Changelog

[English overview](README.md) · [简体中文概览](README.zh-CN.md) · [Developer guide](docs/README.md)

## 1.0.0

Initial release of EmbEssentials, a modular C library for embedded systems.

### Core

- Added configurable leveled logging and runtime assertions.
- Added compiler and architecture portability definitions with optional platform critical-section hooks.

### Utilities

- Added an intrusive circular doubly linked list.
- Added a fixed-capacity FIFO for caller-provided, fixed-size element storage. Supports single and bulk transfers, peek, skip, status queries, and reset. Bulk operations report the number of elements transferred and preserve unread data when full.
- Added optional single-producer/single-consumer synchronization for FIFO operations. Protection is disabled by default; initialization and reset require exclusive access.

### Components

- Added configurable button timing parameters for scan period, debounce, click, double-click, and long-press intervals.

### Documentation

- Added English and Simplified Chinese overviews, integration guides, API usage examples, and platform porting guidance.
