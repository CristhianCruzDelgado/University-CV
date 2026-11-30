/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 5: sorting
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 8/4/2025
 * File SortAlgorithm.h: header file.
 */

#ifndef SORTALGORITHM_H_
#define SORTALGORITHM_H_

#include <iostream>

#include "Sequence.h"

/* QUADRATIC SORTING ALGORITHMS */

// LOOP 1:
// STEP 1: traverse the sequence
// STEP 2: check whether the left number is greater
// STEP 3:: YES 3.1: swap NO 3.2:
//
// i -> iteration (type unsigned)
// x -> element to sort (type Key)
// j -> any position before the element to sort (type unsigned)
//
// EXAMPLE:
// ({1}, {3}, {2})
// i = 1
// x = {3}
// FOR LOOP: {
// j = 1
// 1 > 0 and {1} > {3} FALSE
// }
// i = 2
// x = {2}
// FOR LOOP: {
// j = 2
// 2 > 0 and {3} > {2} TRUE: swap({3}, {1})
// j = 1
// 1 > 0 and {1} > {2} FALSE
// }
// ({1}, {2}, {3})

template <class Key>
void insertion_sort(staticSequence<Key>& sequence, const unsigned size) {
  for (unsigned i = 1; i < size; i++) {
    Key x = sequence[i];
    for (unsigned j = i; (j > 0) && (sequence[j - 1] > x); j--) {
      sequence.swap(j - 1, j);
    }
  }
}

// LOOP 1:
// STEP 1: traverse the sequence
// STEP 2: find the minimum
// STEP 3: swap
//
// i   -> iteration (type unsigned)
// min -> position to sort with the smallest value (type unsigned)
// j   -> any position to sort (type unsigned)
//
// EXAMPLE:
// ({1}, {3}, {2})
// i = 0
// min = 0
// FOR LOOP: {
// j = 0 + 1
// 1 < 3 TRUE: {1} > {3} FALSE
// }
// 0 != 0 FALSE
// i = 1
// min = 1;
// FOR LOOP: {
// j = 1 + 1
// 2 < 3 TRUE: {3} > {2} TRUE: min = 2
// }
// 1 != 2 TRUE: swap({3}, {2})
// i = 2
// min = 2;
// FOR LOOP: {
// j = 2 + 1
// 3 < 3 FALSE
// }
// 2 != 2 FALSE
// ({1}, {2}, {3})

template <class Key>
void selection_sort(staticSequence<Key>& sequence, const unsigned size) {
  for (unsigned i = 0; i < size - 1; i++) {
    unsigned min = i;
    for (int j = i + 1; j < size; j++) {
      if (sequence[min] > sequence[j]) {
        min = j;
      }
    }
    if (i != min) {  // optimization
      sequence.swap(i, min);
    }
  }
}

// LOOP 1:
// STEP 1: traverse the sequence backwards
// STEP 2: check whether the left number is greater
// STEP 3:: YES 3.1: swap NO 3.2: nothing
//
// i -> iteration (type unsigned)
// j -> position to sort (type unsigned)
//
// EXAMPLE:
// ({1}, {3}, {2})
// i = 1
// FOR LOOP: {
// j = 3 - 1
// 2 >= 1 TRUE: {3} > {2} TRUE: swap({3}, {2})
// j = 2 - 1
// 1 >= 1 TRUE: {1} > {2} FALSE
// j = 1 - 1
// 0 >= 1 FALSE
// }
// i = 2
// FOR LOOP: {
// j = 3 - 1
// 2 >= 2 TRUE: {2} > {3} FALSE
// j = 2 - 1
// 1 >= 2 FALSE
// }
// ({1}, {2}, {3})

template <class Key>
void bubble_sort(staticSequence<Key>& sequence, const unsigned size) {
  for (unsigned i = 1; i < size; i++) {
    bool is_swap = false;  // optimization
    for (unsigned j = size - 1; j >= i; j--) {
      if (sequence[j - 1] > sequence[j]) {
        sequence.swap(j - 1, j);
        is_swap = true;  // optimization
      }
    }
    if (!is_swap) {  // optimization
      break;         //
    }
  }
}

// LOOP 1:
// STEP 1: traverse the sequence backwards and check whether the left number is greater
// STEP 2:: YES 2.1: swap NO 2.2: next
//
// STEP 3: traverse the sequence and check whether the left number is greater
// STEP 4:: YES 4.1: swap NO 4.2: next
//
// begin  -> first unsorted position (type unsigned)
// end    -> last unsorted position (type unsigned)
// sorted -> last sorted position (type unsigned)
// i      -> position to sort (type unsigned)
//
// EXAMPLE:
// ({1}, {3}, {2})
// begin = 1
// end = 3 - 1
// sorted = 0
// WHILE LOOP {
//   FOR LOOP {
//   i = 2
//   2 >= 1 TRUE: {3} > {2} TRUE: swap({3}, {2})
//   sorted = 2
//   i = 1
//   1 >= 1 TRUE: {1} > {2} FALSE
//   }
//   begin = 2 + 1
//   FOR LOOP {
//   i = 3
//   3 <= 2 FALSE
//   }
//   end = 2 - 1
// }
// ({1}, {2}, {3})

template <class Key>
void shake_sort(staticSequence<Key>& sequence, const unsigned size) {
  unsigned begin = 1, end = size - 1, sorted = 0;
  while (begin < end) {
    bool is_swap = false;  // optimization
    for (unsigned i = end; i >= begin; i--) {
      if (sequence[i - 1] > sequence[i]) {
        sequence.swap(i - 1, i);
        is_swap = true;  // optimization
        sorted = i;
      }
    }
    begin = sorted + 1;
    for (unsigned i = begin; i <= end; i++) {
      if (sequence[i - 1] > sequence[i]) {
        sequence.swap(i - 1, i);
        is_swap = true;  // optimization
        sorted = i;
      }
    }
    end = sorted - 1;
    if (!is_swap) {  // optimization
      break;         //
    }
  }
}

/* LOGARITHMIC SORTING ALGORITHMS */

// LOOP 1:
// STEP 1: treat the sequence as a heap
// STEP 2: build the heap bottom-up
//
// LOOP 2:
// STEP 1: traverse the heap
// STEP 2: swap the root with the last node
//
// FUNCTION:
// STEP 1::: OP1 1.1: if there is only a left child, pick it
//           OP2 1.2: if the left child is greater, pick it
//           OP3 1.3: if the right child is greater, pick it
// STEP 2: swap
//
// i      -> any position (type int)
// max    -> left or right child (type unsigned)
// child1 -> left child in the heap (type unsigned)
// child2 -> right child in the heap (type unsigned)

template <class Key>
void max_heap(int i, staticSequence<Key>& sequence, const unsigned size) {
  while (2 * i <= size) {
    unsigned max, child1 = 2 * i, child2 = child1 + 1;
    if (child2 >= size) {
      max = child1;
    } else if (sequence[child1] > sequence[child2]) {
      max = child1;
    } else {
      max = child2;
    }
    if (sequence[max] <= sequence[i]) {
      break;
    } else {
      sequence.swap(i, max);
      i = max;
    }
  }
}

template <class Key>
void heap_sort(staticSequence<Key>& sequence, const unsigned size) {
  for (int i = size / 2; i >= 0; i--) {
    max_heap(i, sequence, size);
  }
  for (int i = size - 1; i > 1; i--) {
    sequence.swap(0, i);
    max_heap(0, sequence, i - 1);
  }
}

// LOOP 1:
// STEP 1: find the middle key of the sequence
// STEP 2: traverse the sequence in both directions
// STEP 3:: ASCENDING PASS 3.1: stop when the key is less than the element
//          DESCENDING PASS 3.2: stop when the key is greater than the element
// STEP 4: swap
// STEP 5: stop when they cross
//
// RECURSION:
// STEP 1: repeat with the elements smaller and greater than the key
//
// x -> middle element (type Key)
// b -> first position of the sequence (type unsigned)
// e -> last position of the sequence (type unsigned)

template <class Key>
void qsort(staticSequence<Key>& sequence, unsigned begin, unsigned end) {
  if (begin >= end) {
    return;
  }
  unsigned b = begin, e = end;
  Key x = sequence[(b + e) / 2];
  while (b <= e) {
    while (sequence[b] < x) {
      b++;
    }
    while (x < sequence[e]) {
      e--;
    }
    if (b <= e) {
      sequence.swap(b, e);
      b++;
      if (e > 0) {
        e--;
      }
    }
  }
  if (begin < e) {
    qsort(sequence, begin, e);
  }
  if (b < end) {
    qsort(sequence, b, end);
  }
}

template <class Key>
void quick_sort(staticSequence<Key>& sequence, const unsigned size) {
  qsort(sequence, 0, size - 1);
}

/* OTHER ALGORITHMS */

// LOOP 1:
// STEP 1: sort the elements at distance δ
// STEP 2: reduce δ
//
// δ -> distance between elements (type unsigned)
// i -> position to sort (type unsigned)
// x -> element to sort (type Key)
// j -> any position to sort (type unsigned)

template <class Key>
void shell_sort(staticSequence<Key>& sequence, const unsigned size) {
  unsigned delta = size;
  while (delta > 1) {
    delta = (5 * delta - 1) / 11;
    if (delta == 0) {
      delta = 1;
    }
    for (unsigned i = delta; i < size; i++) {
      Key x = sequence[i];
      unsigned j = i;
      while ((j >= delta) && (x < sequence[j - delta])) {
        sequence[j] = sequence[j - delta];
        j = j - delta;
      }
      sequence[j] = x;
    }
  }
}

#endif