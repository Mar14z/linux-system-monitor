# SysMonitor 学习计划

> 基于具身智能学习路径的阶段性项目
> 创建时间：2026-05-16

---

## 📅 学习路径总览

| 阶段 | 名称 | 优先级 | 预计时间 | 状态 |
|:----:|------|:------:|:--------:|:----:|
| 1 | 项目初始化和构建系统 | P0 | 1-2天 | ⏳ |
| 2 | 基础工具函数库 | P0 | 2-3天 | 📋 |
| 3 | 数据采集 - CPU模块 | P0 | 3-4天 | 📋 |
| 4 | 数据采集 - 内存模块 | P0 | 2-3天 | 📋 |
| 5 | 数据采集 - 磁盘模块 | P1 | 2-3天 | 📋 |
| 6 | 数据采集 - 网络模块 | P1 | 2-3天 | 📋 |
| 7 | 数据采集 - 进程模块 | P1 | 3-4天 | 📋 |
| 8 | 数据缓存层 | P1 | 2-3天 | 📋 |
| 9 | 命令行界面 | P1 | 2-3天 | 📋 |
| 10 | 配置管理系统 | P2 | 1-2天 | 📋 |
| 11 | 告警系统 | P2 | 2-3天 | 📋 |
| 12 | 文本界面（TUI） | P2 | 3-4天 | 📋 |
| 13 | Web服务接口 | P2 | 3-4天 | 📋 |

---

## 阶段1：项目初始化和构建系统 ⭐

### 目标
- 搭建项目骨架
- 掌握 Makefile 编写
- 理解 C 项目组织结构

### 知识点

#### 1.1 Makefile 基础
```makefile
# 基本语法
目标: 依赖
    命令（必须用 Tab 缩进）

# 示例
main.o: main.c
    gcc -c main.c -o main.o
```

#### 1.2 头文件保护宏
```c
#ifndef HEADER_NAME_H
#define HEADER_NAME_H

// 头文件内容

#endif
```

#### 1.3 项目目录结构
```
sysmonitor/
├── src/
│   ├── main.c
│   ├── collector/
│   ├── cache/
│   ├── alert/
│   ├── ui/
│   └── utils/
├── include/
├── tests/
├── Makefile
└── README.md
```

### 产出
- [ ] 创建目录结构
- [ ] 编写基础 Makefile
- [ ] 编译成功空的 main.c

### 验收标准
```bash
make clean && make
./sysmonitor --help
```

---

## 阶段2：基础工具函数库

### 目标
- 编写可复用的工具函数
- 统一代码风格
- 为后续开发打基础

### 知识点

#### 2.1 字符串工具
- `str_split()` - 按分隔符分割字符串
- `str_trim()` - 去除首尾空格
- `str_to_int()` / `str_to_double()` - 类型转换
- `str_starts_with()` / `str_ends_with()` - 字符串判断

#### 2.2 时间工具
- 获取当前时间戳：`time()`, `gettimeofday()`
- 时间格式化：`strftime()`
- 计算时间差：`timediff()`

#### 2.3 日志系统
- 日志级别：DEBUG < INFO < WARN < ERROR
- 输出到 stdout 或文件
- 支持不同日志级别过滤

### 产出
- `utils/string_utils.c/h`
- `utils/time_utils.c/h`
- `utils/log.c/h`

---

## 阶段3：CPU数据采集 ⭐⭐

### 目标
- 读取 /proc/stat 获取 CPU 信息
- 计算 CPU 使用率
- 支持多核心

### 知识点

#### 3.1 /proc 文件系统
Linux 内核提供的信息接口：
- `/proc/stat` - 系统统计信息
- `/proc/cpuinfo` - CPU 硬件信息
- `/proc/loadavg` - 负载均值

#### 3.2 /proc/stat 格式
```
cpu  user nice system idle iowait irq softirq steal guest guest_nice
```

#### 3.3 CPU 使用率计算
```
总时间 = user + nice + system + idle + iowait + irq + softirq + steal
空闲时间 = idle + iowait

使用率 = (总时间差 - 空闲时间差) / 总时间差 × 100%
```

### 产出
- `collector/cpu_collector.c/h`

### 验收标准
```bash
./sysmonitor -c
# 输出：CPU使用率: XX.X%
```

---

## 阶段4：内存数据采集

### 目标
- 读取 /proc/meminfo
- 计算内存使用率
- 区分不同类型内存

### 知识点

#### 4.1 /proc/meminfo 关键字段
```
MemTotal        - 总物理内存
MemFree         - 空闲内存
MemAvailable    - 可用内存（估算）
Buffers         - 缓冲区
Cached          - 缓存
SwapTotal       - Swap总量
SwapFree        - Swap空闲
```

#### 4.2 内存使用率
```
使用率 = (MemTotal - MemAvailable) / MemTotal × 100%
```

### 产出
- `collector/mem_collector.c/h`

---

## 阶段5：磁盘数据采集

### 目标
- 获取所有挂载分区
- 计算分区使用率
- 支持 I/O 统计

### 知识点

#### 5.1 获取挂载点
- 读取 `/proc/self/mounts`
- 或使用 `getmntent()`

#### 5.2 文件系统信息
使用 `statvfs()` 获取：
- `f_blocks` - 总块数
- `f_bfree` - 空闲块数
- `f_bavail` - 可用块数（普通用户）

### 产出
- `collector/disk_collector.c/h`

---

## 阶段6：网络数据采集

### 目标
- 读取网卡流量
- 统计 TCP/UDP 连接数
- 计算网络速率

### 知识点

#### 6.1 /proc/net/dev
```
Inter-|   Receive                                                |  Transmit
 face |bytes    packets errs drop fifo frame compressed multicast|bytes    packets errs drop fifo frame compressed colls carrier
    lo: ...
  eth0: ...
```

#### 6.2 /proc/net/tcp
解析 TCP 连接状态：
- LISTEN - 监听中
- ESTABLISHED - 已连接
- TIME_WAIT - 等待关闭

### 产出
- `collector/net_collector.c/h`

---

## 阶段7：进程数据采集

### 目标
- 列出所有进程
- 获取进程详细信息
- 支持排序和过滤

### 知识点

#### 7.1 /proc/{pid}/stat
进程状态文件，格式：
```
pid (comm) state ppid pgrp session tty_nr tpgid flags minflt cminflt majflt cmajflt utime stime ...
```

#### 7.2 进程状态码
- R - 运行中
- S - 可中断睡眠
- D - 不可中断睡眠
- Z - 僵尸
- T - 停止

### 产出
- `collector/process_collector.c/h`

---

## 阶段8：数据缓存层

### 目标
- 实现环形缓冲区
- 存储历史数据
- 支持多线程安全

### 知识点

#### 8.1 环形缓冲区原理
```
[数据1] [数据2] [数据3] ... [数据N]
  ↑                         ↑
 head                      tail
```

写入时 head 向前移动，覆盖旧数据。

#### 8.2 线程安全
使用 `pthread_mutex_t` 保护共享数据。

### 产出
- `cache/ring_buffer.c/h`
- `cache/data_cache.c/h`

---

## 阶段9：命令行界面

### 目标
- 完整的 CLI 工具
- 支持多种选项
- 多格式输出

### 知识点

#### 9.1 参数解析
使用 `getopt_long()` 解析：
```c
struct option options[] = {
    {"cpu", no_argument, NULL, 'c'},
    {"mem", no_argument, NULL, 'm'},
    {"help", no_argument, NULL, 'h'},
    {0, 0, 0, 0}
};
```

#### 9.2 输出格式
- 文本表格
- JSON
- CSV

### 产出
- 完整的 `sysmonitor` 命令行工具

---

## 阶段10-13：扩展功能

| 阶段 | 功能 | 说明 |
|:----:|------|------|
| 10 | 配置管理 | INI 文件解析，支持配置文件 |
| 11 | 告警系统 | 阈值告警，规则引擎 |
| 12 | TUI界面 | ncurses 图形界面 |
| 13 | Web服务 | HTTP API，JSON输出 |

---

## 🔑 核心知识点总结

### Linux 文件系统接口
```
/proc/stat        - CPU统计
/proc/meminfo     - 内存信息
/proc/diskstats   - 磁盘I/O
/proc/net/dev     - 网络流量
/proc/{pid}/stat  - 进程信息
```

### 编程模式
```
打开文件 → 读取内容 → 解析数据 → 关闭文件
```

### 性能目标
- CPU占用 < 1%
- 内存占用 < 5MB
- 数据采集延迟 < 10ms

---

## 📝 学习笔记

### ✅ 阶段1 已完成知识点

#### 1. 项目目录结构
```
sysmonitor/
├── src/            # 源代码
├── include/        # 头文件
├── tests/          # 测试代码
└── Makefile        # 构建脚本
```

**为什么需要标准目录结构？**
- 代码分类清晰，容易找到
- 便于团队协作
- 后期维护方便

#### 2. 头文件保护宏

**防止重复包含导致编译错误**

```c
#ifndef HEADER_NAME_H    // 如果没定义
#define HEADER_NAME_H    // 就定义它

// 头文件内容

#endif                   // 结束
```

**工作原理**：第一次包含会进入内容，再次包含时已定义所以跳过

#### 3. 宏定义

**给常量起有意义的名字**

```c
#define PROGRAM_NAME "sysmonitor"
#define MAX_PATH_LEN 256
```

| 写法 | 优点 |
|------|------|
| `256` | 无 |
| `MAX_PATH_LEN 256` | 含义清晰，易维护 |

#### 4. main 函数结构

```c
int main(int argc, char *argv[]) {
    // argc: 参数个数（包含程序名）
    // argv: 参数数组
    
    return 0;  // 0=正常退出，非0=错误
}
```

**示例**：
```bash
./sysmonitor -c -m
# argc = 3
# argv[0] = "./sysmonitor"  # 程序名
# argv[1] = "-c"            # 参数1
# argv[2] = "-m"            # 参数2
```

#### 5. 头文件引用方式

| 写法 | 含义 |
|------|------|
| `#include <stdio.h>` | 系统头文件（编译器自带） |
| `#include "myheader.h"` | 本地头文件（项目内） |
| `#include "../include/common.h"` | 相对路径引用 |

---

#### 6. 常见错误

| 错误 | 原因 | 修正 |
|------|------|------|
| `#include "stdio.h"` | 系统头文件用了本地引用 | 改用 `<stdio.h>` |
| `int main(int argr, ...)` | 参数名拼写错误 | 改为 `argc` 和 `argv` |
| 头文件找不到 | 路径错误 | 检查相对路径是否正确 |

---

**更新记录**：2026-05-16 完成阶段1基础部分

