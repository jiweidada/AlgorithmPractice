cmake_minimum_required(VERSION 3.16)

project(CodeProblems LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# 源码里可能有中文注释，MSVC 需要 /utf-8 避免编码告警/报错
if(MSVC)
    add_compile_options(/utf-8)
endif()

# ================================================================
#  怎么用（核心）：
#
#  整个工程只有一个可执行程序：code_problems
#  想测试哪个算法：
#    1. 在下面 ACTIVE_SOURCE 列表里，取消注释你想运行的那个 .cpp
#    2. 把其他 .cpp 都注释掉（每个 .cpp 自带 main，不能同时开两个）
#    3. 点右上角运行按钮即可，目标永远都是 code_problems，不用切换
#
#  新增算法：
#    1. 在对应分类文件夹新建 xxx.cpp（自带 main）
#    2. 在 ACTIVE_SOURCE 里加一行（默认注释状态）：
#         # 分类/xxx.cpp
#    3. 想测试时取消注释那一行，注释掉别的
#
#  ⚠️ 约定：
#    - 目标名必须是 ASCII，CMake 4.x 对中文目标名直接报错
#    - 工程路径、文件夹名、文件名不要用中文/空格（中文只写注释里）
# ================================================================

# 当前要测试的算法：取消注释一行 = 运行该算法（每次只保留一个）
set(ACTIVE_SOURCE
        SequentialList/src/SequentialList.cpp
        SequentialList/include/SequentialList.h


        SequentialList/test/test_stage.cpp

        # ---------- 链表类 linked_list ----------
#    linked_list/reverse_list.cpp        # 反转单链表（示例，当前激活）

    # ---------- 树类 tree ----------
    # tree/inorder.cpp                  # 中序遍历

    # ---------- 数学类 math ----------
    # math/fast_pow.cpp                 # 快速幂

    # ---------- 图/搜索类 graph ----------
    # graph/toposort.cpp                # 拓扑排序

    # ---------- 字符串 string ----------
#        string/字符组成判断.cpp
#        string/十六进制字符串最长连续1.cpp
#        "string/ 统计字符种类.cpp"
#        string/字符串中每个单词逐个翻转.cpp                  # 占位


)

add_executable(code_problems ${ACTIVE_SOURCE})
