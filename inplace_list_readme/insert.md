# `Yc::inplace_list<T,N>::insert`

```C++
iterator insert(const_iterator it, const T& value); //(1)
```

```C++
iterator insert(const_iterator it, T&& value); //(2)
```

```C++
iterator insert(const_iterator it, size_t n, const T& value); //(3)
```

```C++
template<std::input_iterator InputIt>
iterator insert(const_iterator it, InputIt first, InputIt last); //(4)
```

```C++
iterator insert(const_iterator it, std::initializer_list<T> il); //(5)
```

```C++
iterator insert_range(const_iterator it, std::ranges::input_range auto&& rg); //(6)
```

在 `it` 所指代的元素之前插入元素。

- (1,2) 在 `it` 之前插入 `value` 。
- (3) 在 `it` 之前插入 `n` 个 `value` 的副本。
- (4) 在 `it` 之前插入范围 `[first, last)` 中的元素。
- (5) 在 `it` 之前插入 `initializer_list` 中的元素。
- (6) 在 `it` 之前插入范围 `rg` 中的元素。

如果插入后的元素数量超过 `N` ，则抛出异常。

## 参数

||||
|-:|-|:-|
|`it`|-|将在其之前插入内容的迭代器|
|`value`|-|要插入的值|
|`n`|-|要插入的元素数量|
|`first, last`|-|要插入的元素范围|
|`il`|-|要插入的 `initializer_list`|
|`rg`|-|要插入的范围|

### 类型要求

- 要使用重载 (4) ， `InputIt` 必须满足 [_输入迭代器 (InputIterator)_](https://zh.cppreference.com/w/cpp/named_req/InputIterator) 。
- 要使用重载 (6) ， `rg` 必须满足 `std::ranges::input_range` 。

## 返回值

指向被插入的第一个元素的迭代器。若 `n == 0` 或范围为 `[first, first)` ，则返回的迭代器指代 `it` 原指代的元素。

## 复杂度

- (1,2) 常数。
- (3) 与 `n` 成正比。
- (4,5,6) 与范围长度成正比。

## 异常

如果插入后元素数量将超过 `N` ，则抛出 [`std::bad_alloc`](https://zh.cppreference.com/w/cpp/memory/new/bad_alloc) 。

对于重载 (4,5,6) ，若在插入过程中抛出异常，则已插入的元素会被回滚移除（[强异常保证](https://zh.cppreference.com/w/cpp/language/exceptions)）。
