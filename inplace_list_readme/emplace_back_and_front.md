# `Yc::inplace_list<T,N>::emplace_back`， `Yc::inplace_list<T,N>::emplace_front`

```C++
template<class... Args>
iterator emplace_back(Args&&... args); //(1)
```

```C++
template<class... Args>
iterator emplace_front(Args&&... args); //(2)
```

在链表末尾或起始原位构造一个新元素。将实参 `args...` 作为 [`std::forward<Args>(args)...`](https://zh.cppreference.com/w/cpp/utility/forward) 转发给构造函数。

- (1) 等价于 `emplace(end(), std::forward<Args>(args)...)` 。
- (2) 等价于 `emplace(begin(), std::forward<Args>(args)...)` 。

## 参数

||||
|-:|-|:-|
|`args`|-|转发给元素构造函数的实参|

### 类型要求

- `T`（元素类型） 必须满足[_可就位构造 (EmplaceConstructible)_](https://zh.cppreference.com/w/cpp/named_req/EmplaceConstructible) 。

## 返回值

指向被构造的元素的迭代器。

## 复杂度

常数。

## 异常

如果 `size() == N` ，则抛出 [`std::bad_alloc`](https://zh.cppreference.com/w/cpp/memory/new/bad_alloc) 。
