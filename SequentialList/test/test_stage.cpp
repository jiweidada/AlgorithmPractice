//
// Created by 15728 on 2026/8/28.
//


#include "../include/SequentialList.h"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <utility>

int main() {
    // 创建一个默认构造的顺序表。当前尚未实现动态内存阶段，
    // 因而它必定是一个容量为 0、没有任何有效元素的空表。
    SequentialList<int> list;

    // constList 是对同一个顺序表的只读引用。
    // 通过它调用函数时，只能选择带有成员函数 const 的重载版本。
    const SequentialList<int>& constList = list;

    // 第一阶段：空顺序表的基本状态。
    // 默认构造后，有效元素数量和容量都应为 0，并且应报告为空。
    assert(list.size() == 0);
    assert(list.capacity() == 0);
    assert(list.empty());

    // 第二阶段：空表没有下标 0，访问它必须抛出 std::out_of_range。

    // 测试非 const 的 operator[]。
    bool caught = false;
    try {
        (void)list[0];
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);

    // 测试 const 的 operator[]。
    caught = false;
    try {
        (void)constList[0];
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);

    // 测试非 const 的 at()。
    caught = false;
    try {
        (void)list.at(0);
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);

    // 测试 const 的 at()。
    caught = false;
    try {
        (void)constList.at(0);
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);

    SequentialList<int> list_3(5);

    assert(list_3.size() == 0);
    assert(list_3.capacity() == 5);
    assert(list_3.empty());

    // 第四阶段：测试尾部插入。
    SequentialList<int> list_4;

    // 第一次插入时，容量从 0 自动扩容到 4。
    list_4.push_back(10);
    assert(list_4.size() == 1);
    assert(list_4.capacity() == 4);
    assert(list_4.at(0) == 10);

    // 第二次尾插不需要扩容。
    list_4.push_back(20);
    assert(list_4.size() == 2);
    assert(list_4.capacity() == 4);
    assert(list_4.at(1) == 20);

    // 在表头插入：10, 20 -> 5, 10, 20。
    list_4.insert(0, 5);
    assert(list_4.size() == 3);
    assert(list_4.at(0) == 5);
    assert(list_4.at(1) == 10);
    assert(list_4.at(2) == 20);

    // 在表尾插入：5, 10, 20 -> 5, 10, 20, 30。
    list_4.insert(list_4.size(), 30);
    assert(list_4.size() == 4);
    assert(list_4.at(3) == 30);

    // 在表中插入。当前容量已满，插入前会自动扩容到 8。
    // 5, 10, 20, 30 -> 5, 10, 15, 20, 30。
    list_4.insert(2, 15);
    assert(list_4.size() == 5);
    assert(list_4.capacity() == 8);
    assert(list_4.at(0) == 5);
    assert(list_4.at(1) == 10);
    assert(list_4.at(2) == 15);
    assert(list_4.at(3) == 20);
    assert(list_4.at(4) == 30);

    // 当前 size_ 为 5。下标 6 不能作为插入位置，应抛出异常。
    caught = false;
    try {
        list_4.insert(6, 100);
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);

    // 第五阶段：测试删除表尾元素。
    SequentialList<int> list_5;
    list_5.push_back(10);
    list_5.push_back(20);
    list_5.push_back(30);

    // 删除表尾的 30 后，只剩下 10、20。
    list_5.pop_back();
    assert(list_5.size() == 2);
    assert(list_5.at(0) == 10);
    assert(list_5.at(1) == 20);

    // 删除后下标 2 已无效，应抛出异常。
    caught = false;
    try {
        (void)list_5.at(2);
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);

    // 空表调用 pop_back() 应抛出异常。
    SequentialList<int> emptyList;
    caught = false;
    try {
        emptyList.pop_back();
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);

    // 测试删除指定下标的元素。
    SequentialList<int> eraseList;
    eraseList.push_back(10);
    eraseList.push_back(20);
    eraseList.push_back(30);
    eraseList.push_back(40);

    // 删除表头：10, 20, 30, 40 -> 20, 30, 40。
    eraseList.erase(0);
    assert(eraseList.size() == 3);
    assert(eraseList.at(0) == 20);
    assert(eraseList.at(1) == 30);
    assert(eraseList.at(2) == 40);

    // 删除表中：20, 30, 40 -> 20, 40。
    eraseList.erase(1);
    assert(eraseList.size() == 2);
    assert(eraseList.at(0) == 20);
    assert(eraseList.at(1) == 40);

    // 删除表尾：20, 40 -> 20。
    eraseList.erase(1);
    assert(eraseList.size() == 1);
    assert(eraseList.at(0) == 20);

    // 当前只有下标 0 有效，删除下标 1 应抛出异常。
    caught = false;
    try {
        eraseList.erase(1);
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);

    // 第七阶段：测试拷贝构造。
    SequentialList<int> original;
    original.push_back(10);
    original.push_back(20);

    // 用 original 创建 copy，两个对象应拥有不同的数组。
    SequentialList<int> copy(original);
    assert(copy.size() == 2);
    assert(copy.capacity() == original.capacity());
    assert(copy.at(0) == 10);
    assert(copy.at(1) == 20);

    // 修改副本后，原对象的同一位置不应改变。
    copy.at(0) = 100;
    assert(copy.at(0) == 100);
    assert(original.at(0) == 10);

    // 第八阶段：测试移动构造。
    SequentialList<int> moveSource;
    moveSource.push_back(10);
    moveSource.push_back(20);

    SequentialList<int> moveConstructed(std::move(moveSource));
    assert(moveConstructed.size() == 2);
    assert(moveConstructed.at(0) == 10);
    assert(moveConstructed.at(1) == 20);

    // 被移动的对象应重置为空表，仍可安全使用和析构。
    assert(moveSource.empty());
    assert(moveSource.capacity() == 0);

    // 测试移动赋值：目标对象原来的数组应被安全释放。
    SequentialList<int> moveAssigned;
    moveAssigned.push_back(99);
    moveAssigned = std::move(moveConstructed);

    assert(moveAssigned.size() == 2);
    assert(moveAssigned.at(0) == 10);
    assert(moveAssigned.at(1) == 20);
    assert(moveConstructed.empty());
    assert(moveConstructed.capacity() == 0);

    std::cout << "第八阶段：移动构造和移动赋值测试通过！\n";

    return 0;
}
