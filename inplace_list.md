# Yc::inplace_list

在文件 `"inplace_list.h"` 定义

```C++
template<
    class T,
    size_t N
>class inplace_list;
```

`Yc::inplace_list` 是原地存储的双向链表容器，满足[_容器 (Container)_](https://zh.cppreference.com/w/cpp/named_req/Container)、[_序列容器 (SequenceContainer)_](https://zh.cppreference.com/w/cpp/named_req/SequenceContainer)以及[_可逆容器 (ReversibleContainer)_](https://zh.cppreference.com/w/cpp/named_req/ReversibleContainer)的具名要求。其所有元素存储于对象内部的栈上缓冲区中，不会进行任何动态内存分配。容量在编译期固定为 `N` ，超出时将抛出 [`std::bad_alloc`](https://zh.cppreference.com/w/cpp/memory/new/bad_alloc) 。

作为序列容器，它支持双向迭代（含正向与逆向）、常数时间的首尾插入与删除、以及原位构造等全部序列容器操作。归并排序和 splice 等额外操作使得它适用于需要链表语义但不可接受堆分配的嵌入式或实时场景。

链表的节点通过偏移量（而非指针）链接，此设计使得 `inplace_list` 在复制整条链表时，仅需复制内部字节数组即可完成节点关系的复制，而对元素自身，仅需在其为平凡可复制时方才省去逐一复制构造。

## 模板参数

| | |
|-:|:-|
|`T`|元素的类型。 至少应当满足[_可擦除 (Erasable)_](https://zh.cppreference.com/w/cpp/named_req/Erasable)，但是一些成员函数提出了更高的要求。|
|`N`|链表的最大容量（编译期常量）。决定了内部缓冲区的大小。|

## 成员类型

|成员类型|定义|
|-:|:-|
|`value_type`|`T`|
|`const_value_type`|`const T`|
|`reference`|`T&`|
|`const_reference`|`const T&`|
|`iterator`|[_双向迭代器 (BidirectionalIterator)_](https://zh.cppreference.com/w/cpp/named_req/BidirectionalIterator)，值类型为 `T`|
|`const_iterator`|[_双向常量迭代器_](https://zh.cppreference.com/w/cpp/named_req/BidirectionalIterator)，值类型为 `const T`|
|`reverse_iterator`|`std::reverse_iterator<iterator>`|
|`const_reverse_iterator`|`std::reverse_iterator<const_iterator>`|
|`size_type`|`size_t`|
|`difference_type`|`ptrdiff_t`|

## 成员函数

|||
|:-|:-|
|[（构造函数）](constructor.md)|构造 `inplace_list` <br>（公开成员函数）|
|[（析构函数）](destructor.md)|析构 `inplace_list` <br>（公开成员函数）|
|[`operator=`](operator_assign.md)|对内容赋值<br>（公开成员函数）|

### 元素访问

|||
|:-|:-|
|[`front`](front_back.md)|访问第一个元素<br>（公开成员函数）|
|[`back`](front_back.md)|访问最后一个元素<br>（公开成员函数）|

### 迭代器

|||
|:-|:-|
|[`begin`<br>`cbegin`](begin_end.md)|返回指向起始的迭代器<br>（公开成员函数）|
|[`end`<br>`cend`](begin_end.md)|返回指向末尾的迭代器<br>（公开成员函数）|
|[`rbegin`<br>`crbegin`](begin_end.md)|返回指向逆向起始的逆向迭代器<br>（公开成员函数）|
|[`rend`<br>`crend`](begin_end.md)|返回指向逆向末尾的逆向迭代器<br>（公开成员函数）|

### 容量

|||
|:-|:-|
|[`empty`](empty.md)|检查容器是否为空<br>（公开成员函数）|
|[`size`](size.md)|返回容纳的元素数<br>（公开成员函数）|
|[`max_size`](max_size.md)|返回可容纳的最大元素数<br>（公开成员函数）|

### 修改器

|||
|:-|:-|
|[`clear`](clear.md)|清除内容<br>（公开成员函数）|
|[`insert`](insert.md)|插入元素<br>（公开成员函数）|
|[`emplace`](emplace.md)|原位构造元素<br>（公开成员函数）|
|[`erase`](erase.md)|擦除元素<br>（公开成员函数）|
|[`push_back`](push_back.md)|将元素添加到容器末尾<br>（公开成员函数）|
|[`emplace_back`](emplace_back_and_front.md)|在容器末尾原位构造元素<br>（公开成员函数）|
|[`push_front`](push_front.md)|将元素添加到容器起始<br>（公开成员函数）|
|[`emplace_front`](emplace_back_and_front.md)|在容器起始原位构造元素<br>（公开成员函数）|
|[`pop_back`](pop_back.md)|移除末元素<br>（公开成员函数）|
|[`pop_front`](pop_front.md)|移除首元素<br>（公开成员函数）|
|[`assign`](assign.md)|将值赋给容器<br>（公开成员函数）|
|[`swap`](swap.md)|交换内容<br>（公开成员函数）|
|[`splice_self`](splice.md)|从 `*this` 的内部位置转移元素<br>（公开成员函数）|

### 操作

|||
|:-|:-|
|[`sort`](sort.md)|排序元素<br>（公开成员函数）|
|[`reverse`](reverse.md)|反转元素的顺序<br>（公开成员函数）|
|[`remove`<br>`remove_if`](remove_unique.md)|移除满足特定判据的元素<br>（公开成员函数）|
|[`unique`](remove_unique.md)|删除连续的重复元素<br>（公开成员函数）|

### 非成员函数

|||
|:-|:-|
|[`operator==`<br>`operator!=`](operator_cmp.md)|比较两个 `inplace_list` 的内容<br>（函数模板）|
|[`Yc::swap`](swap.md)|交换内容<br>（函数模板）|

> **请注意**：上表中标注了以下为完全满足[_容器 (Container)_](https://zh.cppreference.com/w/cpp/named_req/Container)和[_序列容器 (SequenceContainer)_](https://zh.cppreference.com/w/cpp/named_req/SequenceContainer)具名要求而设计的、但尚未实现的特性：
> - 成员类型 `size_type` 和 `difference_type`；
> - 成员函数 `swap()`；
> - 非成员函数 `operator==` / `operator!=` 和 `Yc::swap()`。
>
> 当前版本中，`inplace_list` 已在操作性层面满足容器的绝大部分语义要求，上述缺失项将在未来版本中补充。
