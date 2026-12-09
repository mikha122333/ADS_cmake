#pragma once

// Copyright 2026 Ryabov M

#include <stdexcept>
#include"../List_lib/TList.h"

template<class t>
class Queue_on_List {
    List<t> _data;
 public:
     Queue_on_List() {}
     Queue_on_List(const Queue_on_List& other);
     ~Queue_on_List() = default;
     inline t& front() {
         if (!is_empty())
             return *_data.begin();
         throw std::logic_error("err empt");
     }
     inline size_t size()const noexcept { return _data.size(); }
     inline bool is_empty()const noexcept { return _data.is_empty(); }
     inline void push(const t& el) { _data.push_back(el); }
     inline t pop() { return _data.pop_front(); }
};
template<class t>
Queue_on_List<t>::Queue_on_List(const Queue_on_List<t>& other) {
    for (auto it = other._data.begin(); it != other._data.end(); it++) {
        push((*it));
    }
}
