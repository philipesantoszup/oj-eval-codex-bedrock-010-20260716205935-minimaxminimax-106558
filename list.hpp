#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>
#include <memory>

namespace sjtu {
/**
 * a data container like std::list
 * allocate random memory addresses for data and they are doubly-linked in a list.
 */
template<typename T>
class list {
protected:
    class node {
    public:
        T *data;
        node *prev;
        node *next;
        
        node() : data(nullptr), prev(nullptr), next(nullptr) {}
        
        node(const T &value) : data(new T(value)), prev(nullptr), next(nullptr) {}
        
        // Move constructor for sort
        node(T &&value) : data(new T(std::move(value))), prev(nullptr), next(nullptr) {}
        
        ~node() {
            delete data;
        }
    };

protected:
    node *head;
    node *tail;
    size_t Length;

    /**
     * insert node cur before node pos
     * return the inserted node cur
     */
    node *insert(node *pos, node *cur) {
        if (cur == nullptr) return nullptr;
        
        if (pos == head) {
            // Insert at front
            cur->next = head;
            cur->prev = nullptr;
            if (head) head->prev = cur;
            head = cur;
            if (tail == nullptr) tail = cur;
        } else if (pos == nullptr) {
            // Insert at end (push_back)
            cur->prev = tail;
            cur->next = nullptr;
            if (tail) tail->next = cur;
            tail = cur;
            if (head == nullptr) head = cur;
        } else {
            // Insert in middle
            cur->prev = pos->prev;
            cur->next = pos;
            if (pos->prev) pos->prev->next = cur;
            pos->prev = cur;
        }
        Length++;
        return cur;
    }

    /**
     * remove node pos from list (NO deletion - just unlink)
     * return the removed node pos or the next node
     */
    node *erase(node *pos) {
        if (pos == nullptr) return nullptr;
        
        node *result = pos->next;
        
        if (pos->prev) {
            pos->prev->next = pos->next;
        } else {
            // pos is head
            head = pos->next;
        }
        
        if (pos->next) {
            pos->next->prev = pos->prev;
        } else {
            // pos is tail
            tail = pos->prev;
        }
        
        Length--;
        return result;
    }

public:
    class const_iterator;
    class iterator {
    private:
        node *ptr;
        const list *owner;
        
        // Make list and const_iterator friends
        friend class list<T>;
        friend class const_iterator;
        
    public:
        iterator() : ptr(nullptr), owner(nullptr) {}
        iterator(node *p, const list *o) : ptr(p), owner(o) {}
        
        /**
         * iter++
         */
        iterator operator++(int) {
            if (ptr == nullptr) {
                throw invalid_iterator();
            }
            iterator tmp = *this;
            ptr = ptr->next;
            return tmp;
        }
        /**
         * ++iter
         */
        iterator & operator++() {
            if (ptr == nullptr) {
                throw invalid_iterator();
            }
            ptr = ptr->next;
            return *this;
        }
        /**
         * iter--
         */
        iterator operator--(int) {
            if (ptr == nullptr) {
                // Decrement from end()
                if (owner && owner->tail) {
                    ptr = owner->tail;
                } else {
                    throw invalid_iterator();
                }
            } else if (ptr->prev == nullptr) {
                // Decrement from begin()
                throw invalid_iterator();
            } else {
                iterator tmp = *this;
                ptr = ptr->prev;
                return tmp;
            }
            return *this;
        }
        /**
         * --iter
         */
        iterator & operator--() {
            if (ptr == nullptr) {
                // Decrement from end()
                if (owner && owner->tail) {
                    ptr = owner->tail;
                } else {
                    throw invalid_iterator();
                }
            } else if (ptr->prev == nullptr) {
                // Decrement from begin()
                throw invalid_iterator();
            } else {
                ptr = ptr->prev;
            }
            return *this;
        }
        /**
         * *it
         * remember to throw if iterator is invalid
         */
        T & operator *() const {
            if (ptr == nullptr || ptr->data == nullptr) {
                throw invalid_iterator();
            }
            return *(ptr->data);
        }
        /**
         * it->field
         * remember to throw if iterator is invalid
         */
        T * operator ->() const {
            if (ptr == nullptr || ptr->data == nullptr) {
                throw invalid_iterator();
            }
            return ptr->data;
        }
        /**
         * a operator to check whether two iterators are same (pointing to the same memory).
         */
        bool operator==(const iterator &rhs) const {
            return ptr == rhs.ptr;
        }
        bool operator==(const const_iterator &rhs) const {
            return ptr == rhs.ptr;
        }
        /**
         * some other operator for iterator.
         */
        bool operator!=(const iterator &rhs) const {
            return ptr != rhs.ptr;
        }
        bool operator!=(const const_iterator &rhs) const {
            return ptr != rhs.ptr;
        }
        
        node* get_ptr() const { return ptr; }
    };
    /**
     * has same function as iterator, just for a const object.
     * should be able to construct from an iterator.
     */
    class const_iterator {
    private:
        node *ptr;
        const list *owner;
        
        // Make list and iterator friends
        friend class list<T>;
        friend class iterator;
        
    public:
        const_iterator() : ptr(nullptr), owner(nullptr) {}
        const_iterator(node *p, const list *o) : ptr(p), owner(o) {}
        const_iterator(const iterator &other) : ptr(other.ptr), owner(other.owner) {}
        
        /**
         * iter++
         */
        const_iterator operator++(int) {
            if (ptr == nullptr) {
                throw invalid_iterator();
            }
            const_iterator tmp = *this;
            ptr = ptr->next;
            return tmp;
        }
        /**
         * ++iter
         */
        const_iterator & operator++() {
            if (ptr == nullptr) {
                throw invalid_iterator();
            }
            ptr = ptr->next;
            return *this;
        }
        /**
         * iter--
         */
        const_iterator operator--(int) {
            if (ptr == nullptr) {
                // Decrement from end()
                if (owner && owner->tail) {
                    ptr = owner->tail;
                } else {
                    throw invalid_iterator();
                }
            } else if (ptr->prev == nullptr) {
                // Decrement from begin()
                throw invalid_iterator();
            } else {
                const_iterator tmp = *this;
                ptr = ptr->prev;
                return tmp;
            }
            return *this;
        }
        /**
         * --iter
         */
        const_iterator & operator--() {
            if (ptr == nullptr) {
                // Decrement from end()
                if (owner && owner->tail) {
                    ptr = owner->tail;
                } else {
                    throw invalid_iterator();
                }
            } else if (ptr->prev == nullptr) {
                // Decrement from begin()
                throw invalid_iterator();
            } else {
                ptr = ptr->prev;
            }
            return *this;
        }
        /**
         * *it
         * remember to throw if iterator is invalid
         */
        const T & operator *() const {
            if (ptr == nullptr || ptr->data == nullptr) {
                throw invalid_iterator();
            }
            return *(ptr->data);
        }
        /**
         * it->field
         * remember to throw if iterator is invalid
         */
        const T * operator ->() const {
            if (ptr == nullptr || ptr->data == nullptr) {
                throw invalid_iterator();
            }
            return ptr->data;
        }
        /**
         * a operator to check whether two iterators are same (pointing to the same memory).
         */
        bool operator==(const iterator &rhs) const {
            return ptr == rhs.ptr;
        }
        bool operator==(const const_iterator &rhs) const {
            return ptr == rhs.ptr;
        }
        /**
         * some other operator for iterator.
         */
        bool operator!=(const iterator &rhs) const {
            return ptr != rhs.ptr;
        }
        bool operator!=(const const_iterator &rhs) const {
            return ptr != rhs.ptr;
        }
        
        node* get_ptr() const { return ptr; }
    };
    /**
     * Constructs
     * Atleast two: default constructor, copy constructor
     */
    list() : head(nullptr), tail(nullptr), Length(0) {}
    
    list(const list &other) : head(nullptr), tail(nullptr), Length(0) {
        node *cur = other.head;
        while (cur) {
            push_back(*(cur->data));
            cur = cur->next;
        }
    }
    /**
     * Destructor
     */
    virtual ~list() {
        clear();
    }
    /**
     * Assignment operator
     */
    list &operator=(const list &other) {
        if (this != &other) {
            clear();
            node *cur = other.head;
            while (cur) {
                push_back(*(cur->data));
                cur = cur->next;
            }
        }
        return *this;
    }
    /**
     * access the first / last element
     * throw container_is_empty when the container is empty.
     */
    const T & front() const {
        if (head == nullptr || head->data == nullptr) {
            throw container_is_empty();
        }
        return *(head->data);
    }
    const T & back() const {
        if (tail == nullptr || tail->data == nullptr) {
            throw container_is_empty();
        }
        return *(tail->data);
    }
    /**
     * returns an iterator to the beginning.
     */
    iterator begin() {
        return iterator(head, this);
    }
    const_iterator cbegin() const {
        return const_iterator(const_cast<node*>(head), this);
    }
    /**
     * returns an iterator to the end.
     */
    iterator end() {
        return iterator(nullptr, this);
    }
    const_iterator cend() const {
        return const_iterator(nullptr, this);
    }
    /**
     * checks whether the container is empty.
     */
    virtual bool empty() const {
        return Length == 0;
    }
    /**
     * returns the number of elements
     */
    virtual size_t size() const {
        return Length;
    }

    /**
     * clears the contents
     */
    virtual void clear() {
        while (head) {
            node *tmp = head;
            head = head->next;
            tmp->prev = nullptr;
            tmp->next = nullptr;
            delete tmp;
        }
        tail = nullptr;
        Length = 0;
    }
    /**
     * insert value before pos (pos may be the end() iterator)
     * return an iterator pointing to the inserted value
     * throw if the iterator is invalid
     */
    virtual iterator insert(iterator pos, const T &value) {
        // Validate iterator (allow end() which has ptr == nullptr but valid owner)
        if (pos.owner != this) {
            throw invalid_iterator();
        }
        
        node *cur = new node(value);
        node *posNode = pos.get_ptr();
        
        insert(posNode, cur);
        return iterator(cur, this);
    }
    /**
     * remove the element at pos (the end() iterator is invalid)
     * returns an iterator pointing to the following element, if pos pointing to the last element, end() will be returned.
     * throw if the container is empty, the iterator is invalid
     */
    virtual iterator erase(iterator pos) {
        // Validate iterator
        if (pos.owner != this) {
            throw invalid_iterator();
        }
        
        if (empty()) {
            throw container_is_empty();
        }
        
        node *posNode = pos.get_ptr();
        if (posNode == nullptr) {
            throw invalid_iterator();
        }
        
        node *nextNode = erase(posNode);
        // Delete the unlinked node
        delete posNode;
        
        return iterator(nextNode, this);
    }
    /**
     * adds an element to the end
     */
    void push_back(const T &value) {
        node *cur = new node(value);
        insert(nullptr, cur);  // nullptr as pos means insert at end
    }
    /**
     * removes the last element
     * throw when the container is empty.
     */
    void pop_back() {
        if (tail == nullptr) {
            throw container_is_empty();
        }
        node *toDelete = tail;
        erase(tail);
        delete toDelete;
    }
    /**
     * inserts an element to the beginning.
     */
    void push_front(const T &value) {
        node *cur = new node(value);
        insert(head, cur);
    }
    /**
     * removes the first element.
     * throw when the container is empty.
     */
    void pop_front() {
        if (head == nullptr) {
            throw container_is_empty();
        }
        node *toDelete = head;
        erase(head);
        delete toDelete;
    }
    /**
     * sort the values in ascending order with operator< of T
     */
    void sort() {
        if (Length <= 1) return;
        
        // Use placement new to avoid requiring default constructor
        // Allocate raw memory, then construct elements
        char *rawMem = new char[sizeof(T) * Length];
        T *arr = reinterpret_cast<T*>(rawMem);
        
        // Copy data into the array using placement new
        node *cur = head;
        for (size_t i = 0; i < Length; ++i) {
            new (&arr[i]) T(*(cur->data));  // Copy construct
            cur = cur->next;
        }
        
        // Use sjtu::sort with explicit std::function
        std::function<bool(const T&, const T&)> cmp = [](const T &a, const T &b) {
            return a < b;
        };
        sjtu::sort(arr, arr + Length, cmp);
        
        // Rebuild list using assignment (don't destroy existing node data)
        cur = head;
        for (size_t i = 0; i < Length; ++i) {
            *(cur->data) = arr[i];  // Assignment to update existing data
            cur = cur->next;
            // Call destructor for the placement new'd element
            arr[i].~T();
        }
        
        // Free raw memory
        delete[] rawMem;
    }
    /**
     * merge two sorted lists into one (both in ascending order)
     * compare with operator< of T
     * container other becomes empty after the operation
     * for equivalent elements in the two lists, the elements from *this shall always precede the elements from other
     * the order of equivalent elements of *this and other does not change.
     * no elements are copied or moved
     */
    void merge(list &other) {
        if (this == &other) return;
        if (other.empty()) return;
        if (empty()) {
            // If this is empty, just take all from other
            head = other.head;
            tail = other.tail;
            Length = other.Length;
            other.head = nullptr;
            other.tail = nullptr;
            other.Length = 0;
            return;
        }
        
        // Merge by manipulating pointers only
        // For stable merge: equivalent elements from *this come first
        // This means: take from this when !(other < this) (i.e., this <= other)
        node *thisCur = head;
        node *otherCur = other.head;
        
        // Create dummy head
        node dummy;
        node *tailCur = &dummy;
        
        while (thisCur && otherCur) {
            // If this <= other (i.e., NOT other < this), take from this
            // Equivalent elements from this come first
            if (!(*(otherCur->data) < *(thisCur->data))) {
                tailCur->next = thisCur;
                thisCur->prev = tailCur;
                tailCur = thisCur;
                thisCur = thisCur->next;
            } else {
                tailCur->next = otherCur;
                otherCur->prev = tailCur;
                tailCur = otherCur;
                otherCur = otherCur->next;
            }
        }
        
        if (thisCur) {
            tailCur->next = thisCur;
            thisCur->prev = tailCur;
        } else {
            tailCur->next = otherCur;
            if (otherCur) otherCur->prev = tailCur;
        }
        
        // Update head and tail
        head = dummy.next;
        if (head) head->prev = nullptr;
        
        // Find tail
        tail = tailCur;
        // Update Length
        Length = Length + other.Length;
        
        // Clear other list
        other.head = nullptr;
        other.tail = nullptr;
        other.Length = 0;
    }
    /**
     * reverse the order of the elements
     * no elements are copied or moved
     */
    void reverse() {
        if (Length <= 1) return;
        
        node *cur = head;
        node *tmp = nullptr;
        
        tail = head;
        
        while (cur) {
            tmp = cur->prev;
            cur->prev = cur->next;
            cur->next = tmp;
            head = cur;
            cur = cur->prev;
        }
    }
    /**
     * remove all consecutive duplicate elements from the container
     * only the first element in each group of equal elements is left
     * use operator== of T to compare the elements.
     */
    void unique() {
        if (Length <= 1) return;
        
        node *cur = head;
        while (cur && cur->next) {
            if (*(cur->data) == *(cur->next->data)) {
                node *toErase = cur->next;
                cur->next = toErase->next;
                if (toErase->next) {
                    toErase->next->prev = cur;
                } else {
                    tail = cur;
                }
                
                // Delete the node
                delete toErase;
                
                Length--;
            } else {
                cur = cur->next;
            }
        }
    }
};

}

#endif //SJTU_LIST_HPP
