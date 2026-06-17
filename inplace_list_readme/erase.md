# `Yc::inplace_list<T,N>::erase`

```C++
iterator erase(const_iterator pos)noexcept; //(1)
```

```C++
iterator erase(const_iterator first, const_iterator last)noexcept; //(2)
```

从容器中移除元素。

- (1) 移除 `pos` 所指代的元素。
- (2) 移除范围 `[first, last)` 中的元素。

被移除元素的引用和迭代器会失效。其余迭代器和引用不受影响。

## 参数

||||
|-:|-|:-|
|`pos`|-|指向要移除的元素的迭代器|
|`first, last`|-|要移除的元素范围|

## 返回值

- (1) 指向被移除元素之后的元素的迭代器。若移除的是最后一个元素，则返回 `end()` 。
- (2) 指向被移除元素之后的元素的迭代器。若 `last == end()` ，则返回 `end()` 。

## 复杂度

- (1) 常数。
- (2) 与 `std::distance(first, last)` 成正比。

## 异常

（无）
