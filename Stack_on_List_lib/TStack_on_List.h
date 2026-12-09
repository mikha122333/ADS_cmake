#pragma once

// Copyright 2026 Ryabov M

#include <stdexcept>
#include"../List_lib/TList.h"

template <typename data_type>
class Stack_on_List {
    List<data_type> _data;
 public:
     Stack_on_List() {};
     Stack_on_List(const Stack_on_List& other);
     ~Stack_on_List() = default;

     void push(const data_type& some)noexcept { _data.push_front(some); }
     data_type pop() { return _data.pop_front(); }
     data_type& top() {
         if (is_empty())
             throw std::logic_error("top on empty");
         return (*_data.begin());
     }

     inline bool is_empty()const noexcept { return _data.is_empty(); }
};
template<typename data_type>
Stack_on_List<data_type>::Stack_on_List(const Stack_on_List<data_type>& other) {
    for (auto it = other._data.begin(); it != other._data.end(); it++) {
        _data.push_back((*it));
    }
}

