# `Yc::inplace_list<T,N>::front`、`Yc::inplace_list<T,N>::back`

```C++
reference front()noexcept; //(1)
```

```C++
const_reference front()const noexcept; //(2)
```

```C++
reference back()noexcept; //(3)
```

```C++
const_reference back()const noexcept; //(4)
```

返回指向容器首元素或末元素的引用。在空容器上调用这些函数将导致[未定义行为](https://zh.cppreference.com/w/cpp/language/ub)。

## 参数

（无）

## 返回值

- (1,2) 指向首元素的引用。
- (3,4) 指向末元素的引用。

## 复杂度

常数。

## 异常

（无）
