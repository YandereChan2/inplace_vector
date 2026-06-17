# `Yc::inplace_list<T,N>::operator=`

```C++
inplace_list& operator=(const inplace_list& other); //(1) 当 std::is_trivially_copyable_v<T> 为 false 时定义
```

```C++
inplace_list& operator=(const inplace_list& other) = default; //(2) 当 std::is_trivially_copyable_v<T> 为 true 时定义（平凡复制赋值运算符）
```

```C++
inplace_list& operator=(inplace_list&& other); //(3) 当 std::is_trivially_copyable_v<T> 为 false 时定义
```

```C++
inplace_list& operator=(inplace_list&& other) = default; //(4) 当 std::is_trivially_copyable_v<T> 为 true 时定义（平凡移动赋值运算符）
```

```C++
inplace_list& operator=(std::initializer_list<T> il); //(5)
```

以其他数据源的内容替换 `*this` 的内容。

- (1) 拷贝赋值运算符。复制 `other` 中的元素到 `*this`。若 `other.empty()` 则清空当前内容；否则先对重叠部分执行复制赋值，再根据需要构造或擦除剩余元素。
- (2) 当 `T` 满足 `std::is_trivially_copyable_v<T>` 时，拷贝赋值运算符为平凡的（`= default`）。此时元素无需逐位析构再逐位构造，编译器可将整个赋值优化为逐位复制（`memcpy`），并使得 `inplace_list` 自身成为平凡可复制类型。
- (3) 移动赋值运算符。移动 `other` 中的元素到 `*this`。之后 `other` 处于合法但未指定的状态。
- (4) 当 `T` 满足 `std::is_trivially_copyable_v<T>` 时，移动赋值运算符为平凡的（`= default`）。
- (5) 以 `initializer_list` 中的元素替换内容。

平凡赋值运算符 (2) 和 (4) 成立的条件要求 `T` 同时满足平凡可析构、平凡可复制构造和平凡可复制赋值，这些条件可统一表达为 `std::is_trivially_copyable_v<T>`。

如果请求的元素数量超过 `N` ，则抛出异常。

## 参数

||||
|-:|-|:-|
|`other`|-|用作数据源的 `inplace_list`|
|`il`|-|用作数据源的 `initializer_list`|

## 返回值

`*this` 。

## 复杂度

- (1,3,5) 与 `other` 或 `il` 中元素的数量成正比。
- (2,4) 常数（逐位复制）。

## 异常

如果 `il` 的元素数量超过 `N` ，则抛出 [`std::bad_alloc`](https://zh.cppreference.com/w/cpp/memory/new/bad_alloc) 。

元素复制或移动可能产生别的异常。

> **请注意**：平凡的复制赋值运算符 (2) 和平凡的移动赋值运算符 (4) 尚未实现。当前版本中，无论 `T` 是否满足 `std::is_trivially_copyable_v<T>`，均使用重载 (1) 和 (3) 的非平凡实现。未来版本将通过条件基类或 C++20 `requires` 子句引入此特性。
