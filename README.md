# 🚀 LogStreamX — High-Performance Multithreaded Log Processing Engine

![C++](https://img.shields.io/badge/C%2B%2B-17-blue)
![Build](https://img.shields.io/badge/Compiler-g%2B%2B-success)
![Platform](https://img.shields.io/badge/Platform-Ubuntu%2022.04-orange)
![Concurrency](https://img.shields.io/badge/Concurrency-std::thread-purple)
![Optimization](https://img.shields.io/badge/Optimization-O2-red)
![Status](https://img.shields.io/badge/Project-Production%20Grade-success)

LogStreamX is a high-performance, multithreaded log processing engine built in modern C++.

It is designed to demonstrate scalable log analytics, parallel workload partitioning, and performance benchmarking on Linux systems.

---

# 📑 Table of Contents

- [Executive Summary](#-executive-summary)
- [Key Features](#-key-features)
- [Technology Stack](#-technology-stack)
- [Architecture Overview](#-architecture-overview)
- [Concurrency Design](#-concurrency-design)
- [Installation](#-installation)
- [Build Instructions](#-build-instructions)
- [Usage Guide](#-usage-guide)
- [Output](#-output)
- [Benchmark Mode](#-benchmark-mode)
- [JSON Export](#-json-export)
- [Project Structure](#-project-structure)
- [Engineering Concepts Demonstrated](#-engineering-concepts-demonstrated)
- [Future Enhancements](#-future-enhancements)
- [Author](#-author)
- [License](#-license)

---

# 📖 Executive Summary

LogStreamX processes large log files using multithreaded parallelism to maximize CPU utilization and improve throughput.

It implements:

- Thread-local aggregation
- Merge-phase result reduction
- Hardware concurrency detection
- Benchmark scaling mode
- Top-N IP ranking
- JSON export support
- Optimized compilation with `-O2`

This project demonstrates production-oriented systems programming techniques in C++.

---

# 🚀 Key Features

✔ Multithreaded log processing  
✔ Automatic CPU core detection  
✔ Parallel workload partitioning  
✔ Thread-local result aggregation  
✔ Merge-phase reduction  
✔ Top-N IP ranking  
✔ Benchmark scaling mode  
✔ JSON export support  
✔ CLI-based execution  
✔ Optimized build configuration  

---

# 🧰 Technology Stack

| Technology | Purpose |
|------------|----------|
| C++17 | Core programming language |
| STL | Data structures and algorithms |
| `std::thread` | Multithreading |
| `std::unordered_map` | Fast hash-based aggregation |
| `std::chrono` | Performance benchmarking |
| `std::thread::hardware_concurrency()` | CPU core detection |
| Ubuntu 22.04 | Development environment |
| g++ | Compilation |
| `-O2` | Compiler optimization |

---

# 🏗 Architecture Overview

LogStreamX follows a scalable parallel processing model:

1. Read log file into memory
2. Divide workload into chunks
3. Spawn worker threads
4. Each thread:
   - Parses log entries
   - Aggregates results locally
5. Merge all thread results
6. Output analytics and performance data

This mirrors MapReduce-style processing patterns used in distributed systems.

---

# ⚙️ Concurrency Design

Unlike naive multithreaded implementations, LogStreamX:

- Avoids global mutex bottlenecks
- Uses thread-local aggregation
- Performs a controlled merge phase

This significantly reduces lock contention and improves scalability.

### Why This Matters

Locking per log entry kills performance.

LogStreamX processes chunks independently and merges once — a production-level concurrency strategy.

---

# 💻 Installation

```bash
git clone https://github.com/yourusername/LogStreamX.git
cd LogStreamX
```

---

# 🛠 Build Instructions

Compile with:

```bash
g++ -std=c++17 src/*.cpp -Iinclude -pthread -O2 -o logstreamx
```

### Explanation

- `-std=c++17` → Modern C++ standard
- `-Iinclude` → Header file directory
- `-pthread` → Enable multithreading
- `-O2` → Compiler optimization
- `-o logstreamx` → Output executable

---

# 🚀 Usage Guide

### Standard Execution

```bash
./logstreamx sample.log 4 3
```

Arguments:

```
<logfile> [threads] [topN]
```

Example:

```
./logstreamx sample.log 8 5
```

- 8 threads
- Top 5 IP addresses displayed

---

# Output
<img width="960" height="1020" alt="Screenshot 2026-03-02 172114" src="https://github.com/user-attachments/assets/13e1d801-aa88-4160-9451-8911e7d92cdc" />

---
# 📊 Benchmark Mode

Measure scaling performance:

```bash
./logstreamx sample.log --benchmark
```

This runs the analyzer from:

```
1 thread → N CPU cores
```

Outputs execution time per thread count.

This demonstrates scalability and parallel efficiency.

---

# 📤 JSON Export

To extend functionality, LogStreamX supports structured JSON export.

Example future usage:

```
./logstreamx sample.log 8 5 --export results.json
```

This enables integration with:

- Monitoring systems
- Data pipelines
- Analytics dashboards

---

# 📁 Project Structure

```
LogStreamX/
│
├── src/
│   ├── main.cpp
│   └── LogStreamX.cpp
│
├── include/
│   └── LogStreamX.h
│
├── sample.log
└── README.md
```

---

# 🔬 Engineering Concepts Demonstrated

- Multithreading in C++
- Parallel workload partitioning
- Thread-local aggregation
- Merge-phase reduction
- Hash-based frequency analysis
- CPU-aware scaling
- Performance benchmarking
- CLI tool architecture
- Optimized compilation strategies

---

# 🏢 Industry Relevance

LogStreamX mirrors core ideas used in:

- Log aggregation pipelines
- DevOps tooling
- Backend observability systems
- Security monitoring (SIEM systems)
- Distributed data preprocessing
- Cloud infrastructure analytics

---

# 🚀 Future Enhancements

- Thread pool implementation
- Streaming file processing (no full memory load)
- Memory-mapped file support
- Lock-free data structures
- CMake build system
- Docker containerization
- GitHub Actions CI
- Real-time monitoring mode

---

# 👨‍💻 Author

Katlego

---

# 📜 License

MIT License
