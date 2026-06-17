#pragma once
#include <limits>
#include <cstdint>
#include <type_traits>
#include <concepts>
#include <new>
#include <algorithm>
#include <utility>
#include <ranges>
#include <memory>
#include <iterator>
namespace Yc
{
    template<class T, size_t N>
    class inplace_list;
    namespace details
    {
        
        template<size_t N>
        struct fit_int
        {
            using type =
                std::conditional_t < N < std::numeric_limits<signed char>::max(), signed char,
                std::conditional_t < N < std::numeric_limits<signed short>::max(), signed short,
                std::conditional_t < N < std::numeric_limits<signed int>::max(), signed int,
                std::conditional_t<N < std::numeric_limits<signed long>::max(), signed long,
                std::conditional_t<N < std::numeric_limits<signed long long>::max(), signed long long, intmax_t>>>>>;
        };
        template<size_t N>
        using fit_int_t = fit_int<N>::type;
        
        template<std::signed_integral I>
        struct inplace_list_node_base_t
        {
            I prev_offset{};
            I next_offset{};
        };

        template<class T, std::signed_integral I>
        class inplace_list_node_t : public inplace_list_node_base_t<I>
        {
            alignas(T) unsigned char buf[sizeof(T)];
        public:
            T* data()noexcept
            {
                return (T*)buf;
            }
            const T* data()const noexcept
            {
                return (const T*)buf;
            }
        };

        template<class T, std::signed_integral I>
        class inplace_list_iterator
        {
            inplace_list_node_base_t<I>* cur{};
            static constexpr ptrdiff_t node_offset = sizeof(inplace_list_node_t<T, I>);
        public:
            using iterator_category = std::bidirectional_iterator_tag;
            using value_type = T;
            using difference_type = ptrdiff_t;
            using pointer = T*;
            using reference = T&;
            inplace_list_iterator() = default;
            inplace_list_iterator(const inplace_list_iterator&) = default;
            inplace_list_iterator& operator=(const inplace_list_iterator&) = default;
            inplace_list_iterator& operator++()noexcept
            {
                auto p = (unsigned char*)cur;
                p += cur->next_offset * node_offset;
                cur = (inplace_list_node_base_t<I>*)p;
                return *this;
            }
            inplace_list_iterator& operator--()noexcept
            {
                auto p = (unsigned char*)cur;
                p += cur->prev_offset * node_offset;
                cur = (inplace_list_node_base_t<I>*)p;
                return *this;
            }
            inplace_list_iterator operator++(int)noexcept
            {
                inplace_list_iterator ret = *this;
                ++*this;
                return ret;
            }
            inplace_list_iterator operator--(int)noexcept
            {
                inplace_list_iterator ret = *this;
                --*this;
                return ret;
            }
            T& operator*()const noexcept
            {
                return *((inplace_list_node_t<T, I>*)cur)->data();
            }
            T* operator->()const noexcept
            {
                return ((inplace_list_node_t<T, I>*)cur)->data();
            }
            friend bool operator==(inplace_list_iterator, inplace_list_iterator)noexcept = default;
            template<class T1, size_t N1>
            friend class Yc::inplace_list;
            template<class T1, std::signed_integral I1>
            friend class inplace_list_const_iterator;
        };
        template<class T, std::signed_integral I>
        class inplace_list_const_iterator
        {
            inplace_list_node_base_t<I>* cur{};
            static constexpr ptrdiff_t node_offset = sizeof(inplace_list_node_t<T, I>);
        public:
            using iterator_category = std::bidirectional_iterator_tag;
            using value_type = const T;
            using difference_type = ptrdiff_t;
            using pointer = const T*;
            using reference = const T&;
            inplace_list_const_iterator() = default;
            inplace_list_const_iterator(const inplace_list_const_iterator&) = default;
            inplace_list_const_iterator(inplace_list_iterator<T, I> it)noexcept : cur{it.cur}
            {}
            inplace_list_const_iterator& operator=(const inplace_list_const_iterator&) = default;
            inplace_list_const_iterator& operator++()noexcept
            {
                auto p = (unsigned char*)cur;
                p += cur->next_offset * node_offset;
                cur = (inplace_list_node_base_t<I>*)p;
                return *this;
            }
            inplace_list_const_iterator& operator--()noexcept
            {
                auto p = (unsigned char*)cur;
                p += cur->prev_offset * node_offset;
                cur = (inplace_list_node_base_t<I>*)p;
                return *this;
            }
            inplace_list_const_iterator operator++(int)noexcept
            {
                inplace_list_const_iterator ret = *this;
                ++*this;
                return ret;
            }
            inplace_list_const_iterator operator--(int)noexcept
            {
                inplace_list_const_iterator ret = *this;
                --*this;
                return ret;
            }
            const T& operator*()const noexcept
            {
                return *((inplace_list_node_t<T, I>*)cur)->data();
            }
            const T* operator->()const noexcept
            {
                return ((inplace_list_node_t<T, I>*)cur)->data();
            }
            friend bool operator==(inplace_list_const_iterator, inplace_list_const_iterator)noexcept = default;
            template<class T1, size_t N1>
            friend class Yc::inplace_list;
        };
    }

    template<class T, size_t N>
    class alignas(details::inplace_list_node_t<T, details::fit_int_t<N>>) inplace_list
    {
        using offset_type = details::fit_int_t<N>;
        using node_type = details::inplace_list_node_t<T, offset_type>;
        using node_base_type = details::inplace_list_node_base_t<offset_type>;
        unsigned char inner[N * sizeof(node_type) + sizeof(node_base_type)]{};
        offset_type free_index{};
        std::make_signed_t<offset_type> sz{};
        node_base_type* nth_node(size_t n)noexcept
        {
            return (node_base_type*)(inner + n * sizeof(node_type));
        }
        offset_type index_of_node(node_base_type* node)noexcept
        {
            return (((unsigned char*)node) - inner) / sizeof(node_type);
        }
        node_base_type* dummy_node()noexcept
        {
            return (node_base_type*)(inner + N * sizeof(node_type));
        }
        node_base_type* allocate_node()noexcept
        {
            node_base_type* ret = nth_node(free_index);
            free_index += ret->next_offset;
            return ret;
        }
        void deallocate_node(node_base_type* node)noexcept
        {
            offset_type idx = index_of_node(node);
            node->next_offset = free_index - idx;
            free_index = idx;
        }
        void connect_node(node_base_type* prev, node_base_type* next)noexcept
        {
            offset_type diff = index_of_node(next) - index_of_node(prev);
            prev->next_offset = diff;
            next->prev_offset = -diff;
        }
        node_base_type* next_node_ptr(node_base_type* node)noexcept
        {
            return (node_base_type*)((unsigned char*)node + node->next_offset * sizeof(node_type));
        }
        template<typename Compare>
        void merge_sorted(node_base_type* left_anchor, size_t left_count,
                           node_base_type* right_anchor, size_t right_count, Compare comp)
        {
            node_base_type* a = next_node_ptr(left_anchor);
            node_base_type* b = next_node_ptr(right_anchor);
            while (left_count > 0 && right_count > 0)
            {
                T& va = *((node_type*)a)->data();
                T& vb = *((node_type*)b)->data();
                if (comp(va, vb))
                {
                    left_anchor = a;
                    a = next_node_ptr(a);
                    --left_count;
                }
                else
                {
                    node_base_type* b_next = next_node_ptr(b);
                    connect_node(right_anchor, b_next);
                    connect_node(left_anchor, b);
                    connect_node(b, a);
                    left_anchor = b;
                    b = b_next;
                    --right_count;
                }
            }
        }
        template<typename Compare>
        void merge_sort_range(node_base_type* anchor, size_t count, Compare comp)
        {
            if (count <= 1) return;
            size_t left_count = count / 2;
            size_t right_count = count - left_count;
            node_base_type* right_anchor = anchor;
            for (size_t i = 0; i < left_count; ++i)
                right_anchor = next_node_ptr(right_anchor);
            merge_sort_range(anchor, left_count, comp);
            merge_sort_range(right_anchor, right_count, comp);
            merge_sorted(anchor, left_count, right_anchor, right_count, comp);
        }
    public:
        using iterator = details::inplace_list_iterator<T, offset_type>;
        using const_iterator = details::inplace_list_const_iterator<T, offset_type>;
        using reverse_iterator = std::reverse_iterator<iterator>;
        using const_reverse_iterator = std::reverse_iterator<const_iterator>;
        using value_type = T;
        using const_value_type = const T;
        using reference = T&;
        using const_reference = const T&;
        inplace_list()noexcept
        {
            for (size_t i{}; i < N; ++i)
            {
                nth_node(i)->next_offset = 1;
            }
        }
        inplace_list(const inplace_list& other)noexcept(std::is_nothrow_copy_constructible_v<T>):
            sz{other.sz}, free_index{other.free_index}
        {
            std::copy(other.inner, other.inner + sizeof(other.inner), inner);
            if constexpr (!std::is_trivially_copy_constructible_v<T>)
            {
                std::uninitialized_copy(other.begin(), other.end(), begin());
            }
        }
        inplace_list(inplace_list&& other)noexcept(std::is_nothrow_move_constructible_v<T>) :
            sz{ other.sz }, free_index{ other.free_index }
        {
            std::copy(other.inner, other.inner + sizeof(other.inner), inner);
            if constexpr (!std::is_trivially_move_constructible_v<T>)
            {
                std::uninitialized_move(other.begin(), other.end(), begin());
            }
        }
        inplace_list(size_t n, const_reference t) : inplace_list()
        {
            if (n > N)
            {
                throw std::bad_alloc{};
            }
            for (size_t i{}; i < n; ++i)
            {
                push_back(t);
            }
        }
        template<std::input_iterator InputIt>
        inplace_list(InputIt first, InputIt last) : inplace_list()
        {
            if constexpr (std::random_access_iterator<InputIt>)
            {
                if (static_cast<size_t>(last - first) > N)
                {
                    throw std::bad_alloc{};
                }
            }
            for (; first != last; ++first)
            {
                emplace_back(*first);
            }
        }
        inplace_list(std::initializer_list<T> il) : inplace_list()
        {
            if (il.size() > N)
            {
                throw std::bad_alloc{};
            }
            for (auto& v : il)
            {
                push_back(v);
            }
        }
        inplace_list(std::from_range_t, std::ranges::input_range auto&& rg) : inplace_list(std::ranges::begin(rg), std::ranges::end(rg))
        {
        }
        inplace_list& operator=(const inplace_list& other)
            noexcept(std::is_nothrow_copy_constructible_v<T> && std::is_nothrow_copy_assignable_v<T>)
        {
            if (other.empty())
            {
                clear();
                return *this;
            }
            size_t len = std::min(size(), other.size());
            auto ret = std::ranges::copy_n(other.begin(), len, begin());
            if (size() <= other.size())
            {
                std::copy(ret.in, other.end(), std::back_inserter(*this));
            }
            else
            {
                erase(ret.out, end());
            }
            return *this;
        }
        inplace_list& operator=(inplace_list&& other)
            noexcept(std::is_nothrow_move_constructible_v<T>&& std::is_nothrow_move_assignable_v<T>)
        {
            if (other.empty())
            {
                clear();
                return *this;
            }
            size_t len = std::min(size(), other.size());
            auto ret = std::ranges::copy_n(std::make_move_iterator(other.begin()), len, begin());
            if (size() <= other.size())
            {
                std::move(ret.in.base(), other.end(), std::back_inserter(*this));
            }
            else
            {
                erase(ret.out, end());
            }
            return *this;
        }
        inplace_list& operator=(std::initializer_list<T> il)
        {
            if (il.size() > N)
            {
                throw std::bad_alloc{};
            }
            size_t common = std::min(size(), il.size());
            auto il_it = il.begin();
            auto lst_it = begin();
            for (size_t i{}; i < common; ++i, ++il_it, ++lst_it)
            {
                *lst_it = *il_it;
            }
            erase(lst_it, end());
            for (; il_it != il.end(); ++il_it)
            {
                push_back(*il_it);
            }
            return *this;
        }
        iterator end()noexcept
        {
            iterator ret{};
            ret.cur = dummy_node();
            return ret;
        }
        iterator begin()noexcept
        {
            iterator ret = end();
            ++ret;
            return ret;
        }
        const_iterator end()const noexcept
        {
            const_iterator ret{};
            ret.cur = dummy_node();
            return ret;
        }
        const_iterator begin()const noexcept
        {
            const_iterator ret = end();
            ++ret;
            return ret;
        }
        const_iterator cend()const noexcept
        {
            const_iterator ret{};
            ret.cur = dummy_node();
            return ret;
        }
        const_iterator cbegin()const noexcept
        {
            const_iterator ret = end();
            ++ret;
            return ret;
        }
        reverse_iterator rbegin()noexcept
        {
            return std::make_reverse_iterator(end());
        }
        const_reverse_iterator rbegin()const noexcept
        {
            return std::make_reverse_iterator(end());
        }
        const_reverse_iterator crbegin()const noexcept
        {
            return std::make_reverse_iterator(cend());
        }
        reverse_iterator rend()noexcept
        {
            return std::make_reverse_iterator(begin());
        }
        const_reverse_iterator rend()const noexcept
        {
            return std::make_reverse_iterator(begin());
        }
        const_reverse_iterator crend()const noexcept
        {
            return std::make_reverse_iterator(cbegin());
        }
        size_t size()const noexcept
        {
            return sz;
        }
        bool empty()const noexcept
        {
            return sz == 0;
        }
        static constexpr size_t max_size()noexcept
        {
            return N;
        }
        reference front()noexcept
        {
            return *begin();
        }
        const_reference front()const noexcept
        {
            return *begin();
        }
        reference back()noexcept
        {
            return *--end();
        }
        const_reference back()const noexcept
        {
            return *--end();
        }
        template<class... Args>
        iterator emplace(const_iterator it, Args&&... args)
        {
            if (sz == N)
            {
                throw std::bad_alloc{};
            }
            node_type* node = (node_type*)nth_node(free_index);
            std::construct_at(node->data(), std::forward<Args>(args)...);
            node_base_type* t = allocate_node();
            ++sz;
            const_iterator last = it;
            --last;
            connect_node(last.cur, t);
            connect_node(t, it.cur);
            iterator ret{};
            ret.cur = t;
            return ret;
        }
        iterator insert(const_iterator it, const T& value)
        {
            return emplace(it, value);
        }
        iterator insert(const_iterator it, T&& value)
        {
            return emplace(it, std::move(value));
        }
        iterator insert(const_iterator it, size_t n, const T& value)
        {
            if (n == 0)
            {
                iterator ret{};
                ret.cur = it.cur;
                return ret;
            }
            if (sz + n > N)
            {
                throw std::bad_alloc{};
            }
            auto ret = emplace(it, value);
            for (size_t i = 1; i < n; ++i)
            {
                emplace(it, value);
            }
            return ret;
        }
        template<std::input_iterator InputIt>
        iterator insert(const_iterator it, InputIt first, InputIt last)
        {
            if constexpr (std::random_access_iterator<InputIt>)
            {
                if (static_cast<size_t>(last - first) + sz > N)
                {
                    throw std::bad_alloc{};
                }
            }
            size_t inserted = 0;
            iterator ret{};
            ret.cur = it.cur;
            struct guard
            {
                inplace_list* self;
                iterator& first_ins;
                const_iterator pos;
                size_t& count;
                ~guard()
                {
                    if (count > 0)
                    {
                        self->erase(first_ins, pos);
                    }
                }
            } g{this, ret, it, inserted};
            for (; first != last; ++first)
            {
                if (inserted == 0)
                {
                    ret = emplace(it, *first);
                }
                else
                {
                    emplace(it, *first);
                }
                ++inserted;
            }
            inserted = 0;
            return ret;
        }
        iterator insert(const_iterator it, std::initializer_list<T> il)
        {
            return insert(it, il.begin(), il.end());
        }
        iterator insert_range(const_iterator it, std::ranges::input_range auto&& rg)
        {
            return insert(it, std::ranges::begin(rg), std::ranges::end(rg));
        }
        void assign(size_t n, const T& value)
        {
            if (n > N)
            {
                throw std::bad_alloc{};
            }
            size_t common = std::min(size(), n);
            auto it = begin();
            for (size_t i = 0; i < common; ++i, ++it)
            {
                *it = value;
            }
            erase(it, end());
            for (size_t i = common; i < n; ++i)
            {
                emplace_back(value);
            }
        }
        template<std::input_iterator InputIt>
        void assign(InputIt first, InputIt last)
        {
            if constexpr (std::random_access_iterator<InputIt>)
            {
                if (static_cast<size_t>(last - first) > N)
                {
                    throw std::bad_alloc{};
                }
            }
            auto it = begin();
            for (; it != end() && first != last; ++it, ++first)
            {
                *it = *first;
            }
            erase(it, end());
            for (; first != last; ++first)
            {
                emplace_back(*first);
            }
        }
        void assign(std::initializer_list<T> il)
        {
            assign(il.begin(), il.end());
        }
        void assign_range(std::ranges::input_range auto&& rg)
        {
            assign(std::ranges::begin(rg), std::ranges::end(rg));
        }
        reference push_back(const T& value)
        {
            return *insert(end(), value);
        }
        reference push_back(T&& value)
        {
            return *insert(end(), std::move(value));
        }
        template<class... Args>
        iterator emplace_back(Args&&... args)
        {
            return emplace(end(), std::forward<Args>(args)...);
        }
        reference push_front(const T& value)
        {
            return *insert(begin(), value);
        }
        reference push_front(T&& value)
        {
            return *insert(begin(), std::move(value));
        }
        template<class... Args>
        iterator emplace_front(Args&&... args)
        {
            return emplace(begin(), std::forward<Args>(args)...);
        }
        void pop_back()noexcept
        {
            const_iterator last = end();
            --last;
            erase(last);
        }
        void pop_front()noexcept
        {
            erase(begin());
        }
        void remove(const T& value)
        {
            remove_if([&](const T& v) { return v == value; });
        }
        template<std::predicate<const T&> Pred>
        void remove_if(Pred pred)
        {
            auto it = begin();
            while (it != end())
            {
                if (pred(*it))
                    it = erase(it);
                else
                    ++it;
            }
        }
        void unique()
        {
            if (empty()) return;
            auto cur = begin();
            auto nxt = cur;
            ++nxt;
            while (nxt != end())
            {
                if (*cur == *nxt)
                    nxt = erase(nxt);
                else
                {
                    cur = nxt;
                    ++nxt;
                }
            }
        }
        void sort()
        {
            if (size() < 2) return;
            merge_sort_range(dummy_node(), size(), [](const T& a, const T& b) { return a < b; });
        }
        template<std::strict_weak_order<const T&, const T&> Compare>
        void sort(Compare comp)
        {
            if (size() < 2) return;
            merge_sort_range(dummy_node(), size(), comp);
        }
        void reverse()noexcept
        {
            auto it = begin();
            while (it != end())
            {
                auto nxt = it;
                ++nxt;
                std::swap(it.cur->next_offset, it.cur->prev_offset);
                it = nxt;
            }
            auto* d = dummy_node();
            std::swap(d->next_offset, d->prev_offset);
        }
        void splice_self(const_iterator target, const_iterator src)noexcept
        {
            if (target.cur == src.cur)
            {
                return;
            }
            const_iterator src_next = src;
            ++src_next;
            if (target.cur == src_next.cur)
            {
                return;
            }
            const_iterator src_prev = src;
            --src_prev;
            connect_node(src_prev.cur, src_next.cur);
            const_iterator target_prev = target;
            --target_prev;
            connect_node(target_prev.cur, src.cur);
            connect_node(src.cur, target.cur);
        }
        void splice_self(const_iterator target, const_iterator first, const_iterator last)noexcept
        {
            if (first.cur == last.cur || target.cur == first.cur || target.cur == last.cur)
            {
                return;
            }
            const_iterator first_prev = first;
            --first_prev;
            const_iterator last_prev = last;
            --last_prev;
            connect_node(first_prev.cur, last.cur);
            const_iterator target_prev = target;
            --target_prev;
            connect_node(target_prev.cur, first.cur);
            connect_node(last_prev.cur, target.cur);
        }
        iterator erase(const_iterator pos)noexcept
        {
            const_iterator last = pos;
            const_iterator next = pos;
            --last;
            ++next;
            --sz;
            connect_node(last.cur, next.cur);
            deallocate_node(pos.cur);
            std::destroy_at(((node_type*)pos.cur)->data());
            iterator ret{};
            ret.cur = next.cur;
            return ret;
        }
        iterator erase(const_iterator first, const_iterator last)noexcept
        {
            if (first == last)
            {
                iterator ret{};
                ret.cur = last.cur;
                return ret;
            }
            size_t count = 0;
            node_base_type* first_erased = first.cur;
            for (auto it = first; it != last; ++it)
            {
                std::destroy_at(((node_type*)it.cur)->data());
                ++count;
            }
            const_iterator before = first;
            --before;
            const_iterator last_erased = last;
            --last_erased;
            connect_node(before.cur, last.cur);
            last_erased.cur->next_offset = free_index - index_of_node(last_erased.cur);
            free_index = index_of_node(first_erased);
            sz -= (decltype(sz))count;
            iterator ret{};
            ret.cur = last.cur;
            return ret;
        }
        void clear()noexcept
        {
            erase(begin(), end());
        }
        ~inplace_list()
        {
            std::destroy(begin(), end());
        }
    };
}