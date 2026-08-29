#pragma once

// 它提供 std::size_t，后面会用它表示顺序表的元素数量、容量和下标。
#include <cstddef>
// 提供稍后需要抛出的异常类型
#include <stdexcept>

template <typename T>
class SequentialList {
public:
    // 默认构造函数
    SequentialList() noexcept // 承诺不抛异常
        : data_(nullptr), size_(0), capacity_(0) {}

    // explicit 是 C++ 中的一个类型转换抑制关键字。它的核心作用是禁止编译器进行隐式类型转换，强制要求程序员必须“显式”地写出构造或转换。
    explicit SequentialList(std::size_t initialCapacity)
    : data_(initialCapacity == 0 ? nullptr : new T[initialCapacity]),
      size_(0),
      capacity_(initialCapacity) {

    }
    ~SequentialList() {
        delete[] data_;
    }

    // 返回有效元素数量。
    std::size_t size() const noexcept{
        return size_;
    }

    // 返回当前容量。
    std::size_t capacity() const noexcept{
        return capacity_;
    }

    // 判断 size_ 是否等于 0。
    bool empty() const noexcept {
        return size_ == 0;
    }

    T& operator[] (std::size_t index) {
        checkIndex(index);
        return data_[index];
    }

    // 最后的 const 修饰的是函数，不是返回值。
    const T& operator[] (std::size_t index) const {
        checkIndex(index);
        return data_[index];
    }

    T& at(std::size_t index) {
        return (*this)[index];//复用写好的[]  不用下界检查了
    }

    const T& at(std::size_t index) const{
        return (*this)[index];//复用写好的[]  不用下界检查了
    }

    // push_back()：尾部插入
    void push_back(const T& value) {
        if (size_ == capacity_) {
            grow();
        }
        data_[size_] = value;
        ++size_;
    }

    // insert()：指定位置插入
    void insert(std::size_t index, const T& value) {
        if (index > size_) {
            throw std::out_of_range("insert index out of range");
        }
        if (size_ == capacity_) {
            grow();
        }

        for (std::size_t i = size_;i>index ;i-- ) {
            data_[i] = data_[i-1];
        }
        // 写入新元素，并增加有效元素数量。
        data_[index] = value;
        ++size_;
    }

    // pop_back()：删除表尾元素
    void pop_back() {
        if (empty()) {
            throw std::out_of_range("pop_back on empty SequentialList");
        }

        --size_;
    }

    void erase(std::size_t index) {
        // 删除位置必须是已有元素的下标。
        checkIndex(index);

        // 从删除位置开始，把右侧元素向左覆盖。
        for (std::size_t i = index; i + 1 < size_; ++i) {
            data_[i] = data_[i + 1];
        }

        // 最后一个有效元素已被删除。
        --size_;
    }

    static constexpr std::size_t npos = static_cast<std::size_t>(-1);
    std::size_t find(const T& value) const {
        for (std::size_t i = 0; i < size_; ++i) {
            if (data_[i] == value) {
                return i;
            }
        }

        return npos;
    }

    void set(std::size_t index, const T& value) {
        checkIndex(index);
        data_[index] = value;
    }

    void clear() noexcept {
        size_ = 0;
    }

    SequentialList(const SequentialList& other)
    : data_(other.capacity_ == 0 ? nullptr : new T[other.capacity_]),
      size_(other.size_),
      capacity_(other.capacity_) {
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    SequentialList& operator=(const SequentialList& other) {
        // a = a 时无需做任何复制。
        if (this == &other) {
            return *this;
        }

        // 先申请新数组，并复制 other 的有效元素。
        T* newData =
            other.capacity_ == 0 ? nullptr : new T[other.capacity_];

        for (std::size_t i = 0; i < other.size_; ++i) {
            newData[i] = other.data_[i];
        }

        // 新数组准备完成后，再释放当前对象原来的数组。
        delete[] data_;

        // 当前对象接管新数组。
        data_ = newData;
        size_ = other.size_;
        capacity_ = other.capacity_;

        return *this;
    }

    SequentialList(SequentialList&& other) noexcept
    : data_(other.data_),
      size_(other.size_),
      capacity_(other.capacity_) {
        // other 已经交出数组，重置为空表。
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    SequentialList& operator=(SequentialList&& other) noexcept {
        // 自己移动给自己时，不需要处理。
        if (this == &other) {
            return *this;
        }

        // 当前对象原有的数组不再需要，先释放它。
        delete[] data_;

        // 接管 other 的数组和状态。
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;

        // other 已经交出数组，重置为空表。
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;

        return *this;
    }

private:
    T* data_; //动态数组首地址
    std::size_t size_; //有效元素数量
    std::size_t capacity_; //数组容量

    void checkIndex(std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("index out of range");
        }
    }
    // 扩容函数
    void grow() {
        const std::size_t newCapacity =
            capacity_ == 0 ? 4 : capacity_ * 2;

        T* newData = new T[newCapacity];
        // 复制旧数组中的有效元素：
        for (std::size_t i = 0; i < size_; ++i) {
            newData[i] = data_[i];
        }
        // 释放旧数组,让顺序表改用新数组，并记录新容量
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }
};
