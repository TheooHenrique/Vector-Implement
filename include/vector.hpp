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
#include <memory>           // std::unique_ptr, std::destroy
#include <stdexcept>        // std::out_of_range
#include <vector>

/*!
 * @file vector.hpp
 * @description
 * This program implements a `sc::vector` sequence container
 * @author	Haniel Lucas Machado Rocha
 * @author  Theo Henrique da Silva Borges
 * @date	June, 10th 2025.
 */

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

  //=== Public Aliases
  public:
  using size_type = unsigned long;   //!< The size type.
  using value_type = T;              //!< The value type.
  using pointer = value_type *;      //!< Pointer to a value in the container.
  using reference = value_type &;    //!< Reference to a value in the container.
  using const_reference = const T &; //!< Const ref to a value in the container.

  //=== Private members ===
  private:

  /**
   * @brief Checks if the vector has reached its maximum capacity.
   * @return `true` if size is equal to capacity, `false` otherwise.
   */
  [[nodiscard]] bool full() const {return m_end == m_capacity;};

  T* m_data;             //!< Área de armazenamento.
  size_type m_capacity;  //!< Capacidade do array.
  size_type m_end;       //!< Marca o final do vetor ou indica a quantidade de elementos.

  public:

  /**
   * @class iterator
   * @brief A random access iterator that allows reading and writing the elements of the vector.
   */
  class iterator {
    public:

    //=== Iterator Aliases ===
    using iterator_category = std::random_access_iterator_tag;
    using size_type = unsigned long;   //!< The size type.
    using difference_type = long int;  //! The difference type
    using value_type = T;              //!< The value type.
    using pointer = value_type*;      //!< Pointer to a value in the container.
    using reference = value_type&;    //!< Reference to a value in the container.
    using const_reference = const T &; //!< Const ref to a value in the container.
    using const_pointer = const value_type*; //!< Const pointer to a value in the container.
    

    private:
    T* m_ptr; //!< The raw pointer to the vector element.

    public:
    /**
     * @brief Constructs an iterator
     * @param ptr The pointer to initialize the iterator.
     */
    iterator(T* ptr = nullptr) : m_ptr {ptr}{ }


    //=== Access Operator ===
    reference operator*(){ return *m_ptr; }

    //=== Assignment Operator ===
    constexpr iterator& operator=(const iterator&) = default;

    /// Prefix increment (++it)
    iterator& operator++() {
      ++m_ptr;
      return *this;
    }

    /// Postfix increment (it++)
    iterator operator++(int) {
      iterator temp{ *this };
      m_ptr++;
      return temp;
    }

    /// Prefix decrement (--it)
    iterator operator--() {
      --m_ptr;
      return *this;
    }

    /// Postfix decrement (it--)
    iterator operator--(int) {
      iterator temp{ *this };
      m_ptr--;
      return temp;
    }


    //=== Calculating Operators ===
    difference_type operator-(const iterator& other){ return {this->m_ptr - other.m_ptr};}
    
    //=== Offset Options ===

    /**
     * @brief Addition operator (integer + iterator).
     * @param n The offset to add.
     * @param it The iterator to offset.
     * @return New iterator pointing to n positions after it.
     */
    friend iterator operator+(int n, iterator it){return it.m_ptr + n;}

    /**
     * @brief Addition operator (iterator + integer).
     * @param it The iterator to offset.
     * @param n The offset to add.
     * @return New iterator pointing to n positions after it.
     */
    friend iterator operator+(iterator it, int n){return it.m_ptr + n;}

    /**
     * @brief Subtraction operator (iterator - integer).
     * @param it The iterator to offset.
     * @param n The offset to subtract.
     * @return New iterator pointing to n positions before it.
     */
    friend iterator operator-(iterator it, int n){return it.m_ptr - n;}

    /**
     * @brief Compound addition assignment operator.
     * @param n The offset to add.
     * @return Reference to the modified iterator.
     */
    iterator operator+=(int n){ this->m_ptr += n; return *this;}

    /**
     * @brief Compound subtraction assignment operator.
     * @param n The offset to subtract.
     * @return Reference to the modified iterator.
     */
    iterator operator-=(int n){ this->m_ptr -= n; return *this;}

    //=== Comparison Operators ===

    /**
     * @brief Equality comparison operator for iterators.
     * @param other The iterator to compare with.
     * @return true if both iterators point to the same element, false otherwise.
     */
    bool operator==(const iterator& other) const { return (m_ptr == other.m_ptr); }

    /**
     * @brief Inequality comparison operator for iterators.
     * @param other The iterator to compare with.
     * @return true if iterators point to different elements, false otherwise.
     */
    bool operator!=(const iterator& other) const { return (m_ptr != other.m_ptr); }

    /**
     * @brief Less-than comparison operator for iterators.
     * @param other The iterator to compare with.
     * @return true if this iterator points to an earlier element than other, false otherwise.
     */
    bool operator<(const iterator& other) const {return (m_ptr < other.m_ptr);}

    /**
     * @brief Greater-than comparison operator for iterators.
     * @param other The iterator to compare with.
     * @return true if this iterator points to a later element than other, false otherwise.
     */
    bool operator>(const iterator& other) const {return (m_ptr > other.m_ptr);}

    /**
     * @brief Less-than-or-equal comparison operator for iterators.
     * @param other The iterator to compare with.
     * @return true if this iterator points to same or earlier element than other, false otherwise.
     */
    bool operator<=(const iterator& other) const {return (m_ptr <= other.m_ptr);}

    /**
     * @brief Greater-than-or-equal comparison operator for iterators.
     * @param other The iterator to compare with.
     * @return true if this iterator points to same or later element than other, false otherwise.
     */
    bool operator>=(const iterator& other) const {return (m_ptr >= other.m_ptr);}

  };

  /**
   * @class const_iterator
   * @brief A random access iterator that allows reading (but not modifying) the elements of the vector.
   */
  class const_iterator {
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
    const T* m_ptr; //!< The raw pointer to the vector element.

    public:
    /**
     * @brief Constructs a const_iterator.
     * @param ptr The pointer to initialize the iterator.
     */
    explicit const_iterator(const T* ptr = nullptr) : m_ptr {ptr}{ } //explicit key to ensure that there are no automatic conversions from pointers to const_iterator objects


    //=== Only-Reading Acess Operator ===
    const_reference operator*() const { return *m_ptr; }

    //=== Assignment Operator ===
    constexpr const_iterator& operator=(const const_iterator&) = default;

    /// Prefix increment (++it)
    const_iterator& operator++() {
      ++m_ptr;
      return *this;
    }
    /// Postfix increment (it++)
    const_iterator operator++(int) {
      const_iterator temp{ *this };
      m_ptr++;
      return temp;
    }

    /// Prefix decrement (--it)
    const_iterator operator--() {
      --m_ptr;
      return *this;
    }

    /// Prefix decrement (it--)
    const_iterator operator--(int) {
      const_iterator temp{ *this };
      m_ptr--;
      return temp;
    }

    //=== Comparison Operators ===

    /**
     * @brief Equality comparison operator for const_iterators.
     * @param other The const_iterator to compare with.
     * @return true if both iterators point to the same element, false otherwise.
     */
    bool operator==(const const_iterator& other) const { return (m_ptr == other.m_ptr); }

    /**
     * @brief Inequality comparison operator for const_iterators.
     * @param other The const_iterator to compare with.
     * @return true if iterators point to different elements, false otherwise.
     */
    bool operator!=(const const_iterator& other) const { return (m_ptr != other.m_ptr); } //needed for the end function to work

  };

  //=== [I] SPECIAL MEMBERS (6 OF THEM)


  /**
   * @brief Default constructor that creates an empty vector with zero capacity.
   */
  vector(){ //constructor that creates empty vector with zero capacity
    m_data = new T[0];
    m_capacity = 0;
    m_end = 0;
  }

  /**
   * @brief Constructs a vector with a given capacity.
   * @param cp The initial capacity of the vector.
   */
  explicit vector(size_type cp) {
    m_data = new T[cp];
    m_capacity = cp;
    m_end = 0;
    for (size_type i = 0; i < cp; ++i){
      m_data[m_end] = T(); 
      m_end++;
    }
  }

  /// Destructor
  virtual ~vector() {delete[] m_data;}

  /**
   * @brief Constructs a vector from an initializer list.
   * @param il The initializer list to copy elements from.
   */
  vector(const std::initializer_list<T> &il) {
    m_capacity = il.size();
    m_end = il.size();
    m_data = new T[m_capacity];
    size_t i = 0;
    for (const auto& value : il) {
        m_data[i++] = value;
    }
  }

  /**
   * @brief Copy constructor.
   * @param other The vector to copy from.
   */
  vector(const vector& other){
    m_data = new T[other.capacity()];
    m_capacity = other.m_capacity;
    m_end = other.m_end;
    std::copy(other.m_data, other.m_data + other.m_end, this->m_data);
  };

  /**
   * @brief Constructs a vector from a range of elements.
   * @tparam InputItr The iterator type.
   * @param first Iterator to the first element in the range.
   * @param last Iterator to one past the last element in the range.
   */
  template <typename InputItr> vector(InputItr first, InputItr last){
    auto len = last - first;
    m_data = new T[len];
    m_capacity = len;
    std::copy(first, last, m_data);
    m_end = len;
  }

  /**
   * @brief Copy assignment operator.
   * @param other The vector to copy from.
   * @return Reference to the assigned vector.
   */
  vector& operator=(const vector& other){
    this->reserve(other.capacity());
    m_data = new T[other.capacity()];
    m_capacity = other.capacity();
    m_end = other.m_end;
    std::copy(other.m_data, other.m_data + other.m_end, this->m_data);
    return *this;
  };

  //=== [II] ITERATORS

  /**
   * @brief Returns an iterator to the first element.
   * @return Iterator to the first element.
   */
  iterator begin() { return iterator{ &m_data[0] }; }

  /**
   * @brief Returns an iterator to one past the last element.
   * @return Iterator to one past the last element.
   */
  iterator end() { return iterator{ m_data + m_end }; }

   /**
   * @brief Returns a const_iterator to the first element.
   * @return iterator to the first element.
   */
  const_iterator cbegin() const {return iterator{&m_data[0]};}; 

  /**
   * @brief Returns a const_iterator to one past the last element.
   * @return iterator to the first element.
   */
  const_iterator cend() const {return iterator{m_data + m_end};};


  // [III] Capacity

  /**
   * @brief Returns the number of elements in the vector.
   * @return The number of elements.
   */
  [[nodiscard]] size_type size() const {return m_end;};

  /**
   * @brief Returns the capacity of the vector.
   * @return The capacity.
   */
  [[nodiscard]] size_type capacity() const {return m_capacity;};

  /**
   * @brief Checks if the vector is empty.
   * @return `true` if empty, `false` otherwise.
   */
  [[nodiscard]] bool empty() const {return m_end == 0;};


  // [IV] Modifiers

  /**
   * @brief Clears the contents of the vector.
   */
  void clear(){
    m_end = 0;
    m_data = nullptr;
  };

  void push_front(const_reference value){
  };

  /**
   * @brief Adds an element to the end of the vector.
   * @param value The value to add.
   */
  void push_back(const_reference value){
    if (this->capacity() == 0) this->reserve(10);
    else{
      this->reserve(m_capacity*2);
    }
    this->m_data[m_end] = value;
    this->m_end++;
  };

  /**
   * @brief Removes the last element of the vector.
   */
  void pop_back(){
    if (m_end > 0){
      this->m_end = m_end - 1;
      this->m_data[m_end].~T(); //Destroy the removed target
    }
  };

  void pop_front();

  /**
   * @brief Inserts an element at the specified position.
   * @param pos Iterator to the position before which the element will be inserted.
   * @param value The value to insert.
   * @return Iterator to the inserted element.
   */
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

  /**
   * @brief Inserts an element at the specified position (const_iterator version).
   * @param pos Iterator to the position before which the element will be inserted.
   * @param value The value to insert.
   * @return Iterator to the inserted element.
   */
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

  /**
   * @brief Inserts a range of elements at the specified position.
   * @tparam InputItr The iterator type.
   * @param pos Iterator to the position before which the elements will be inserted.
   * @param first Iterator to the first element in the range.
   * @param last Iterator to one past the last element in the range.
   * @return Iterator to the first inserted element.
   */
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

   /**
   * @brief Inserts a range of elements at the specified position (const_iterator version).
   * @tparam InputItr The iterator type.
   * @param pos Iterator to the position before which the elements will be inserted.
   * @param first Iterator to the first element in the range.
   * @param last Iterator to one past the last element in the range.
   * @return Iterator to the first inserted element.
   */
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

  /**
   * @brief Inserts elements from an initializer list at the specified position.
   * @param pos Iterator to the position before which the elements will be inserted.
   * @param ilist The initializer list containing elements to insert.
   * @return Iterator to the first inserted element.
   */
  iterator insert(iterator pos, const std::initializer_list<value_type> &ilist){
    return insert(pos, ilist.begin(), ilist.end());
  };

  /**
   * @brief Inserts elements from an initializer list at the specified position (const_iterator version).
   * @param pos Iterator to the position before which the elements will be inserted.
   * @param ilist The initializer list containing elements to insert.
   * @return Iterator to the first inserted element.
   */
  iterator insert(const_iterator pos, const std::initializer_list<value_type> &ilist) {
    return insert(pos, ilist.begin(), ilist.end());
  };

  /**
   * @brief Increases the capacity of the vector to a value greater than or equal to new_cap.
   * @param new_cap The new capacity.
   */
  void reserve(size_type new_cap){
    if (new_cap > this->m_capacity){
      T* aux = m_data;
      m_data = new T[new_cap];
      m_capacity = new_cap;
      std::copy(aux, aux + m_end, this->m_data); 
      delete[] aux;
    }
  }

  /**
   * @brief Reduces memory usage by freeing unused memory.
   */
  void shrink_to_fit(){ this->m_capacity = this->m_end;};

  /**
   * @brief Replaces the contents with count copies of value.
   * @param count The new size of the container.
   * @param value The value to initialize elements of the container with.
   */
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

  /**
   * @brief Erases elements in the range [first, last).
   * @param first Iterator to the first element to erase.
   * @param last Iterator to one past the last element to erase.
   * @return Iterator following the last removed element.
   */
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

  /**
   * @brief Erases elements in the range [first, last) (const_iterator version).
   * @param first Iterator to the first element to erase.
   * @param last Iterator to one past the last element to erase.
   * @return Iterator following the last removed element.
   */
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

  /**
   * @brief Erases the element at pos.
   * @param pos Iterator to the element to erase.
   * @return Iterator following the last removed element.
   */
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

  /**
   * @brief Erases the element at pos (iterator version).
   * @param pos Iterator to the element to erase.
   * @return Iterator following the last removed element.
   */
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

  /**
   * @brief Returns a const reference to the last element.
   * @return Const reference to the last element.
   */
  const_reference back() const {return m_data[m_end - 1];};

  /**
   * @brief Returns a const reference to the first element.
   * @return Const reference to the first element.
   */
  const_reference front() const {return m_data[0];};

  /**
   * @brief Returns a reference to the last element.
   * @return Reference to the last element.
   */
  reference back(){return m_data[m_end - 1];};

  /**
   * @brief Returns a reference to the first element.
   * @return Reference to the first element.
   */
  reference front() {return m_data[0];};

  /**
   * @brief Returns a const reference to the element at position idx.
   * @param idx Index of the element to access.
   * @return Const reference to the element.
   */
  const_reference operator[](size_type idx) const {return m_data[idx];}

  /**
   * @brief Returns a reference to the element at position idx.
   * @param idx Index of the element to access.
   * @return Reference to the element.
   */
  reference operator[](size_type idx) {return m_data[idx];}

  /**
   * @brief Returns a const reference to the element at position pos with bounds checking.
   * @param pos Index of the element to access.
   * @return Const reference to the element.
   * @throw std::out_of_range if pos is out of range.
   */
  const_reference at(size_type pos) const{
    if (pos < 0 || pos >= m_end){throw std::out_of_range("Value not in list range!");}
    return m_data[pos];};

  /**
   * @brief Returns a reference to the element at position pos with bounds checking.
   * @param pos Index of the element to access.
   * @return Reference to the element.
   * @throw std::out_of_range if pos is out of range.
   */
  reference at(size_type pos){
    if (pos < 0 || pos >= m_end){throw std::out_of_range("Value not in list range!");}
    return m_data[pos];};


  // [VII] Friend functions.

  /**
   * @brief Output stream operator for vector.
   * @param os The output stream.
   * @param vec The vector to output.
   * @return Reference to the output stream.
   */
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

  /**
   * @brief Swaps the contents of two vectors.
   * @param first The first vector.
   * @param second The second vector.
   */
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

/**
 * @brief Equality comparison operator for vectors.
 * @tparam T The type of elements in the vectors.
 * @param lhs The left-hand side vector.
 * @param rhs The right-hand side vector.
 * @return `true` if vectors are equal, `false` otherwise.
 */
template <typename T> bool operator==(const vector<T> & lhs, const vector<T> & rhs){
  if (lhs.size() == rhs.size()){
    for(size_t i = 0; i < lhs.size() ; ++i){
      if (lhs[i] != rhs[i]) return false;
    }
    return true;
  }
  return false;
};

/**
 * @brief Inequality comparison operator for vectors.
 * @tparam T The type of elements in the vectors.
 * @param lhs The left-hand side vector.
 * @param rhs The right-hand side vector.
 * @return `true` if vectors are not equal, `false` otherwise.
 */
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
