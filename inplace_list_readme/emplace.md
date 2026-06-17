# `Yc::inplace_list<T,N>::emplace`

```C++
template<class... Args>
iterator emplace(const_iterator it, Args&&... args);
```

在 `it` 所指代的元素之前原位构造一个新元素。将实参 `args...` 作为 [`std::forward<Args>(args)...`](https://zh.cppreference.com/w/cpp/utility/forward) 转发给构造函数。 `args...` 可以直接或间接地指代 `*this` 中的值。

任何既有的迭代器和元素引用都不会失效。

## 参数

||||
|-:|-|:-|
|`it`|-|将在其之前构造新元素的迭代器|
|`args`|-|转发给元素构造函数的实参|

### 类型要求

- `T`（元素类型） 必须满足[_可就位构造 (EmplaceConstructible)_](https://zh.cppreference.com/w/cpp/named_req/EmplaceConstructible) 。

## 返回值

指向被构造的元素的迭代器。

## 复杂度

常数。

## 异常

如果 `size() == N` ，则抛出 [`std::bad_alloc`](https://zh.cppreference.com/w/cpp/memory/new/bad_alloc) 。

若抛出了异常（例如由构造函数），则保留 `inplace_list` 不修改，如同未曾调用过此函数（[强异常保证](https://zh.cppreference.com/w/cpp/language/exceptions)）。
