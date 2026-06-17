# `Yc::inplace_list<T,N>::inplace_list`

```C++
inplace_list()noexcept; //(1)
```

```C++
inplace_list(const inplace_list& other); //(2) 当 std::is_trivially_copy_constructible_v<T> 为 false 时定义
```

```C++
inplace_list(const inplace_list& other) = default; //(3) 当 std::is_trivially_copy_constructible_v<T> 为 true 时定义（平凡复制构造函数）
```

```C++
inplace_list(inplace_list&& other); //(4) 当 std::is_trivially_move_constructible_v<T> 为 false 时定义
```

```C++
inplace_list(inplace_list&& other) = default; //(5) 当 std::is_trivially_move_constructible_v<T> 为 true 时定义（平凡移动构造函数）
```

```C++
inplace_list(size_t n, const_reference t); //(6)
```

```C++
template<std::input_iterator InputIt>
inplace_list(InputIt first, InputIt last); //(7)
```

```C++
inplace_list(std::initializer_list<T> il); //(8)
```

```C++
inplace_list(std::from_range_t, std::ranges::input_range auto&& rg); //(9)
```

从各种数据源构造新 `inplace_list` 。

- (1) 默认构造函数。构造一个空的链表。
- (2) 复制构造函数。复制 `other` 的内容。先复制内部字节表示和元数据，再逐一复制构造元素。
- (3) 当 `T` 满足 `std::is_trivially_copy_constructible_v<T>` 时，复制构造函数为平凡的（`= default`），编译器可将其优化为逐位复制（`memcpy`），避免逐个元素调用复制构造函数。
- (4) 移动构造函数。转移 `other` 的内容。先复制内部字节表示和元数据，再逐一移动构造元素。之后 `other` 处于合法但未指定的状态。
- (5) 当 `T` 满足 `std::is_trivially_move_constructible_v<T>` 时，移动构造函数为平凡的（`= default`）。
- (6) 以 `n` 个 `t` 的副本填充链表。
- (7) 以范围 `[first, last)` 中的元素构造链表。
- (8) 以 `initializer_list` 中的元素构造链表。
- (9) 以 `std::from_range_t` 标签从范围构造链表。

如果请求的元素数量超过 `N` ，则抛出异常。

## 参数

||||
|-:|-|:-|
|`other`|-|要复制的 `inplace_list`|
|`n`|-|要构造的元素数量|
|`t`|-|用于初始化元素的值|
|`first, last`|-|要复制的元素范围|
|`il`|-|要复制的 `initializer_list`|
|`rg`|-|要复制的范围|

### 类型要求

- 要使用重载 (7) ， `InputIt` 必须满足 [_输入迭代器 (InputIterator)_](https://zh.cppreference.com/w/cpp/named_req/InputIterator) 。
- 要使用重载 (9) ， `rg` 必须满足 `std::ranges::input_range` 。

## 复杂度

- (1,3,5) 常数。
- (2,4) 与 `other` 中的元素数量成正比。
- (6) 与 `n` 成正比。
- (7,8,9) 与范围长度成正比。

## 异常

如果请求的元素数量超过 `N` ，则抛出 [`std::bad_alloc`](https://zh.cppreference.com/w/cpp/memory/new/bad_alloc) 。

构建元素可能产生别的异常。

> **请注意**：平凡的复制构造函数 (3) 和平凡的移动构造函数 (5) 尚未实现。当前版本中，无论 `T` 是否满足 `std::is_trivially_copy_constructible_v<T>` 或 `std::is_trivially_move_constructible_v<T>`，均使用重载 (2) 和 (4) 的非平凡实现。未来版本将通过条件基类或 C++20 `requires` 子句引入此特性。
