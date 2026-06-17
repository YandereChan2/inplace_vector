# `Yc::inplace_list<T,N>::begin`、`Yc::inplace_list<T,N>::cbegin`、`Yc::inplace_list<T,N>::end`、`Yc::inplace_list<T,N>::cend`、`Yc::inplace_list<T,N>::rbegin`、`Yc::inplace_list<T,N>::crbegin`、`Yc::inplace_list<T,N>::rend`、`Yc::inplace_list<T,N>::crend`

```C++
iterator begin()noexcept; //(1)
```

```C++
const_iterator begin()const noexcept; //(2)
```

```C++
const_iterator cbegin()const noexcept; //(3)
```

```C++
iterator end()noexcept; //(4)
```

```C++
const_iterator end()const noexcept; //(5)
```

```C++
const_iterator cend()const noexcept; //(6)
```

```C++
reverse_iterator rbegin()noexcept; //(7)
```

```C++
const_reverse_iterator rbegin()const noexcept; //(8)
```

```C++
const_reverse_iterator crbegin()const noexcept; //(9)
```

```C++
reverse_iterator rend()noexcept; //(10)
```

```C++
const_reverse_iterator rend()const noexcept; //(11)
```

```C++
const_reverse_iterator crend()const noexcept; //(12)
```

返回指向 `inplace_list` 首元素、末元素之后位置，或对应逆向迭代器。

- (1-3) 指向首元素的迭代器。若容器为空，则返回 `end()` / `cend()` 。
- (4-6) 指向末元素之后位置的迭代器。
- (7-9) 指向逆向首元素（即末元素）的逆向迭代器。若容器为空，则返回 `rend()` / `crend()` 。等价于 `std::make_reverse_iterator(end())` 。
- (10-12) 指向逆向末元素之后位置（即首元素之前位置）的逆向迭代器。等价于 `std::make_reverse_iterator(begin())` 。

`rbegin()` 与 `end()` 指代同一元素位置（在逆向视角下），`rend()` 与 `begin()` 指代同一元素位置（在逆向视角下）。递增 `rbegin()` 将向容器起始方向移动。

## 参数

（无）

## 返回值

对应方向的迭代器。

## 复杂度

常数。

## 异常

（无）
