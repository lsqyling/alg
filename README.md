# CPP-ALG
**简介：算法和数据结构的训练项目，主要包括算法部分-oj，数据结构方面；以后会不断完善。**
## OJ部分
### pat | newcoder | alg-notes | leetcode
- 项目结构：  
[cpp_alg/oj](https://github.com/lsqyling/alg/tree/main/alg_notes)  
[cpp_alg/alg_notes](https://github.com/lsqyling/alg/tree/main/oj)
- 这是Online Judge算法方面的练习，主要包括浙大PAT 甲级和乙级，牛客网的基础算法，以及将要更新的清华的DS课程算法的Judge。  
- 每天会更新一些这方面的算法题目，感兴趣的朋友可以查看参考。
- alg_notes-算法笔记，胡凡主编，主要以题目的形式进行算法方面的讲解，包括树图动态规划等。
- leetcode-分专题练习，以左程云的教程为主，做leetcode巩固算法和数据结构。

## 编译模块开关

项目默认只编译 LeetCode 模块和它的测试，其余模块通过 CMake 选项按需开启：

| 选项 | 默认值 | 说明 |
| --- | --- | --- |
| `BUILD_LEETCODE` | `ON` | 编译 `oj/leetcode` 下的题解可执行文件 |
| `BUILD_TESTING` | `ON` | 编译并注册 LeetCode 的 CTest 测试 |
| `BUILD_ALG_NOTES` | `OFF` | 编译 `alg_notes` 模块 |
| `BUILD_OJ_PAT` | `OFF` | 编译 `oj/pat` 模块 |
| `BUILD_OJ_NOWCODER` | `OFF` | 编译 `oj/nowcoder` 模块 |
| `BUILD_OJ_LADDER` | `OFF` | 编译 `oj/ladder` 模块 |

只保留 LeetCode 和测试（默认配置）：

```bash
cmake -S . -B build -G Ninja
```

需要全部模块时：

```bash
cmake -S . -B build -G Ninja \
  -DBUILD_ALG_NOTES=ON -DBUILD_OJ_PAT=ON \
  -DBUILD_OJ_NOWCODER=ON -DBUILD_OJ_LADDER=ON
```

## 测试

LeetCode 题解使用 CTest 组织测试，测试文件位于 `tests/leetcode/`，每个专题一个
`<topic>_test.cpp`，其中的 `TEST_CASE` 使用对应题目的 LeetCode 官方样例作为数据。
一个 `TEST_CASE` 对应一个独立的 CTest 测试，测试默认按 LeetCode 题号升序注册和执行。

```bash
# 配置并构建项目（包含测试）
cmake -S . -B build -G Ninja
cmake --build build -j

# 运行全部测试
ctest --test-dir build --output-on-failure

# 按题号顺序运行全部 LeetCode 测试
ctest --test-dir build -L leetcode --output-on-failure

# 需要并行加速时可以加 -j（并行执行不保证严格按题号顺序）
ctest --test-dir build -L leetcode -j 4

# 按专题运行，例如只运行二叉树题解
ctest --test-dir build -R '^leetcode\.binarytree\.' --output-on-failure

# 查看测试列表
ctest --test-dir build -N -L leetcode
```

不需要构建测试时，可以在配置阶段传入 `-DBUILD_TESTING=OFF`。

### 继续做题时如何保持可测试

如果是在已有的题解文件中继续添加题目，只需要：

1. 在 `oj/leetcode/<topic>.cpp` 中新增题解命名空间。
2. 在 `tests/leetcode/<topic>_test.cpp` 中新增一个测试，测试名以**实际题号**开头，
   并位于行首：

```cpp
TEST_CASE(leetcode_1234_problem_name) {
    // 使用该题 LeetCode 官方样例作为输入和期望输出
    CHECK_EQ(SomeNamespace::Solution{}.solve(input), expected);
}
```

3. 只构建并运行这个专题：

```bash
cmake --build build --target leetcode_test_<topic> -j
ctest --test-dir build -R '^leetcode\.<topic>\.' --output-on-failure
```

如果是新增一个专题文件 `oj/leetcode/<new_topic>.cpp`，再新建
`tests/leetcode/<new_topic>_test.cpp`：

```cpp
#define main <new_topic>_original_main
#include "../../oj/leetcode/<new_topic>.cpp"
#undef main
#include "../test_framework.hpp"
```

CMake 会自动发现新的测试文件并生成 `leetcode_test_<new_topic>`，不需要修改
`CMakeLists.txt`。测试文件改动后，下一次构建会自动重新配置并更新 CTest。

注意：

- CTest 按测试名开头的数字排序，所以测试名应写成 `leetcode_<实际题号>_...`；
  同一题有多个实现时加不同后缀即可（如 `_v2`）。
- 新题解文件如果包含自己的 `main()`，会被正常构建；如果不包含 `main()`，需要像
  `linklist1.cpp` 一样在 `oj/CMakeLists.txt` 的排除列表中跳过普通可执行文件构建，
  测试仍然可以正常包含它。
