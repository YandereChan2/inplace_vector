# `Yc::inplace_list<T,N>::splice_self`

```C++
void splice_self(const_iterator target, const_iterator src)noexcept; //(1)
```

```C++
void splice_self(const_iterator target, const_iterator first, const_iterator last)noexcept; //(2)
```

在 `*this` 内部转移元素。

- (1) 将 `src` 所指代的元素移动到 `target` 所指代的元素之前。
- (2) 将范围 `[first, last)` 中的元素移动到 `target` 所指代的元素之前。

如果 `target == src` 或 `target == src + 1`（对 (1)），或 `target` 处于 `[first, last)` 中（对 (2)），则不会发生任何操作。

## 参数

||||
|-:|-|:-|
|`target`|-|目标位置，元素将移动至此位置之前|
|`src`|-|要移动的单个元素的位置|
|`first, last`|-|要移动的元素范围|

## 返回值

（无）

## 复杂度

- (1) 常数。
- (2) 与 `std::distance(first, last)` 成正比。

## 异常

（无）
