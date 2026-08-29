# 手写顺序表（C++17）

这是一个用于学习动态数组、下标访问、扩容和对象拷贝/移动的 `SequentialList<T>`。

## 文件说明

- `include/SequentialList.h`：模板类的全部实现。
- `src/SequentialList.cpp`：暂时为空；模板实现放在头文件中，避免链接错误。
- `test/test_stage.cpp`：分阶段断言测试。

## 核心数据

```cpp
T* data_;                  // 动态数组首地址
std::size_t size_;         // 有效元素数量
std::size_t capacity_;     // 已申请的容量
```

始终满足：

```text
0 <= size_ <= capacity_
capacity_ == 0 时，data_ == nullptr
```

有效元素下标范围是 `[0, size_)`；插入位置范围是 `[0, size_]`。

## 已实现接口

| 功能 | 接口 |
| --- | --- |
| 构造与销毁 | 默认构造、指定容量构造、析构 |
| 状态查询 | `size()`、`capacity()`、`empty()` |
| 元素访问 | `operator[]`、`at()`，均会检查下标并在越界时抛出 `std::out_of_range` |
| 插入 | `push_back()`、`insert()` |
| 删除 | `pop_back()`、`erase()` |
| 查找与修改 | `find()`、`set()`、`clear()` |
| 拷贝 | 拷贝构造、拷贝赋值（深拷贝） |
| 移动 | 移动构造、移动赋值 |

`find()` 找不到元素时返回：

```cpp
SequentialList<T>::npos
```

## 扩容规则

容量不足时调用内部的 `grow()`：

```text
0  -> 4
4  -> 8
8  -> 16
...
```

扩容会申请新数组、复制有效元素、释放旧数组，再更新 `data_` 和 `capacity_`。

## 如何使用

在需要使用的 `.cpp` 文件中包含头文件：

```cpp
#include "SequentialList.h"
```

下面的示例演示创建、插入、访问、删除、查找和清空：

```cpp
SequentialList<int> list;

list.push_back(10);
list.push_back(20);
list.insert(1, 15);        // 10, 15, 20

list.erase(0);             // 15, 20
list.set(1, 200);          // 15, 200

if (list.find(200) != SequentialList<int>::npos) {
    // 找到了 200
}

list.clear();              // 清空元素，但保留已申请的容量
```

下标不合法时，`list.at(index)` 和 `list[index]` 会抛出 `std::out_of_range`。

需要复制或转移整个顺序表时：

```cpp
SequentialList<int> copy = list;            // 深拷贝：两份数据互不影响
SequentialList<int> moved = std::move(list); // 移动：moved 接管 list 的数组
```

使用 `std::move` 时，需要额外包含：

```cpp
#include <utility>
```

## 运行测试

在项目根目录执行：

```powershell
cmake --build cmake-build-debug
.\cmake-build-debug\code_problems.exe
```

当前测试已覆盖空表、越界访问、指定容量构造、插入与自动扩容、删除、拷贝构造，以及移动构造和移动赋值。

## 后续可补充的测试

建议继续补充 `find()`、`set()`、`clear()` 和拷贝赋值的测试。
