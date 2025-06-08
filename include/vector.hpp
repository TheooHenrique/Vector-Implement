#ifndef _VECTOR_HPP_
#define _VECTOR_HPP_

#include <algorithm>        // std::copy, std::equal, std::fill
#include <array>
#include <cassert>          // assert()
#include <cstddef>          // std::size_t
#include <initializer_list> // std::initializer_list
#include <unordered_map>
#include <cstdlib>
#include <iostream>         // std::cout, std::endl
#include <iterator>         // std::advance, std::begin(), std::end(), std::ostream_iterator
#include <limits>           // std::numeric_limits<T>
#include <memory>           // std::unique_ptr
#include <stdexcept>
#include <vector>

/// Sequence container namespace.
namespace sc {
/// This class implements the ADT list with dynamic array.
/*!
 * sc::vector is a sequence container that encapsulates dynamic size arrays.
 *
 * The elements are stored contiguously, which means that elements can
 * be accessed not only through iterators, but also using offsets to
 * regular pointers to elements.
 * This means that a pointer to an element of a vector may be passed to
 * any function that expects a pointer to an element of an array.
 *
 * \tparam T The type of the elements.
 */
template <typename T> class vector {

  //=== Aliases
  public:
  using size_type = unsigned long;   //!< The size type.
  using value_type = T;              //!< The value type.
  using pointer = value_type *;      //!< Pointer to a value in the container.
  using reference = value_type &;    //!< Reference to a value in the container.
  using const_reference = const T &; //!< Const ref to a value in the container.

  private:
  [[nodiscard]] bool full() const {return m_end == m_capacity;};

  T* m_data;             //!< Área de armazenamento.
  size_type m_capacity;  //!< Capacidade do array.
  size_type m_end;       //!< Marca o final do vetor ou indica a quantidade de elementos.

  public:

  //!< The iterator, instantiated from a template class.
  class iterator {
    public:
    using iterator_category = std::random_access_iterator_tag;
    using size_type = unsigned long;   //!< The size type.
    using difference_type = long int;  //! The difference type
    using value_type = T;              //!< The value type.
    using pointer = value_type*;      //!< Pointer to a value in the container.
    using reference = value_type&;    //!< Reference to a value in the container.
    using const_reference = const T &; //!< Const ref to a value in the container.
    using const_pointer = const value_type*; //!< Const pointer to a value in the container.
    

    private:
    T* m_ptr;

    public:
    iterator(T* ptr = nullptr) : m_ptr {ptr}{ }


    //Acess Operator
    reference operator*(){ return *m_ptr; }

    //Assignment Operator
    constexpr iterator& operator=(const iterator&) = default;

    /// As in: ++it;
    iterator& operator++() {
      ++m_ptr;
      return *this;
    }
    /// As in: it++;
    iterator operator++(int) {
      iterator temp{ *this };
      m_ptr++;
      return temp;
    }

    iterator operator--() {
      --m_ptr;
      return *this;
    }

    iterator operator--(int) {
      iterator temp{ *this };
      m_ptr--;
      return temp;
    }

    //Calculating Operators
    difference_type operator-(const iterator& other){ return {this->m_ptr - other.m_ptr};}
    
    //Offset Options
    friend iterator operator+(int n, iterator it){return it.m_ptr + n;}
    friend iterator operator+(iterator it, int n){return it.m_ptr + n;}
    friend iterator operator-(iterator it, int n){return it.m_ptr - n;}
    iterator operator+=(int n){ this->m_ptr += n; return *this;}
    iterator operator-=(int n){ this->m_ptr -= n; return *this;}

    //Comparation Operator
    bool operator==(const iterator& other) const { return (m_ptr == other.m_ptr); }
    bool operator!=(const iterator& other) const { return (m_ptr != other.m_ptr); } //needed for the end function to work
    bool operator<(const iterator& other) const {return (m_ptr < other.m_ptr);}
    bool operator>(const iterator& other) const {return (m_ptr > other.m_ptr);}
    bool operator<=(const iterator& other) const {return (m_ptr <= other.m_ptr);}
    bool operator>=(const iterator& other) const {return (m_ptr >= other.m_ptr);}

  };

  //!< The const_iterator, instantiated from a template class.
  class const_iterator { //must not allow modification of the pointed element
    public:
    using iterator_category = std::random_access_iterator_tag;
    using difference_type = long int;
    using size_type = unsigned long;   //!< The size type.
    using value_type = T;              //!< The value type.
    using pointer = value_type *;      //!< Pointer to a value in the container.
    using reference = value_type &;    //!< Reference to a value in the container.
    using const_reference = const value_type&; //!< Const ref to a value in the container.
    using const_pointer = const value_type*; //!< Const pointer to a value in the container.

    private:
    const T* m_ptr;

    public:
    explicit const_iterator(const T* ptr = nullptr) : m_ptr {ptr}{ } //explicit key to ensure that there are no automatic conversions from pointers to const_iterator objects


    //Only-Reading Acess Operator
    const_reference operator*() const { return *m_ptr; }
    //!const_pointer operator->() const { return m_ptr; }

    //Assignment Operator
    constexpr const_iterator& operator=(const const_iterator&) = default;

    /// As in: ++it;
    const_iterator& operator++() {
      ++m_ptr;
      return *this;
    }
    /// As in: it++;
    const_iterator operator++(int) {
      const_iterator temp{ *this };
      m_ptr++;
      return temp;
    }

    const_iterator operator--() {
      --m_ptr;
      return *this;
    }

    const_iterator operator--(int) {
      const_iterator temp{ *this };
      m_ptr--;
      return temp;
    }

    //Comparation Operator
    bool operator==(const const_iterator& other) const { return (m_ptr == other.m_ptr); }
    bool operator!=(const const_iterator& other) const { return (m_ptr != other.m_ptr); } //needed for the end function to work

  };

  //=== [I] SPECIAL MEMBERS (6 OF THEM)
  vector(){ //constructor that creates empty vector with zero capacity
    m_data = new T[0];
    m_capacity = 0;
    m_end = 0;
  }

  explicit vector(size_type cp) {
    m_data = new T[cp];
    m_capacity = cp;
    m_end = 0;
    for (size_type i = 0; i < cp; ++i){
      m_data[m_end] = T(); 
      m_end++;
    }
  }

  virtual ~vector() {delete[] m_data;}

  vector(const std::initializer_list<T> &il) {
    m_capacity = il.size();
    m_end = il.size();
    m_data = new T[m_capacity];
    size_t i = 0;
    for (const auto& value : il) {
        m_data[i++] = value;
    }
  }

  vector(const vector& other){
    m_data = new T[other.capacity()];
    m_capacity = other.m_capacity;
    m_end = other.m_end;
    std::copy(other.m_data, other.m_data + other.m_end, this->m_data);
  };

  template <typename InputItr> vector(InputItr first, InputItr last){
    
    auto len = last - first;
    m_data = new T[len];
    m_capacity = len;
    std::copy(first, last, m_data);
    m_end = len;
  }

  vector& operator=(const vector& other){
    this->reserve(other.capacity());
    m_data = new T[other.capacity()];
    m_capacity = other.capacity();
    m_end = other.m_end;
    std::copy(other.m_data, other.m_data + other.m_end, this->m_data);
    return *this;
  };

  //=== [II] ITERATORS
  iterator begin() { return iterator{ &m_data[0] }; } //returns the pointer to the first element of the array
  iterator end() { return iterator{ m_data + m_end }; }
  const_iterator cbegin() const {return iterator{&m_data[0]};}; 
  const_iterator cend() const {return iterator{m_data + m_end};};




  // [III] Capacity
  [[nodiscard]] size_type size() const {return m_end;};
  [[nodiscard]] size_type capacity() const {return m_capacity;};
  [[nodiscard]] bool empty() const {return m_end == 0;};

  // [IV] Modifiers
  void clear(){
    m_end = 0;
    m_data = nullptr;
  };
  void push_front(const_reference value){
  };
  void push_back(const_reference value){
    if (this->capacity() == 0) this->reserve(10);
    else{
      this->reserve(m_capacity*2);
    }
    this->m_data[m_end] = value;
    this->m_end++;
  };
  void pop_back(){
    if (m_end > 0){
      this->m_end = m_end - 1;
      this->m_data[m_end].~T(); //Destroy the removed target
    }
  };
  void pop_front();

  iterator insert(iterator pos, const_reference value){
    size_type pos_idx = pos - this->begin();

    if (this->full()) {
        this->reserve(2 * this->m_capacity);
        pos = this->begin() + pos_idx; }
    while (pos_idx >= this->m_capacity) {
        this->reserve(2 * this->m_capacity);
        pos = this->begin() + pos_idx;}

    if (pos_idx < this->m_end) { 
        std::copy_backward(this->begin() + pos_idx, this->end(), this->end() + 1);
        this->m_end++; 
        *(this->begin() + pos_idx) = value; }
    else {
        std::fill(this->begin() + this->m_end, this->begin() + pos_idx, T{});
        this->m_end = pos_idx + 1; 
        *(this->begin() + pos_idx) = value; }


    return pos;

  };
  iterator insert(const_iterator pos, const_reference value){
    size_type pos_idx = pos - this->begin();

    if (this->full()) {
        this->reserve(2 * this->m_capacity);
        pos = this->begin() + pos_idx; }
    while (pos_idx >= this->m_capacity) {
        this->reserve(2 * this->m_capacity);
        pos = this->begin() + pos_idx;}

    if (pos_idx < this->m_end) { 
        std::copy_backward(this->begin() + pos_idx, this->end(), this->end() + 1);
        this->m_end++; 
        *(this->begin() + pos_idx) = value; }
    else {
        std::fill(this->begin() + this->m_end, this->begin() + pos_idx, T{});
        this->m_end = pos_idx + 1; 
        *(this->begin() + pos_idx) = value; }

    return pos;
  };

  template <typename InputItr>
  iterator insert(iterator pos, InputItr first, InputItr last){
    
    size_type pos_idx = pos - this->begin();
    size_type len  = last - first;
    size_type required_size = m_end + len;

    //Treat Memory Error (Reserve the biggest betwen m_capacity and required_size)
    if (required_size > this->m_capacity) {
    size_type new_capacity = std::max(2 * this->m_capacity, required_size);
    this->reserve(new_capacity);
    pos = this->begin() + pos_idx;
  }

  //The two cases
    if (pos_idx < this->m_end) { 
      std::copy_backward(this->begin() + pos_idx, this->end(), this->end() + len);
      std::destroy(this->begin() + pos_idx, this->end());
      std::copy(first, last, this->begin() + pos_idx); }
    else {
      std::fill(this->begin() + this->m_end, this->begin() + pos_idx, T{});
      
      std::copy(first, last, this->begin() + pos_idx); }
    this->m_end += len; 
    return pos;

  }
  template <typename InputItr>
  iterator insert(const_iterator pos, InputItr first, InputItr last){
    size_type pos_idx = pos - this->begin();
    size_type len  = last - first;
    size_type required_size = m_end + len;

    //Treat Memory Error (Reserve the biggest betwen m_capacity and required_size)
    if (required_size > this->m_capacity) {
    size_type new_capacity = std::max(2 * this->m_capacity, required_size);
    this->reserve(new_capacity);
    pos = this->begin() + pos_idx;
  }

  //The two cases
    if (pos_idx < this->m_end) { 
      std::copy_backward(this->begin() + pos_idx, this->end(), this->end() + len);
      std::copy(first, last, this->begin() + pos_idx); }
    else {
      std::fill(this->begin() + this->m_end, this->begin() + pos_idx, T{});
      std::copy(first, last, this->begin() + pos_idx); }
    this->m_end += len; 
    return pos;
  }

  iterator insert(iterator pos, const std::initializer_list<value_type> &ilist){
    return insert(pos, ilist.begin(), ilist.end());
  };

  iterator insert(const_iterator pos, const std::initializer_list<value_type> &ilist) {
    return insert(pos, ilist.begin(), ilist.end());
  };

  void reserve(size_type new_cap){
    if (new_cap > this->m_capacity){
      T* aux = m_data;
      m_data = new T[new_cap];
      m_capacity = new_cap;
      std::copy(aux, aux + m_end, this->m_data); 
      delete[] aux;
    }

  }
  void shrink_to_fit(){ this->m_capacity = this->m_end;};

  void assign(size_type count, const_reference value){
    for (size_type i = 0; i < this->m_end; ++i) {
      m_data[i].~T(); //Destroy every possible object in range
    }
    //Case the inputed value is bigger than the capacity, alloc new memory
    if (m_capacity < count) {
      if (m_data != nullptr) { delete[] m_data; }
      m_data = new T[count];
      m_capacity = count;
    }
    for (size_type i = 0; i < count ; ++i){//Assign values
      this->m_data[i] = value;
    }
    m_end = count;
  };

  void assign(const std::initializer_list<T> &ilist);
  template <typename InputItr> void assign(InputItr first, InputItr last);

  iterator erase(iterator first, iterator last) {
    if (first < begin() || last > end() || first > last) {
      throw std::out_of_range("Iterator is out of range");
    }

    size_type start_index { static_cast<size_type>(first - begin()) };
    size_type end_index { static_cast<size_type>(last - begin()) }; 
    
    for (size_type i { start_index }; i < end_index; ++i) {
        m_data[i].~T(); // destroy each object
    }

    size_type num_erased { end_index - start_index };

    for (size_type i { end_index }; i < m_end; ++i) {
      m_data[i - num_erased] = std::move(m_data[i]);
    }

    m_end -= num_erased;

    return begin() + start_index;
  };
  iterator erase(const_iterator first, const_iterator last) {
    if (first < cbegin() || last > cend() || first > last) {
      throw std::out_of_range("Iterator is out of range");
    }

    size_type start_index { static_cast<size_type>(first - cbegin()) };
    size_type end_index { static_cast<size_type>(last - cbegin()) }; 
    
    for (size_type i { start_index }; i < end_index; ++i) {
        m_data[i].~T(); // destroy each object
    }

    size_type num_erased { end_index - start_index };

    for (size_type i { end_index }; i < m_end; ++i) {
      m_data[i - num_erased] = std::move(m_data[i]);
    }

    m_end -= num_erased;

    return begin() + start_index;
  };

  iterator erase(const_iterator pos){
    if (pos < cbegin() || pos >= cend()) { //to ensure that pos is inside the vector
      throw std::out_of_range("Iterator is out of range.");
    }

    typename iterator::difference_type diff { pos - cbegin() }; //difference with sign

    if (diff < 0 || static_cast<size_type>(diff) >= m_end) {
      throw std::out_of_range("Iterator is out of range");
    }

    size_type index { static_cast<size_type>(diff) }; //converts diff, which is difference_type, to size_type

    m_data[index].~T(); //destroys

    for (size_type i = index; i < m_end - 1; ++i) {
      m_data[i] = std::move(m_data[i + 1]);
    }

    --m_end;

    return begin() + index;
  };
  iterator erase(iterator pos){
    if (pos < begin() || pos >= end()) { //to ensure that pos is inside the vector
      throw std::out_of_range("Iterator is out of range.");
    }

    typename iterator::difference_type diff { pos - begin() }; //difference with sign

    if (diff < 0 || static_cast<size_type>(diff) >= m_end) {
      throw std::out_of_range("Iterator is out of range");
    }

    size_type index { static_cast<size_type>(diff) }; //converts diff, which is difference_type, to size_type

    m_data[index].~T(); //destroys

    for (size_type i = index; i < m_end - 1; ++i) {
      m_data[i] = std::move(m_data[i + 1]);
    }

    --m_end;

    return begin() + index;
  }

  // [V] Element access
  const_reference back() const {return m_data[m_end - 1];};
  const_reference front() const {return m_data[0];};
  reference back(){return m_data[m_end - 1];};
  reference front() {return m_data[0];};
  const_reference operator[](size_type idx) const {return m_data[idx];}
  reference operator[](size_type idx) {return m_data[idx];}

  const_reference at(size_type pos) const{
    if (pos < 0 || pos >= m_end){throw std::out_of_range("Value not in list range!");}
    return m_data[pos];};

  reference at(size_type pos){
    if (pos < 0 || pos >= m_end){throw std::out_of_range("Value not in list range!");}
    return m_data[pos];};

  pointer data();
  const_reference data() const;

  // [VII] Friend functions.
  friend std::ostream &operator<<(std::ostream &os, const vector<T> &vec) {
    // O que eu quero imprimir???
    os << "{ ";
    for (auto i{0U}; i < vec.m_capacity; ++i) {
      if (i == vec.m_end) {
        os << "| ";
      }
      os << vec.m_data[i] << " ";
    }
    os << "}, m_end=" << vec.m_end << ", m_capacity=" << vec.m_capacity;
    return os;
  }

  friend void swap(vector<T> &first, vector<T> &second) noexcept {
    // enable ADL
    using std::swap;

    // Swap each member of the class.
    swap(first.m_end, second.m_end);
    swap(first.m_capacity, second.m_capacity);
    swap(first.m_data, second.m_data);
  }


  
};

// [VI] Operators
template <typename T> bool operator==(const vector<T> & lhs, const vector<T> & rhs){
  if (lhs.size() == rhs.size()){
    for(size_t i = 0; i < lhs.size() ; ++i){
      if (lhs[i] != rhs[i]) return false;
    }
    return true;
  }
  return false;
};

template <typename T> bool operator!=(const vector<T> & lhs, const vector<T> & rhs){
    if (lhs.size() == rhs.size()){
    for(size_t i = 0; i < lhs.size() ; ++i){
      if (lhs[i] != rhs[i]) return true;
    }
    return false;
  }
  return true;
};

} // namespace sc.

#endif
