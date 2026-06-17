# `Yc::inplace_list<T,N>::assign`

```C++
void assign(size_t n, const T& value); //(1)
```

```C++
template<std::input_iterator InputIt>
void assign(InputIt first, InputIt last); //(2)
```

```C++
void assign(std::initializer_list<T> il); //(3)
```

```C++
void assign_range(std::ranges::input_range auto&& rg); //(4)
```

替换容器的内容。

- (1) 以 `n` 个 `value` 的副本替换内容。
- (2) 以范围 `[first, last)` 中的元素替换内容。
- (3) 以 `initializer_list` 中的元素替换内容。
- (4) 以范围 `rg` 中的元素替换内容。

如果请求的元素数量超过 `N` ，则抛出异常。

## 参数

||||
|-:|-|:-|
|`n`|-|容器的新大小|
|`value`|-|用以初始化容器元素的值|
|`first, last`|-|要复制的元素范围|
|`il`|-|要复制的 `initializer_list`|
|`rg`|-|要复制的范围|

### 类型要求

- 要使用重载 (2) ， `InputIt` 必须满足 [_输入迭代器 (InputIterator)_](https://zh.cppreference.com/w/cpp/named_req/InputIterator) 。
- 要使用重载 (4) ， `rg` 必须满足 `std::ranges::input_range` 。

## 返回值

（无）

## 复杂度

- (1) 与 `n` 成正比。
- (2,3,4) 与范围长度成正比。

## 异常

如果请求的元素数量超过 `N` ，则抛出 [`std::bad_alloc`](https://zh.cppreference.com/w/cpp/memory/new/bad_alloc) 。
