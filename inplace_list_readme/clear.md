# `Yc::inplace_list<T,N>::clear`

```C++
void clear()noexcept
```

销毁 `inplace_list` 内的所有元素。调用后 `size() == 0` 。

等价于 `erase(begin(), end())` 。

## 参数

（无）

## 返回值

（无）

## 复杂度

与元素数量成正比。

## 异常

（无）
