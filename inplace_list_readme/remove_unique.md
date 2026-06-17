# `Yc::inplace_list<T,N>::remove`、`Yc::inplace_list<T,N>::remove_if`、`Yc::inplace_list<T,N>::unique`

```C++
void remove(const T& value); //(1)
```

```C++
template<std::predicate<const T&> Pred>
void remove_if(Pred pred); //(2)
```

```C++
void unique(); //(3)
```

- (1) 移除所有等于 `value` 的元素。使用 `operator==` 进行比较。
- (2) 移除所有使谓词 `pred` 返回 `true` 的元素。
- (3) 从容器移除所有**连续**重复的元素。仅当 `operator==` 比较返回 `true` 时才移除，因此 `list.unique()` 并不强制要求容器完全唯一。

被移除元素的引用和迭代器会失效。

## 参数

||||
|-:|-|:-|
|`value`|-|要移除的元素的值|
|`pred`|-|若应对元素移除则返回 `true` 的一元谓词|

## 返回值

（无）

## 复杂度

与 `size()` 成正比。

## 异常

- (1) `operator==` 可能抛出异常。
- (2) `pred` 可能抛出异常。
- (3) `operator==` 可能抛出异常。
