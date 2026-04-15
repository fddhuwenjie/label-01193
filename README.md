# 等价关系判断与计算程序

## How to Run

### Docker 启动
```bash
docker-compose up --build -d
docker exec -it equivalence-relation ./equivalence
```

### 本地启动
```bash
# 一键运行（自动检测并安装缺失依赖，可选行为）
./run.sh

# 跳过自动安装（已手动安装 cmake/make/g++ 时使用）
./run.sh --no-install

# 只构建，不运行
./run.sh --build-only

# 只运行已有构建产物（不重新构建）
./run.sh --run-only

# 手动构建
cd Backend
mkdir -p build && cd build
cmake ..
make
./equivalence
```

## 程序说明

本项目为纯命令行程序，不涉及网络端口或后台服务。

## 测试账号

本项目为命令行程序，无需账号。

### 测试输入示例
```
集合大小: 3 (支持范围: 1-25)
有序对个数: 4
有序对: (0,0) (1,1) (2,2) (0,1)
```

或使用文件输入：
```bash
./equivalence -f example_input.txt
```

### 期望输出示例

上述输入的完整终端输出：

```text
========================================
       等价关系判断与计算程序
========================================

请输入集合大小 n (1-25): 3
请输入有序对的个数: 4
请输入有序对 (格式: a b，每行一对):
0 0
1 1
2 2
0 1

【关系 R 的表示】
R = {(0,0), (0,1), (1,1), (2,2)}

【关系矩阵】
  0 1 2 
0 1 1 0 
1 0 1 0 
2 0 0 1 

【性质检测】
  自反性: ✓ 满足
  对称性: ✗ 不满足
  传递性: ✓ 满足

【结论】
R 不是等价关系

【最小等价关系】
包含 R 的最小等价关系 R' = {(0,0), (0,1), (1,0), (1,1), (2,2)}

【R' 诱导的划分】
A/R' = {{0, 1}, {2}}

【等价关系个数】
集合 A 上等价关系的个数（Bell数 B_3）= 5
```

## 题目内容

设 R 为有限集合 A 上的关系（n=|A|，**n 的取值范围为 1–25**），则编写程序实现如下问题： 
（1）试使用关系性质判断的等价条件（如：自反 、对称 、传递 ）判断关系 R 是否是等价关系？ 
（2）若 R 是等价关系，则求由 R 诱导的集合 A 的划分。 
（3）若 R 不是等价关系，则求包含 R 最小的等价关系。 
（4）求集合 A 上等价关系的个数（即 Bell 数 B_n，n≤25 时 B_n 在 `long long` 表示范围内）。 
编程语言： C++。 
评分要点：程序结构，函数调用层次，代码风格，程序正确性

---

## 项目介绍

### 功能特性

- 自反性、对称性、传递性检测
- 等价类划分计算
- 最小等价关系求解（自反闭包 + 对称闭包 + 传递闭包）
- Bell 数计算（动态规划）

### 算法说明

| 性质 | 定义 |
|------|------|
| 自反性 | ∀a∈A, (a,a)∈R |
| 对称性 | ∀a,b∈A, (a,b)∈R → (b,a)∈R |
| 传递性 | ∀a,b,c∈A, (a,b)∈R ∧ (b,c)∈R → (a,c)∈R |

- 传递闭包使用 Warshall 算法
- Bell 数使用 Bell 三角形动态规划

### 项目结构

```
Backend/
├── include/          # 头文件
│   ├── equivalence_relation.h
│   ├── bell_number.h
│   ├── input_validator.h
│   ├── input_reader.h
│   ├── file_io.h
│   ├── cli_parser.h
│   └── logger.h
├── src/              # 源文件
│   ├── main.cpp
│   ├── equivalence_relation.cpp
│   ├── bell_number.cpp
│   ├── input_validator.cpp
│   ├── input_reader.cpp
│   ├── file_io.cpp
│   ├── cli_parser.cpp
│   └── logger.cpp
├── CMakeLists.txt
└── Dockerfile
```

### 命令行参数

```
用法: ./equivalence [选项]

选项:
  -h, --help           显示帮助信息
  -f, --file <文件>    从文件读取输入
  -o, --output <文件>  输出结果到文件
  -l, --log-level      日志级别 (debug/info/warning/error)
```
