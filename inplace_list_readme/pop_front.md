# `Yc::inplace_list<T,N>::pop_front`

```C++
void pop_front()noexcept
```

移除容器的首元素。若容器为空，则行为[未定义](https://zh.cppreference.com/w/cpp/language/ub)。

等价于 `erase(begin())` 。

## 参数

（无）

## 返回值

（无）

## 复杂度

常数。

## 异常

（无）
