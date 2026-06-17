# `Yc::inplace_list<T,N>::~inplace_list`

```C++
~inplace_list(); //(1) 当且仅当 std::is_trivially_destructible_v<T> 为 false 时定义
```

```C++
~inplace_list() = default; //(2) 当且仅当 std::is_trivially_destructible_v<T> 为 true 时定义
```

[析构函数](https://zh.cppreference.com/w/cpp/language/destructor)。 销毁保有的所有元素。调用各元素的析构函数。注意，若元素是指针，则不销毁所指向的对象。

当 `T` 满足 `std::is_trivially_destructible_v<T>` 时，析构函数为平凡的（重载 (2)），编译器可将其完全省略，此时 `inplace_list` 自身也被视为平凡可析构类型。

当 `T` 不满足该条件时（重载 (1)），析构函数逐一销毁容器中的每一个元素。语义上等价于 `std::destroy(begin(), end())` 。

## 复杂度

- (1) 与销毁的元素数量呈线性。
- (2) 常数（无操作）。

## 异常

（无）

> **请注意**：平凡析构函数的重载 (2) 尚未实现。当前版本中，无论 `T` 是否平凡可析构，均使用重载 (1) 的非平凡实现。未来版本将通过条件基类或 C++20 `requires` 子句引入此特性。
