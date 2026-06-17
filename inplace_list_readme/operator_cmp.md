# `Yc::operator==(Yc::inplace_list)`、`Yc::operator!=(Yc::inplace_list)`

```C++
template<class T, size_t N>
bool operator==(const inplace_list<T, N>& l, const inplace_list<T, N>& r); //(1)
```

```C++
template<class T, size_t N>
bool operator!=(const inplace_list<T, N>& l, const inplace_list<T, N>& r); //(2)
```

比较两个 `inplace_list` 的内容。

- (1) 若 `l` 和 `r` 含有相同数量的元素，且对于每一对对应位置， `l[i] == r[i]` 为 `true` ，则返回 `true` ，否则返回 `false` 。
- (2) 等价于 `!(l == r)` 。

使用元素的 `operator==` 进行比较。

## 参数

||||
|-:|-|:-|
|`l, r`|-|要比较内容的 `inplace_list`|

## 返回值

两个链表是否含有相同顺序的相等元素。

## 复杂度

与 `std::min(l.size(), r.size())` 成正比。

## 异常

元素的 `operator==` 可能抛出异常。

> **请注意**：此函数尚未实现。当前版本未提供 `operator==` 和 `operator!=` 非成员函数。未来版本将补充此函数以完全满足[_容器 (Container)_](https://zh.cppreference.com/w/cpp/named_req/Container)要求。
