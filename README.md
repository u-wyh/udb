# UDB

一个用于学习数据库内部机制的 C++17 关系型数据库。存储层包括磁盘页、缓冲池和 B+ 树，SQL 模块串联词法分析、解析、绑定、计划与执行。测试覆盖事务、并发与恢复路径。

## SQL 本地演示

需要 Linux、CMake 3.22+、Ninja 和支持 C++17 的编译器。在仓库根目录运行：

```sh
cmake -S . -B build -G Ninja
cmake --build build --target udb_sql_demo
demo_dir="$(mktemp -d)"
./build/udb_sql_demo "$demo_dir/books.udb"
```

示例创建一张图书表，写入两行，关闭并重新打开数据库，然后输出：

```text
1 | Database Systems
2 | Operating Systems
```

示例需要一个新的数据库路径。数据库文件与日志位于命令创建的临时目录中。

## 源码导航

| 位置 | 内容 |
| --- | --- |
| [src/](src/) · [include/udb/](include/udb/) | 页与索引、目录、事务、日志和恢复 |
| [src/sql/](src/sql/) | SQL 解析、查询计划与执行 |
| [examples/sql_demo.cpp](examples/sql_demo.cpp) | SQL 写入与重开验证示例 |
| [tests/](tests/) | 存储、SQL、约束与并发测试 |
| [持久化说明](docs/persistence.md) · [开发日志](docs/development_log.md) | API 生命周期和演进记录 |

运行测试可用 `cmake --build build` 和 `ctest --test-dir build --output-on-failure`。只构建程序和库时，在配置阶段传入 `-DBUILD_TESTING=OFF`。
