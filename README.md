# Linux 系统监控工具 - 项目规范

> 基于具身智能学习路径的阶段性项目

## 📋 项目概述

### 项目名称
**SysMonitor** - 轻量级 Linux 系统监控工具

### 项目目标
构建一个高性能、实时响应的 Linux 系统监控工具，掌握系统编程、多线程、进程通信等核心技能，为后续机器人实时控制系统打下基础。

### 技术栈
- **语言**: C (核心) + Python (工具脚本)
- **编译**: GCC + Make
- **依赖**: POSIX 标准库（无第三方依赖）
- **可选GUI**: ncurses / GTK

---

## 🎯 核心功能

### 1. CPU 监控

```
功能需求：
├─ 实时CPU使用率（按核心）
├─ CPU温度监控
├─ CPU频率监控
├─ 进程CPU占用排行
└─ CPU负载平均值（1/5/15分钟）
```

**数据来源**：
- `/proc/stat` - CPU时间统计
- `/proc/cpuinfo` - CPU信息
- `/sys/class/thermal/` - 温度数据
- `/proc/loadavg` - 负载均值

### 2. 内存监控

```
功能需求：
├─ 物理内存使用率
├─ 交换空间(Swap)使用率
├─ 内存类型（Cached/Buffer/Shared）
├─ 进程内存占用排行
└─ 内存泄漏检测（高阶）
```

**数据来源**：
- `/proc/meminfo` - 内存信息
- `/proc/{pid}/status` - 进程内存

### 3. 磁盘监控

```
功能需求：
├─ 磁盘空间使用率（按分区）
├─ 磁盘I/O读写速度
├─ 磁盘I/O使用率
├─ inode使用率
└─ 磁盘健康状态（SMART）
```

**数据来源**：
- `/proc/diskstats` - 磁盘统计
- `/proc/self/mounts` - 挂载点
- `df` 命令封装
- `smartctl` 命令（可选）

### 4. 网络监控

```
功能需求：
├─ 网卡流量（入/出速率）
├─ TCP/UDP连接数统计
├─ 网络错误统计
├─ 活跃连接列表
└─ 带宽使用峰值
```

**数据来源**：
- `/proc/net/dev` - 网卡流量
- `/proc/net/tcp` - TCP连接
- `/proc/net/udp` - UDP连接
- `/proc/net/sockstat` - 套接字统计

### 5. 进程监控

```
功能需求：
├─ 进程列表（PID/Name/CPU/Memory）
├─ 进程状态（Running/Sleeping/Zombie）
├─ 进程树（父子关系）
├─ 进程信号发送
├─ 进程优先级调整
└─ 进程资源限制
```

**数据来源**：
- `/proc/{pid}/stat` - 进程状态
- `/proc/{pid}/cmdline` - 启动命令
- `/proc/{pid}/fd/` - 文件描述符

### 6. 系统信息

```
功能需求：
├─ 操作系统版本
├─ 内核版本
├─ 运行时间（uptime）
├─ 登录用户统计
├─ 系统hostname
└─ 硬件信息摘要
```

---

## 🏗️ 系统架构

### 整体架构

```
┌─────────────────────────────────────────────────────────────┐
│                        SysMonitor                           │
├─────────────────────────────────────────────────────────────┤
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐        │
│  │  CLI界面    │  │  Web界面   │  │  TUI界面   │        │
│  │ (ncurses)  │  │  (CGI)     │  │  (命令行)   │        │
│  └──────┬──────┘  └──────┬──────┘  └──────┬──────┘        │
│         │                │                │                │
│         └────────────────┼────────────────┘                │
│                          ▼                                 │
│  ┌─────────────────────────────────────────────────────┐  │
│  │              数据采集层 (Collector)                   │  │
│  │  ┌────────┐ ┌────────┐ ┌────────┐ ┌────────┐       │  │
│  │  │CPU采集 │ │内存采集│ │磁盘采集│ │网络采集│       │  │
│  │  └────────┘ └────────┘ └────────┘ └────────┘       │  │
│  └──────────────────────┬──────────────────────────────┘  │
│                         ▼                                  │
│  ┌─────────────────────────────────────────────────────┐  │
│  │              数据缓存层 (Cache)                       │  │
│  │         共享内存 / Ring Buffer                        │  │
│  └──────────────────────┬──────────────────────────────┘  │
│                         ▼                                  │
│  ┌─────────────────────────────────────────────────────┐  │
│  │              告警引擎 (Alert Engine)                  │  │
│  │         阈值检测 / 趋势分析 / 通知发送               │  │
│  └─────────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────┘
```

### 核心模块

```
src/
├── collector/           # 数据采集模块
│   ├── cpu_collector.c      # CPU采集
│   ├── mem_collector.c     # 内存采集
│   ├── disk_collector.c     # 磁盘采集
│   ├── net_collector.c     # 网络采集
│   └── process_collector.c # 进程采集
│
├── cache/              # 数据缓存模块
│   ├── ring_buffer.c       # 环形缓冲区
│   └── data_cache.c       # 数据缓存
│
├── alert/              # 告警模块
│   ├── rule_engine.c       # 规则引擎
│   ├── notifier.c          # 通知发送
│   └── threshold.c          # 阈值管理
│
├── ui/                 # 界面模块
│   ├── cli_ui.c            # 命令行界面
│   ├── tui.c               # ncurses界面
│   └── web_server.c        # Web服务
│
├── utils/              # 工具模块
│   ├── parser.c            # 数据解析
│   ├── string.c            # 字符串处理
│   └── time_utils.c        # 时间工具
│
├── main.c              # 主程序入口
└── config.h            # 配置文件
```

### 数据流

```
/proc/* 文件系统
        │
        ▼
┌───────────────────┐
│  数据采集 (1s刷新) │
└─────────┬─────────┘
          │
          ▼
┌───────────────────┐
│  Ring Buffer缓存  │ ← 历史数据存储（最近N条）
└─────────┬─────────┘
          │
    ┌─────┴─────┐
    │           │
    ▼           ▼
┌───────┐   ┌───────────┐
│ 界面显示│   │ 告警检测  │
└───────┘   └─────┬─────┘
                  │
                  ▼
            ┌───────────┐
            │ 阈值检测   │
            │ 趋势分析   │
            └─────┬─────┘
                  │
                  ▼
            ┌───────────┐
            │ 通知发送   │ → 文件 / 邮件 / Webhook
            └───────────┘
```

---

## 📊 数据结构设计

### 基础数据结构

```c
// 时间戳
typedef struct {
    time_t timestamp;          // Unix时间戳
    unsigned long ms;          // 毫秒
} timestamp_t;

// CPU统计
typedef struct {
    timestamp_t ts;
    unsigned long user;        // 用户态时间
    unsigned long nice;        // 低优先级时间
    unsigned long system;      // 系统态时间
    unsigned long idle;       // 空闲时间
    unsigned long iowait;      // I/O等待
    unsigned long irq;         // 硬中断
    unsigned long softirq;     // 软中断
    double usage_percent;      // 使用率百分比
} cpu_stat_t;

// 内存统计
typedef struct {
    timestamp_t ts;
    unsigned long total;       // 总内存 (KB)
    unsigned long free;        // 空闲内存
    unsigned long available;   // 可用内存
    unsigned long buffers;     // 缓冲区
    unsigned long cached;      // 缓存
    unsigned long swap_total;  // Swap总量
    unsigned long swap_free;   // Swap空闲
    double usage_percent;      // 使用率
} mem_stat_t;

// 磁盘统计
typedef struct {
    timestamp_t ts;
    char device[64];           // 设备名
    unsigned long long read_bytes;
    unsigned long long write_bytes;
    unsigned long reads;        // 读请求数
    unsigned long writes;       // 写请求数
} disk_stat_t;

// 网络统计
typedef struct {
    timestamp_t ts;
    char iface[16];            // 网卡名
    unsigned long long rx_bytes;    // 接收字节
    unsigned long long tx_bytes;    // 发送字节
    unsigned long rx_packets;       // 接收包数
    unsigned long tx_packets;       // 发送包数
    unsigned long rx_errors;         // 接收错误
    unsigned long tx_errors;        // 发送错误
} net_stat_t;

// 进程信息
typedef struct {
    timestamp_t ts;
    pid_t pid;                 // 进程ID
    char name[256];            // 进程名
    char state;                // 状态
    unsigned long utime;       // 用户态时间
    unsigned long stime;       // 内核态时间
    long priority;             // 优先级
    unsigned long vsz;         // 虚拟内存大小
    unsigned long rss;         // 物理内存大小
    pid_t ppid;               // 父进程ID
} process_stat_t;
```

### 环形缓冲区

```c
// Ring Buffer - 存储历史数据
typedef struct {
    void **buffer;             // 数据指针数组
    size_t capacity;           // 容量
    size_t head;               // 头部索引
    size_t tail;               // 尾部索引
    size_t count;              // 当前数据量
    pthread_mutex_t lock;      // 读写锁
} ring_buffer_t;

// API接口
ring_buffer_t* ring_buffer_create(size_t capacity);
void ring_buffer_destroy(ring_buffer_t *rb);
int ring_buffer_push(ring_buffer_t *rb, void *data);
void* ring_buffer_pop(ring_buffer_t *rb);
void* ring_buffer_peek(ring_buffer_t *rb, size_t index);
size_t ring_buffer_count(ring_buffer_t *rb);
```

---

## 🔧 核心算法

### CPU使用率计算

```c
/**
 * 计算CPU使用率
 * 公式：(总CPU时间差 - 空闲时间差) / 总CPU时间差 * 100
 */
double calculate_cpu_usage(cpu_stat_t *curr, cpu_stat_t *prev) {
    // 计算总时间差
    unsigned long total_diff = 
        (curr->user - prev->user) +
        (curr->nice - prev->nice) +
        (curr->system - prev->system) +
        (curr->idle - prev->idle) +
        (curr->iowait - prev->iowait) +
        (curr->irq - prev->irq) +
        (curr->softirq - prev->softirq);
    
    // 计算空闲时间差
    unsigned long idle_diff = (curr->idle - prev->idle) + 
                                 (curr->iowait - prev->iowait);
    
    // 避免除零
    if (total_diff == 0) return 0.0;
    
    // 计算使用率
    return 100.0 * (1.0 - (double)idle_diff / total_diff);
}
```

### 进程排序算法

```c
/**
 * 进程比较函数（用于qsort）
 * 支持多种排序方式
 */
int compare_process(const void *a, const void *b, int sort_by) {
    process_stat_t *pa = (process_stat_t*)a;
    process_stat_t *pb = (process_stat_t*)b;
    
    switch (sort_by) {
        case SORT_BY_CPU:
            return (pb->utime + pb->stime) - (pa->utime + pa->stime);
        case SORT_BY_MEMORY:
            return pb->rss - pa->rss;
        case SORT_BY_PID:
            return pa->pid - pb->pid;
        case SORT_BY_NAME:
            return strcmp(pa->name, pb->name);
        default:
            return 0;
    }
}

/**
 * 获取Top N进程
 */
process_stat_t* get_top_processes(int n, int sort_by) {
    process_stat_t *processes = malloc(sizeof(process_stat_t) * n);
    
    // 读取所有进程
    DIR *proc = opendir("/proc");
    struct dirent *entry;
    int count = 0;
    
    while ((entry = readdir(proc)) != NULL && count < n) {
        if (entry->d_type == DT_DIR && isdigit(entry->d_name[0])) {
            // 读取进程信息
            read_process_stat(entry->d_name, &processes[count]);
            count++;
        }
    }
    closedir(proc);
    
    // 排序
    qsort(processes, count, sizeof(process_stat_t), 
          (int(*)(const void*, const void*))compare_process);
    
    return processes;
}
```

### 网络速率计算

```c
/**
 * 计算网络速率（字节/秒）
 */
typedef struct {
    unsigned long long rx_bytes;
    unsigned long long tx_bytes;
    time_t timestamp;
} net_rate_t;

net_rate_t calculate_net_rate(net_stat_t *curr, net_stat_t *prev) {
    net_rate_t rate;
    
    // 时间差（秒）
    double time_diff = difftime(curr->ts.timestamp, prev->ts.timestamp);
    if (time_diff <= 0) time_diff = 1.0;
    
    // 字节差
    unsigned long long rx_diff = curr->rx_bytes - prev->rx_bytes;
    unsigned long long tx_diff = curr->tx_bytes - prev->tx_bytes;
    
    // 计算速率
    rate.rx_bytes = (unsigned long long)(rx_diff / time_diff);
    rate.tx_bytes = (unsigned long long)(tx_diff / time_diff);
    
    return rate;
}

/**
 * 格式化速率显示
 */
void format_rate(unsigned long long bytes_per_sec, char *output) {
    const char *units[] = {"B/s", "KB/s", "MB/s", "GB/s"};
    int unit_idx = 0;
    double rate = bytes_per_sec;
    
    while (rate >= 1024 && unit_idx < 3) {
        rate /= 1024;
        unit_idx++;
    }
    
    if (unit_idx == 0) {
        snprintf(output, 64, "%.0f %s", rate, units[unit_idx]);
    } else {
        snprintf(output, 64, "%.2f %s", rate, units[unit_idx]);
    }
}
```

---

## 📈 告警系统设计

### 告警规则

```c
// 告警规则
typedef struct {
    char name[64];             // 规则名称
    char metric[32];           // 指标名 (cpu/mem/disk/net)
    char condition[16];        // 条件 (> < >= <= ==)
    double threshold;          // 阈值
    int duration;              // 持续时间（秒）
    int severity;              // 严重程度 (1-5)
    int enabled;               // 是否启用
} alert_rule_t;

// 告警实例
typedef struct {
    time_t trigger_time;       // 触发时间
    alert_rule_t *rule;        // 对应规则
    double current_value;      // 当前值
    char message[256];         // 告警消息
} alert_t;

// 内置规则示例
alert_rule_t default_rules[] = {
    {"CPU_HIGH", "cpu", ">", 90.0, 60, 3, 1},      // CPU > 90% 持续60秒
    {"CPU_CRITICAL", "cpu", ">", 98.0, 30, 5, 1},  // CPU > 98% 持续30秒
    {"MEM_HIGH", "mem", ">", 90.0, 120, 3, 1},    // 内存 > 90% 持续120秒
    {"DISK_FULL", "disk", ">", 95.0, 0, 5, 1},    // 磁盘 > 95%
    {"NET_ERRORS", "net", ">", 100, 0, 4, 1},     // 网络错误 > 100
};
```

### 告警检测

```c
/**
 * 检查告警规则
 */
int check_alert(alert_rule_t *rule, double value, time_t duration) {
    int triggered = 0;
    
    switch (rule->condition[0]) {
        case '>':
            triggered = value > rule->threshold;
            break;
        case '<':
            triggered = value < rule->threshold;
            break;
        case '=':
            triggered = fabs(value - rule->threshold) < 0.01;
            break;
    }
    
    if (triggered && duration >= rule->duration) {
        return 1; // 触发告警
    }
    
    return 0;
}

/**
 * 告警处理
 */
void handle_alert(alert_t *alert) {
    // 记录日志
    log_alert(alert);
    
    // 发送通知
    if (config.notify_email) {
        send_email_alert(alert);
    }
    if (config.notify_webhook) {
        send_webhook(alert);
    }
    if (config.notify_file) {
        write_to_file(alert);
    }
}
```

---

## 🖥️ 界面设计

### TUI界面 (ncurses)

```
┌────────────────────────────────────────────────────────────────┐
│ SysMonitor v1.0                              [CPU: 23.5%] 14:32│
├────────────────────────────────────────────────────────────────┤
│ CPU [████████░░░░░░░░░░░░░░░░░░░] 23.5%                      │
│   Core 0: [████████████░░░░░░░░░░░░] 45.2%  2.4GHz  58°C     │
│   Core 1: [██████░░░░░░░░░░░░░░░░░░░] 21.1%  2.4GHz  55°C     │
│   Core 2: [███░░░░░░░░░░░░░░░░░░░░░░] 12.3%  2.4GHz  52°C     │
│   Core 3: [████░░░░░░░░░░░░░░░░░░░░░] 15.4%  2.4GHz  54°C     │
├────────────────────────────────────────────────────────────────┤
│ Memory [████████████████░░░░░░░░░] 62.3%                       │
│   Total: 16.0 GB  Used: 9.97 GB  Free: 5.84 GB  Cached: 2.1GB │
├────────────────────────────────────────────────────────────────┤
│ Disk  [████████░░░░░░░░░░░░░░░░░░░] 35.2%                       │
│   /dev/sda1  234GB/512GB  Read: 12.5MB/s  Write: 45.2MB/s     │
│   /dev/sdb1  89GB/256GB   Read: 0 B/s    Write: 2.1 MB/s      │
├────────────────────────────────────────────────────────────────┤
│ Network                    RX: 1.23 MB/s  TX: 456 KB/s         │
│   eth0: 1.23 MB/s ↓ 456 KB/s ↑  TCP: 234  UDP: 89            │
├────────────────────────────────────────────────────────────────┤
│ Top Processes                                                       │
│   PID    NAME          CPU%    MEM%    STATUS                    │
│   2345   chrome        25.3    12.4    Running                   │
│   1234   firefox       18.7    8.9     Running                   │
│   5678   node          12.1    4.2     Running                   │
├────────────────────────────────────────────────────────────────┤
│ [q]Quit [r]Refresh [s]Settings [a]Alerts [h]Help               │
└────────────────────────────────────────────────────────────────┘
```

### CLI命令行

```bash
# 实时监控模式
$ sysmonitor --watch --interval 1

# CPU详情
$ sysmonitor cpu --detailed

# 内存详情
$ sysmonitor mem --swap

# 磁盘详情
$ sysmonitor disk --io

# 网络详情
$ sysmonitor net --connections

# 进程排行
$ sysmonitor process --top 10 --sort cpu

# 告警配置
$ sysmonitor alert --list
$ sysmonitor alert --add --metric cpu --threshold 90 --condition ">" --duration 60

# 导出报告
$ sysmonitor report --format json --output report.json
$ sysmonitor report --format csv --output report.csv
```

### Web界面

```bash
# 启动Web服务（默认端口8080）
$ sysmonitor --web

# 自定义端口
$ sysmonitor --web --port 9000

# 启用认证
$ sysmonitor --web --auth
```

Web界面提供：
- 实时数据更新（WebSocket）
- 历史数据图表
- 告警历史
- 系统配置

---

## 📦 安装与部署

### 编译安装

```bash
# 下载源码
$ git clone https://github.com/yourname/sysmonitor.git
$ cd sysmonitor

# 编译
$ make

# 安装（需要root权限）
$ sudo make install

# 卸载
$ sudo make uninstall
```

### Makefile

```makefile
CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
LDFLAGS = -lm -lpthread -lncurses

SRC = $(wildcard src/**/*.c) src/*.c
OBJ = $(SRC:.c=.o)
BIN = sysmonitor

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(BIN)

install: $(BIN)
	install -Dm 755 $(BIN) $(PREFIX)/bin/sysmonitor
	install -Dm 644 sysmonitor.conf $(PREFIX)/etc/sysmonitor.conf

uninstall:
	rm -f $(PREFIX)/bin/sysmonitor
	rm -f $(PREFIX)/etc/sysmonitor.conf

.PHONY: all clean install uninstall
```

---

## 🧪 测试计划

### 单元测试

```bash
# 使用check框架
$ make test

# 测试覆盖
$ make coverage
```

### 压力测试

```bash
# 模拟高负载
$ stress --cpu 8 --io 4 --vm 4 --vm-bytes 1G --timeout 60s

# 监控输出
$ sysmonitor --watch --log stress_test.log
```

---

## 📚 学习要点

通过本项目，您将掌握以下技能：

### 系统编程
- [ ] Linux /proc 文件系统读取
- [ ] 系统调用（open, read, write, ioctl）
- [ ] 文件描述符操作
- [ ] 信号处理（signal）
- [ ] 定时器（alarm, setitimer）

### 并发编程
- [ ] 多线程创建与同步（pthread）
- [ ] 互斥锁（pthread_mutex）
- [ ] 读写锁（pthread_rwlock）
- [ ] 条件变量（pthread_cond）
- [ ] 无锁数据结构

### 性能优化
- [ ] CPU缓存友好设计
- [ ] 内存对齐
- [ ] I/O缓冲
- [ ] 高效数据组织

### 工程实践
- [ ] Makefile编写
- [ ] 代码架构设计
- [ ] 模块化编程
- [ ] 错误处理
- [ ] 日志系统

---

## 🔗 后续项目关联

本项目为具身智能学习路径的第一阶段，后续项目将在此基础上扩展：

### 阶段二：传感器数据采集
- 复用本项目的 Ring Buffer
- 扩展为多进程/多机器数据采集
- 添加时间同步机制

### 阶段三：ROS2机械臂控制
- 将本项目的多线程架构迁移到ROS2
- 实现实时数据可视化
- 添加控制指令下发通道

---

## 📝 更新日志

| 版本 | 日期 | 更新内容 |
|------|------|----------|
| 1.0.0 | 2026-05-10 | 初始版本，完成项目规范 |

---

## 📧 联系方式

- GitHub: https://github.com/yourname/linux-system-monitor
- 邮箱: yourname@example.com
