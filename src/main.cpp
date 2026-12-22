#include <iostream>             
#include "singly_linked_list.h" 
template<typename T>
auto kth_from_end(List<T>& list, size_t k) {
    if (k <= 0) {
        return (list.end());//—читаем, что последний - это первый с конца.
    }
        auto fast = list.begin();
    for (size_t i = 0; i < k; ++i) {
        if (fast == list.end()) return list.end();
        ++fast;
    }
    auto slow = list.begin();
    while (fast != list.end()) {
        ++fast;
        ++slow;
    }
    return (slow);
}
int main() {
    List<int> list;
    list.insert_front(5);
    list.insert_front(4);
    list.insert_front(3);
    list.insert_front(2);
    list.insert_front(1);
    auto it = kth_from_end(list, 2);
    if (it != list.end())
        std::cout << "2nd from end: " << *it << "\n";  
    auto it1 = kth_from_end(list, 1);  
    std::cout << "1st from end: " << *it1 << "\n";
    auto it5 = kth_from_end(list, 5);  
    std::cout << "5th from end: " << *it5 << "\n";
    auto it6 = kth_from_end(list, 6);  
    std::cout << (it6 == list.end() ? "not found" : "found") << "\n";
}