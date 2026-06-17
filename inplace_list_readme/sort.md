# `Yc::inplace_list<T,N>::sort`

```C++
void sort(); //(1)
```

```C++
template<std::strict_weak_order<const T&, const T&> Compare>
void sort(Compare comp); //(2)
```

以升序排列元素。使用归并排序实现，排序是稳定的。等价于 `sort(std::less{})` 。

- (1) 使用 `operator<` 比较元素。
- (2) 使用 `comp` 比较元素。

## 参数

||||
|-:|-|:-|
|`comp`|-|比较函数对象，当第一个参数小于第二个参数时返回 `true` 。|

### 类型要求

- 对于 (1) ， `T` 必须满足 [_可小于比较 (LessThanComparable)_](https://zh.cppreference.com/w/cpp/named_req/LessThanComparable) 。
- 对于 (2) ， `Compare` 必须满足 `std::strict_weak_order<const T&, const T&>` 。

## 返回值

（无）

## 复杂度

O(N log N) 次比较，其中 N 为 `size()` 。

## 异常

比较操作可能抛出异常。若抛出异常，链表中的元素顺序未指定。
