# `Yc::inplace_list<T,N>::push_back`

```C++
reference push_back(const T& value); //(1)
```

```C++
reference push_back(T&& value); //(2)
```

将给定元素 `value` 追加到容器末尾。

- (1) 复制 `value` 到容器末尾。
- (2) 移动 `value` 到容器末尾。

等价于 `*insert(end(), value)` （或移动版）。

## 参数

||||
|-:|-|:-|
|`value`|-|要追加的元素值|

### 类型要求

- 要使用重载 (1) ， `T` 必须满足 [_可复制插入(CopyInsertable)_](https://zh.cppreference.com/w/cpp/named_req/CopyInsertable) 。
- 要使用重载 (2) ， `T` 必须满足 [_可移动插入(MoveInsertable)_](https://zh.cppreference.com/w/cpp/named_req/MoveInsertable) 。

## 返回值

指向被插入元素的引用。

## 复杂度

常数。

## 异常

如果 `size() == N` ，则抛出 [`std::bad_alloc`](https://zh.cppreference.com/w/cpp/memory/new/bad_alloc) 。
