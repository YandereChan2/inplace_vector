# `Yc::inplace_list<T,N>::swap`、`Yc::swap(Yc::inplace_list)`

```C++
void swap(inplace_list& other)noexcept; //(1)
```

```C++
template<class T, size_t N>
void swap(inplace_list<T, N>& l, inplace_list<T, N>& r)noexcept; //(2)
```

交换两个 `inplace_list` 的内容。

- (1) 成员函数。交换 `*this` 与 `other` 的内容。通过交换内部字节表示实现，复杂度常数。
- (2) 非成员函数。执行 `l.swap(r)` 。此函数适用于[实参依赖查找(ADL)](https://zh.cppreference.com/w/cpp/language/adl)。

## 参数

||||
|-:|-|:-|
|`other`|-|要与之交换内容的 `inplace_list`|
|`l, r`|-|要交换内容的 `inplace_list`|

## 返回值

（无）

## 复杂度

常数。

## 异常

（无）

> **请注意**：此函数尚未实现。当前版本未提供 `swap` 成员函数和 `Yc::swap` 非成员函数。未来版本将补充此函数以完全满足[_容器 (Container)_](https://zh.cppreference.com/w/cpp/named_req/Container)要求。
