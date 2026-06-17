# `Yc::inplace_list<T,N>::max_size`

```C++
static constexpr size_type max_size()noexcept
```

返回容器可容纳的最大元素数。此值由模板参数 `N` 决定，在编译期确定。该函数为静态常量表达式，可在编译期求值。

## 参数

（无）

## 返回值

`N` — 容器可容纳的最大元素数。

## 复杂度

常数。

## 异常

（无）
