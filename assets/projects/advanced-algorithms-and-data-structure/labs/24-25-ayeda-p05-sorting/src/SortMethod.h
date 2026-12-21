/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 5: sorting
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 8/4/2025
 * File SortMethod.h: header file.
 */

#ifndef SORTMETHOD_H_
#define SORTMETHOD_H_

#include <iostream>

#include "ShowSortAlgorithm.h"
#include "SortAlgorithm.h"

template <class Key>
class InsertionSort;

template <class Key>
class SelectionSort;

template <class Key>
class BubbleSort;

template <class Key>
class ShakeSort;

template <class Key>
class HeapSort;

template <class Key>
class QuickSort;

template <class Key>
class ShellSort;

template <class Key>
class SortMethod {
 public:
  static SortMethod<Key>* create(const staticSequence<Key>&, const char*);

  virtual const staticSequence<Key> get_sequence() const = 0;

  virtual void sort(bool) = 0;

 protected:
  staticSequence<Key> sequence_;
  unsigned size_;
  explicit SortMethod(const staticSequence<Key>& sequence, unsigned size)
      : sequence_(sequence), size_(size) {}
};

template <class Key>
SortMethod<Key>* SortMethod<Key>::create(const staticSequence<Key>& sequence,
                                         const char* array) {
  if (std::string(array) == "InsertionSort") {
    return new InsertionSort<Key>(sequence, sequence.size());
  } else if (std::string(array) == "SelectionSort") {
    return new SelectionSort<Key>(sequence, sequence.size());
  } else if (std::string(array) == "BubbleSort") {
    return new BubbleSort<Key>(sequence, sequence.size());
  } else if (std::string(array) == "ShakeSort") {
    return new ShakeSort<Key>(sequence, sequence.size());
  } else if (std::string(array) == "HeapSort") {
    return new HeapSort<Key>(sequence, sequence.size());
  } else if (std::string(array) == "QuickSort") {
    return new QuickSort<Key>(sequence, sequence.size());
  } else if (std::string(array) == "ShellSort") {
    return new ShellSort<Key>(sequence, sequence.size());
  } else {
    throw SortBadMethod();
  }
}

template <class Key>
class InsertionSort : public SortMethod<Key> {
 public:
  explicit InsertionSort(const staticSequence<Key>& sequence, unsigned size)
      : SortMethod<Key>(sequence, size) {
    if (size == 0) {
      throw SortZeroSizeVector();
    }
  }

  const staticSequence<Key> get_sequence() const { return this->sequence_; }

  void sort(bool show_trace) {
    if (show_trace) {
      show_insertion_sort(this->sequence_, this->size_);
    } else {
      insertion_sort(this->sequence_, this->size_);
    }
  }
};

template <class Key>
class SelectionSort : public SortMethod<Key> {
 public:
  explicit SelectionSort(const staticSequence<Key>& sequence, unsigned size)
      : SortMethod<Key>(sequence, size) {
    if (size == 0) {
      throw SortZeroSizeVector();
    }
  }

  const staticSequence<Key> get_sequence() const { return this->sequence_; }

  void sort(bool show_trace) {
    if (show_trace) {
      show_selection_sort(this->sequence_, this->size_);
    } else {
      selection_sort(this->sequence_, this->size_);
    }
  }
};

template <class Key>
class BubbleSort : public SortMethod<Key> {
 public:
  explicit BubbleSort(const staticSequence<Key>& sequence, unsigned size)
      : SortMethod<Key>(sequence, size) {
    if (size == 0) {
      throw SortZeroSizeVector();
    }
  }

  const staticSequence<Key> get_sequence() const { return this->sequence_; }

  void sort(bool show_trace) {
    if (show_trace) {
      show_bubble_sort(this->sequence_, this->size_);
    } else {
      bubble_sort(this->sequence_, this->size_);
    }
  }
};

template <class Key>
class ShakeSort : public SortMethod<Key> {
 public:
  explicit ShakeSort(const staticSequence<Key>& sequence, unsigned size)
      : SortMethod<Key>(sequence, size) {
    if (size == 0) {
      throw SortZeroSizeVector();
    }
  }

  const staticSequence<Key> get_sequence() const { return this->sequence_; }

  void sort(bool show_trace) {
    if (show_trace) {
      show_shake_sort(this->sequence_, this->size_);
    } else {
      shake_sort(this->sequence_, this->size_);
    }
  }
};

template <class Key>
class HeapSort : public SortMethod<Key> {
 public:
  explicit HeapSort(const staticSequence<Key>& sequence, unsigned size)
      : SortMethod<Key>(sequence, size) {
    if (size == 0) {
      throw SortZeroSizeVector();
    }
  }

  const staticSequence<Key> get_sequence() const { return this->sequence_; }

  void sort(bool show_trace) {
    show_trace ? show_heap_sort(this->sequence_, this->size_)
               : heap_sort(this->sequence_, this->size_);
  }
};

template <class Key>
class QuickSort : public SortMethod<Key> {
 public:
  explicit QuickSort(const staticSequence<Key>& sequence, unsigned size)
      : SortMethod<Key>(sequence, size) {
    if (size == 0) {
      throw SortZeroSizeVector();
    }
  }

  const staticSequence<Key> get_sequence() const { return this->sequence_; }

  void sort(bool show_trace) {
    if (show_trace) {
      show_quick_sort(this->sequence_, this->size_);
    } else {
      quick_sort(this->sequence_, this->size_);
    }
  }
};

template <class Key>
class ShellSort : public SortMethod<Key> {
 public:
  ShellSort(const staticSequence<Key>& sequence, unsigned size)
      : SortMethod<Key>(sequence, size) {
    if (size == 0) {
      throw SortZeroSizeVector();
    }
  }

  const staticSequence<Key> get_sequence() const { return this->sequence_; }

  void sort(bool show_trace) {
    show_trace ? show_shell_sort(this->sequence_, this->size_)
               : shell_sort(this->sequence_, this->size_);
  }
};

#endif