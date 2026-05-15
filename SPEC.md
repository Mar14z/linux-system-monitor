# Linux System Monitor - SPEC.md

> 详细技术规格文档

## 1. 概述

### 1.1 项目信息

| 属性 | 内容 |
|------|------|
| 项目名称 | SysMonitor |
| 项目类型 | Linux系统监控工具 |
| 编程语言 | C (核心) + Python (辅助脚本) |
| 目标平台 | Linux (x86_64, ARM) |
| 许可证 | MIT |
| 最低内核版本 | 2.6+ |

### 1.2 项目目标

1. 掌握Linux系统编程核心技能
2. 理解进程调度与内存管理机制
3. 实现高性能实时数据采集
4. 为机器人实时控制系统积累经验

---

## 2. 功能规格

### 2.1 核心功能

#### 2.1.1 CPU监控

**功能列表**：

| 功能 | 优先级 | 状态 | 说明 |
|------|--------|------|------|
| CPU总使用率 | P0 | 待开发 | 百分比显示 |
| 每核心使用率 | P0 | 待开发 | 支持到16核 |
| CPU温度 | P1 | 待开发 | 需thermal_zone支持 |
| CPU频率 | P1 | 待开发 | 当前/最小/最大 |
| 进程CPU排行 | P0 | 待开发 | Top 10 |
| 负载均值 | P1 | 待开发 | 1/5/15分钟 |

**数据源**：
- `/proc/stat` - CPU时间统计
- `/proc/cpuinfo` - CPU信息
- `/sys/devices/system/cpu/` - 频率
- `/sys/class/thermal/` - 温度

#### 2.1.2 内存监控

**功能列表**：

| 功能 | 优先级 | 状态 | 说明 |
|------|--------|------|------|
| 物理内存使用率 | P0 | 待开发 | 百分比+数值 |
| Swap使用率 | P0 | 待开发 | 包含统计 |
| 内存分类统计 | P1 | 待开发 | Cached/Buffer/Shared |
| 进程内存排行 | P0 | 待开发 | Top 10 |
| 高内存告警 | P2 | 待开发 | 可配置阈值 |

**数据源**：
- `/proc/meminfo` - 内存信息
- `/proc/{pid}/status` - 进程内存

#### 2.1.3 磁盘监控

**功能列表**：

| 功能 | 优先级 | 状态 | 说明 |
|------|--------|------|------|
| 分区空间使用 | P0 | 待开发 | 所有挂载分区 |
| 磁盘I/O速率 | P1 | 待开发 | Read/Write MB/s |
| I/O使用率 | P2 | 待开发 | 百分比 |
| inode使用率 | P2 | 待开发 | 防止inode耗尽 |

**数据源**：
- `/proc/diskstats` - 磁盘统计
- `/proc/self/mounts` - 挂载点
- `df` 命令

#### 2.1.4 网络监控

**功能列表**：

| 功能 | 优先级 | 状态 | 说明 |
|------|--------|------|------|
| 网卡流量速率 | P0 | 待开发 | RX/TX MB/s |
| TCP连接数 | P1 | 待开发 | 按状态分类 |
| UDP连接数 | P1 | 待开发 | 统计 |
| 网络错误统计 | P2 | 待开发 | 错误/丢包 |
| 活跃连接列表 | P2 | 待开发 | Top连接 |

**数据源**：
- `/proc/net/dev` - 网卡流量
- `/proc/net/tcp` - TCP连接
- `/proc/net/udp` - UDP连接

#### 2.1.5 进程监控

**功能列表**：

| 功能 | 优先级 | 状态 | 说明 |
|------|--------|------|------|
| 进程列表 | P0 | 待开发 | PID/Name/CPU/Mem |
| 进程状态 | P0 | 待开发 | R/S/Z等 |
| 进程树 | P1 | 待开发 | 父子关系 |
| 信号发送 | P2 | 待开发 | kill命令封装 |
| 进程终止 | P2 | 待开发 | 安全终止 |

**数据源**：
- `/proc/{pid}/stat` - 进程状态
- `/proc/{pid}/cmdline` - 命令行
- `/proc/{pid}/fd/` - 文件描述符

### 2.2 扩展功能

| 功能 | 优先级 | 状态 | 说明 |
|------|--------|------|------|
| Web界面 | P2 | 待开发 | HTTP服务器 |
| 数据导出 | P2 | 待开发 | JSON/CSV格式 |
| 历史数据 | P2 | 待开发 | SQLite存储 |
| 远程监控 | P3 | 待开发 | 客户端/服务器模式 |

---

## 3. 技术规格

### 3.1 编译要求

```
编译器: GCC 7.0+
标准: C11 (ISO/IEC 9899:2011)
警告级别: -Wall -Wextra -Wpedantic
优化: -O2
```

### 3.2 依赖

**必需（标准库）**：
- libc
- libpthread
- libm

**可选**：
- libncurses (TUI界面)
- libcurl (远程报告)

### 3.3 性能目标

| 指标 | 目标值 |
|------|--------|
| CPU占用 | < 1% |
| 内存占用 | < 5MB |
| 数据采集延迟 | < 10ms |
| 界面刷新率 | 1 Hz |
| 并发支持 | 16核+ |

---

## 4. 接口规格

### 4.1 命令行接口

```bash
sysmonitor [OPTIONS]

OPTIONS:
    -h, --help              显示帮助
    -v, --version           显示版本
    -c, --cpu               CPU信息
    -m, --mem               内存信息
    -d, --disk              磁盘信息
    -n, --net               网络信息
    -p, --process           进程信息
    -w, --watch             实时监控模式
    -i, --interval SEC      刷新间隔（默认1秒）
    -t, --top N             显示Top N
    -s, --sort FIELD        排序字段
    -o, --output FILE       输出到文件
    -f, --format FORMAT     输出格式 (text/json/csv)
    --web                    启动Web界面
    --port PORT             Web端口 (默认8080)
    --daemon                后台运行
```

### 4.2 配置文件

位置: `~/.sysmonitor.conf` 或 `/etc/sysmonitor.conf`

```ini
[general]
refresh_interval = 1
history_size = 3600
log_level = info

[cpu]
enabled = true
show_per_core = true
show_temperature = true

[memory]
enabled = true
show_swap = true
warning_threshold = 90
critical_threshold = 95

[disk]
enabled = true
exclude_filesystems = tmpfs,devtmpfs,proc
warning_threshold = 85
critical_threshold = 95

[network]
enabled = true
interfaces = eth0,wlp2s0
warning_threshold = 80
critical_threshold = 95

[alert]
enabled = true
rules_file = /etc/sysmonitor/rules.conf
log_file = /var/log/sysmonitor/alert.log

[web]
enabled = false
port = 8080
bind_address = 0.0.0.0
auth_required = false
```

### 4.3 API接口 (Web)

```
GET /api/status          - 系统状态摘要
GET /api/cpu             - CPU信息
GET /api/memory          - 内存信息
GET /api/disk            - 磁盘信息
GET /api/network         - 网络信息
GET /api/processes       - 进程列表
GET /api/history?type=cpu&range=1h - 历史数据
```

---

## 5. 项目结构

```
sysmonitor/
├── src/
│   ├── collector/
│   │   ├── cpu_collector.c
│   │   ├── cpu_collector.h
│   │   ├── mem_collector.c
│   │   ├── mem_collector.h
│   │   ├── disk_collector.c
│   │   ├── disk_collector.h
│   │   ├── net_collector.c
│   │   ├── net_collector.h
│   │   └── process_collector.c
│   │   └── process_collector.h
│   │
│   ├── cache/
│   │   ├── ring_buffer.c
│   │   ├── ring_buffer.h
│   │   ├── data_cache.c
│   │   └── data_cache.h
│   │
│   ├── alert/
│   │   ├── rule_engine.c
│   │   ├── rule_engine.h
│   │   ├── notifier.c
│   │   ├── notifier.h
│   │   ├── threshold.c
│   │   └── threshold.h
│   │
│   ├── ui/
│   │   ├── cli_ui.c
│   │   ├── cli_ui.h
│   │   ├── tui.c
│   │   ├── tui.h
│   │   ├── web_server.c
│   │   └── web_server.h
│   │
│   ├── utils/
│   │   ├── parser.c
│   │   ├── parser.h
│   │   ├── string_utils.c
│   │   ├── string_utils.h
│   │   ├── time_utils.c
│   │   ├── time_utils.h
│   │   ├── log.c
│   │   ├── log.h
│   │   ├── config.c
│   │   └── config.h
│   │
│   └── main.c
│
├── include/
│   ├── sysmonitor.h
│   ├── collector.h
│   ├── types.h
│   └── utils.h
│
├── tests/
│   ├── test_cpu.c
│   ├── test_memory.c
│   ├── test_ring_buffer.c
│   └── test_integration.c
│
├── examples/
│   ├── basic_usage.c
│   └── custom_collector.c
│
├── docs/
│   ├── API.md
│   ├── CONFIG.md
│   └── ARCHITECTURE.md
│
├── Makefile
├── CMakeLists.txt
├── README.md
├── SPEC.md
├── LICENSE
├── .gitignore
└── sysmonitor.conf.example
```

---

## 6. 数据流

### 6.1 采集流程

```
1. 初始化阶段
   ├─ 读取配置文件
   ├─ 初始化Ring Buffer
   ├─ 创建采集线程
   └─ 初始化UI线程

2. 采集循环 (每1秒)
   ├─ CPU采集 → Ring Buffer
   ├─ 内存采集 → Ring Buffer
   ├─ 磁盘采集 → Ring Buffer
   ├─ 网络采集 → Ring Buffer
   ├─ 进程采集 → Ring Buffer
   └─ 告警检测

3. UI更新 (每1秒)
   ├─ 读取Ring Buffer
   ├─ 计算派生指标
   ├─ 渲染界面
   └─ 响应用户输入
```

### 6.2 线程模型

```
┌─────────────────────────────────────────┐
│                  主线程                   │
│  (初始化 + 信号处理 + UI渲染)            │
└─────────────────┬───────────────────────┘
                  │
    ┌─────────────┼─────────────┐
    │             │             │
    ▼             ▼             ▼
┌────────┐  ┌────────┐  ┌────────┐
│采集线程1│  │采集线程2│  │采集线程3│
│ CPU   │  │ 内存   │  │ 磁盘   │
└────────┘  └────────┘  └────────┘
    │             │             │
    └─────────────┼─────────────┘
                  │
                  ▼
        ┌─────────────────┐
        │   Ring Buffer    │
        │  (线程安全)     │
        └─────────────────┘
```

---

## 7. 错误处理

### 7.1 错误代码

```c
typedef enum {
    ERR_SUCCESS = 0,
    ERR_INVALID_ARG = 1,
    ERR_FILE_NOT_FOUND = 2,
    ERR_PERMISSION_DENIED = 3,
    ERR_OUT_OF_MEMORY = 4,
    ERR_THREAD_FAILED = 5,
    ERR_CONFIG_INVALID = 6,
    ERR_DEVICE_NOT_FOUND = 7,
    ERR_TIMEOUT = 8,
    ERR_UNKNOWN = 99
} error_code_t;
```

### 7.2 错误日志

```c
#define LOG_ERROR(fmt, ...) \
    log_message(LOG_LEVEL_ERROR, __FILE__, __LINE__, fmt, ##__VA_ARGS__)

#define LOG_WARN(fmt, ...) \
    log_message(LOG_LEVEL_WARN, __FILE__, __LINE__, fmt, ##__VA_ARGS__)

#define LOG_INFO(fmt, ...) \
    log_message(LOG_LEVEL_INFO, __FILE__, __LINE__, fmt, ##__VA_ARGS__)

#define LOG_DEBUG(fmt, ...) \
    log_message(LOG_LEVEL_DEBUG, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
```

---

## 8. 验收标准

### 8.1 功能验收

| 功能 | 验收条件 | 测试方法 |
|------|---------|---------|
| CPU监控 | 显示总使用率和每核心使用率 | 对比top命令 |
| 内存监控 | 显示总量/使用/可用/缓存 | 对比free命令 |
| 磁盘监控 | 显示所有分区使用率 | 对比df命令 |
| 网络监控 | 显示流量速率 | 对比sar -n DEV |
| 进程监控 | 显示Top10进程 | 对比ps aux |
| 告警功能 | 阈值触发时记录日志 | 人为触发 |
| 数据导出 | 生成正确JSON/CSV | 解析验证 |

### 8.2 性能验收

| 指标 | 验收条件 | 测试方法 |
|------|---------|---------|
| 启动时间 | < 500ms | time命令 |
| 内存占用 | < 5MB (空闲) | ps aux |
| CPU占用 | < 1% (空闲) | top |
| 采集延迟 | < 10ms | perf stat |
| 界面响应 | < 100ms | 人工感知 |

### 8.3 兼容性验收

| 平台 | 最低版本 | 测试状态 |
|------|---------|---------|
| Ubuntu | 18.04 | 待测试 |
| Debian | 10 | 待测试 |
| CentOS | 7 | 待测试 |
| Fedora | 30 | 待测试 |
| Arch | 最新 | 待测试 |
| Raspberry Pi OS | Buster | 待测试 |

---

## 9. 发布计划

| 版本 | 目标日期 | 特性 |
|------|---------|------|
| v1.0.0 | 2026-Q2 | 基础监控功能 |
| v1.1.0 | 2026-Q3 | TUI界面 |
| v1.2.0 | 2026-Q4 | Web界面 |
| v2.0.0 | 2027-Q1 | 数据持久化 |

---

## 10. 文档清单

- [x] README.md - 项目简介
- [x] SPEC.md - 技术规格
- [ ] docs/ARCHITECTURE.md - 架构文档
- [ ] docs/API.md - API文档
- [ ] docs/CONFIG.md - 配置文档
- [ ] docs/DEVELOPER.md - 开发指南
- [ ] docs/TROUBLESHOOTING.md - 故障排除

---

*最后更新: 2026-05-10*
