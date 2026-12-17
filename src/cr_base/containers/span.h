// Copyright 2017 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CRBASE_CONTAINERS_SPAN_H_
#define MINI_CHROMIUM_SRC_CRBASE_CONTAINERS_SPAN_H_

#include <stddef.h>

#include <algorithm>
#include <array>
#include <iterator>
#include <limits>
#include <type_traits>
#include <utility>

#include "cr_base/logging/logging.h"
#include "cr_base/internal/template_util.h"
#include "cr_base/stl_util.h"
#include "cr_base/containers/internal/checked_iterators.h"
#include "cr_base/containers/internal/contiguous_iterator.h"

namespace cr {

// [views.constants]
constexpr size_t kDynamicExtent = std::numeric_limits<size_t>::max();

template <typename T, size_t Extent = kDynamicExtent>
class Span;

namespace internal {

template <size_t I>
using size_constant = std::integral_constant<size_t, I>;

template <typename T>
struct ExtentImpl : size_constant<kDynamicExtent> {};

template <typename T, size_t N>
struct ExtentImpl<T[N]> : size_constant<N> {};

template <typename T, size_t N>
struct ExtentImpl<std::array<T, N>> : size_constant<N> {};

template <typename T, size_t N>
struct ExtentImpl<cr::Span<T, N>> : size_constant<N> {};

template <typename T>
using Extent = ExtentImpl<remove_cvref_t<T>>;

template <typename T>
struct IsSpanImpl : std::false_type {};

template <typename T, size_t Extent>
struct IsSpanImpl<Span<T, Extent>> : std::true_type {};

template <typename T>
using IsNotSpan = negation<IsSpanImpl<std::decay_t<T>>>;

template <typename T>
struct IsStdArrayImpl : std::false_type {};

template <typename T, size_t N>
struct IsStdArrayImpl<std::array<T, N>> : std::true_type {};

template <typename T>
using IsNotStdArray = negation<IsStdArrayImpl<std::decay_t<T>>>;

template <typename T>
using IsNotCArray = negation<std::is_array<std::remove_reference_t<T>>>;

template <typename From, typename To>
using IsLegalDataConversion = std::is_convertible<From (*)[], To (*)[]>;

template <typename Iter, typename T>
using IteratorHasConvertibleReferenceType =
    IsLegalDataConversion<
        std::remove_reference_t<internal::iter_reference_t<Iter>>, T>;

template <typename Iter, typename T>
using EnableIfCompatibleContiguousIterator = std::enable_if_t<
    conjunction<IsContiguousIterator<Iter>,
                IteratorHasConvertibleReferenceType<Iter, T>>::value>;

template <typename Container, typename T>
using ContainerHasConvertibleData = IsLegalDataConversion<
    std::remove_pointer_t<decltype(cr::data(std::declval<Container>()))>,
    T>;

template <typename Container>
using ContainerHasIntegralSize =
    std::is_integral<decltype(cr::size(std::declval<Container>()))>;

template <typename From, size_t FromExtent, typename To, size_t ToExtent>
using EnableIfLegalSpanConversion =
    std::enable_if_t<(ToExtent == kDynamicExtent || ToExtent == FromExtent) &&
                     IsLegalDataConversion<From, To>::value>;

// SFINAE check if Array can be converted to a Span<T>.
template <typename Array, typename T, size_t Extent>
using EnableIfSpanCompatibleArray =
    std::enable_if_t<(Extent == kDynamicExtent ||
                      Extent == internal::Extent<Array>::value) &&
                     ContainerHasConvertibleData<Array, T>::value>;

// SFINAE check if Container can be converted to a Span<T>.
template <typename Container, typename T>
using IsSpanCompatibleContainer =
    conjunction<IsNotSpan<Container>,
                IsNotStdArray<Container>,
                IsNotCArray<Container>,
                ContainerHasConvertibleData<Container, T>,
                ContainerHasIntegralSize<Container>>;

template <typename Container, typename T>
using EnableIfSpanCompatibleContainer =
    std::enable_if_t<IsSpanCompatibleContainer<Container, T>::value>;

template <typename Container, typename T, size_t Extent>
using EnableIfSpanCompatibleContainerAndSpanIsDynamic =
    std::enable_if_t<IsSpanCompatibleContainer<Container, T>::value &&
                     Extent == kDynamicExtent>;

// A helper template for storing the size of a span. Spans with static extents
// don't require additional storage, since the extent itself is specified in the
// template parameter.
template <size_t Extent>
class ExtentStorage {
 public:
  constexpr explicit ExtentStorage(size_t size) noexcept {}
  constexpr size_t size() const noexcept { return Extent; }
};

// Specialization of ExtentStorage for dynamic extents, which do require
// explicit storage for the size.
template <>
struct ExtentStorage<kDynamicExtent> {
  constexpr explicit ExtentStorage(size_t size) noexcept : size_(size) {}
  constexpr size_t size() const noexcept { return size_; }

 private:
  size_t size_;
};

// must_not_be_dynamic_extent prevents |kDynamicExtent| from being returned in a
// constexpr context.
template <size_t kExtent>
constexpr size_t must_not_be_dynamic_extent() {
  static_assert(
      kExtent != kDynamicExtent,
      "EXTENT should only be used for containers with a static extent.");
  return kExtent;
}

}  // namespace internal

// A span is a value type that represents an array of elements of type T. Since
// it only consists of a pointer to memory with an associated size, it is very
// light-weight. It is cheap to construct, copy, move and use spans, so that
// users are encouraged to use it as a pass-by-value parameter. A span does not
// own the underlying memory, so care must be taken to ensure that a span does
// not outlive the backing store.
//
// span is somewhat analogous to StringPiece, but with arbitrary element types,
// allowing mutation if T is non-const.
//
// span is implicitly convertible from C++ arrays, as well as most [1]
// container-like types that provide a data() and size() method (such as
// std::vector<T>). A mutable Span<T> can also be implicitly converted to an
// immutable Span<const T>.
//
// Consider using a span for functions that take a data pointer and size
// parameter: it allows the function to still act on an array-like type, while
// allowing the caller code to be a bit more concise.
//
// For read-only data access pass a Span<const T>: the caller can supply either
// a Span<const T> or a Span<T>, while the callee will have a read-only view.
// For read-write access a mutable Span<T> is required.
//
// Without span:
//   Read-Only:
//     // std::string HexEncode(const uint8_t* data, size_t size);
//     std::vector<uint8_t> data_buffer = GenerateData();
//     std::string r = HexEncode(data_buffer.data(), data_buffer.size());
//
//  Mutable:
//     // ssize_t SafeSNPrintf(char* buf, size_t N, const char* fmt, Args...);
//     char str_buffer[100];
//     SafeSNPrintf(str_buffer, sizeof(str_buffer), "Pi ~= %lf", 3.14);
//
// With span:
//   Read-Only:
//     // std::string HexEncode(cr::Span<const uint8_t> data);
//     std::vector<uint8_t> data_buffer = GenerateData();
//     std::string r = HexEncode(data_buffer);
//
//  Mutable:
//     // ssize_t SafeSNPrintf(cr::Span<char>, const char* fmt, Args...);
//     char str_buffer[100];
//     SafeSNPrintf(str_buffer, "Pi ~= %lf", 3.14);
//
// Spans with "const" and pointers
// -------------------------------
//
// Const and pointers can get confusing. Here are vectors of pointers and their
// corresponding spans:
//
//   const std::vector<int*>        =>  cr::Span<int* const>
//   std::vector<const int*>        =>  cr::Span<const int*>
//   const std::vector<const int*>  =>  cr::Span<const int* const>
//
// Differences from the C++20 draft
// --------------------------------
//
// http://eel.is/c++draft/views contains the latest C++20 draft of std::span.
// Chromium tries to follow the draft as close as possible. Differences between
// the draft and the implementation are documented in subsections below.
//
// Differences from [span.objectrep]:
// - AsConstBytes() and AsBytes() return spans of uint8_t instead of
//   std::byte (std::byte is a C++17 feature)
//
// Differences from [span.cons]:
// - Constructing a static span (i.e. Extent != kDynamicExtent) from a dynamic
//   sized container (e.g. std::vector) requires an explicit conversion (in the
//   C++20 draft this is simply UB)
//
// Differences from [span.obs]:
// - empty() is marked with WARN_UNUSED_RESULT instead of [[nodiscard]]
//   ([[nodiscard]] is a C++17 feature)
//
// Furthermore, all constructors and methods are marked noexcept due to the lack
// of exceptions in Chromium.
//
// Due to the lack of class template argument deduction guides in C++14
// appropriate MakeSpan() utility functions are provided.

// [span], class template span
template <typename T, size_t Extent>
class Span : public internal::ExtentStorage<Extent> {
 private:
  using ExtentStorage = internal::ExtentStorage<Extent>;

 public:
  using element_type = T;
  using value_type = std::remove_cv_t<T>;
  using size_type = size_t;
  using difference_type = ptrdiff_t;
  using pointer = T*;
  using reference = T&;
  using iterator = internal::CheckedContiguousIterator<T>;
  // TODO(https://crbug.com/828324): Drop the const_iterator typedef once gMock
  // supports containers without this nested type.
  using const_iterator = iterator;
  using reverse_iterator = std::reverse_iterator<iterator>;
  static constexpr size_t extent = Extent;

  // [span.cons], span constructors, copy, assignment, and destructor
  constexpr Span() noexcept : ExtentStorage(0), data_(nullptr) {
    static_assert(Extent == kDynamicExtent || Extent == 0, "Invalid Extent");
  }

  template <typename It,
            typename = internal::EnableIfCompatibleContiguousIterator<It, T>>
  constexpr Span(It first, size_t count) noexcept
      : ExtentStorage(count), data_(cr::to_address(first)) {
    CR_CHECK(Extent == kDynamicExtent || Extent == count);
  }

  template <
      typename It,
      typename End,
      typename = internal::EnableIfCompatibleContiguousIterator<It, T>,
      typename = std::enable_if_t<!std::is_convertible<End, size_t>::value>>
  constexpr Span(It begin, End end) noexcept : Span(begin, end - begin) {
    CR_CHECK(begin <= end);
  }

  template <
      size_t N,
      typename = internal::EnableIfSpanCompatibleArray<T (&)[N], T, Extent>>
  constexpr Span(T (&array)[N]) noexcept : Span(cr::data(array), N) {}

  template <
      typename U,
      size_t N,
      typename =
          internal::EnableIfSpanCompatibleArray<std::array<U, N>&, T, Extent>>
  constexpr Span(std::array<U, N>& array) noexcept
      : Span(cr::data(array), N) {}

  template <typename U,
            size_t N,
            typename = internal::
                EnableIfSpanCompatibleArray<const std::array<U, N>&, T, Extent>>
  constexpr Span(const std::array<U, N>& array) noexcept
      : Span(cr::data(array), N) {}

  // Conversion from a container that has compatible cr::data() and integral
  // cr::size().
  template <
      typename Container,
      typename =
          internal::EnableIfSpanCompatibleContainerAndSpanIsDynamic<Container&,
                                                                    T,
                                                                    Extent>>
  constexpr Span(Container& container) noexcept
      : Span(cr::data(container), cr::size(container)) {}

  template <
      typename Container,
      typename = internal::EnableIfSpanCompatibleContainerAndSpanIsDynamic<
          const Container&,
          T,
          Extent>>
  constexpr Span(const Container& container) noexcept
      : Span(cr::data(container), cr::size(container)) {}

  constexpr Span(const Span& other) noexcept = default;

  // Conversions from spans of compatible types and extents: this allows a
  // Span<T> to be seamlessly used as a Span<const T>, but not the other way
  // around. If extent is not dynamic, OtherExtent has to be equal to Extent.
  template <
      typename U,
      size_t OtherExtent,
      typename =
          internal::EnableIfLegalSpanConversion<U, OtherExtent, T, Extent>>
  constexpr Span(const Span<U, OtherExtent>& other)
      : Span(other.data(), other.size()) {}

  constexpr Span& operator=(const Span& other) noexcept = default;
  ~Span() noexcept = default;

  // [span.sub], span subviews
  template <size_t Count>
  constexpr Span<T, Count> first() const noexcept {
    static_assert(Count <= Extent, "Count must not exceed Extent");
    CR_CHECK(Extent != kDynamicExtent || Count <= size());
    return {data(), Count};
  }

  template <size_t Count>
  constexpr Span<T, Count> last() const noexcept {
    static_assert(Count <= Extent, "Count must not exceed Extent");
    CR_CHECK(Extent != kDynamicExtent || Count <= size());
    return {data() + (size() - Count), Count};
  }

  template <size_t Offset, size_t Count = kDynamicExtent>
  constexpr Span<T,
                 (Count != kDynamicExtent
                      ? Count
                      : (Extent != kDynamicExtent ? Extent - Offset
                                                  : kDynamicExtent))>
  subspan() const noexcept {
    static_assert(Offset <= Extent, "Offset must not exceed Extent");
    static_assert(Count == kDynamicExtent || Count <= Extent - Offset,
                  "Count must not exceed Extent - Offset");
    CR_CHECK(Extent != kDynamicExtent || Offset <= size());
    CR_CHECK(Extent != kDynamicExtent || Count == kDynamicExtent ||
             Count <= size() - Offset);
    return {data() + Offset, Count != kDynamicExtent ? Count : size() - Offset};
  }

  constexpr Span<T, kDynamicExtent> first(size_t count) const noexcept {
    CR_CHECK(count <= size());
    return {data(), count};
  }

  constexpr Span<T, kDynamicExtent> last(size_t count) const noexcept {
    CR_CHECK(count <= size());
    return {data() + (size() - count), count};
  }

  constexpr Span<T, kDynamicExtent> subspan(size_t offset,
                                            size_t count = kDynamicExtent) const
      noexcept {
    CR_CHECK(offset <= size());
    CR_CHECK(count == kDynamicExtent || count <= size() - offset);
    return {data() + offset, count != kDynamicExtent ? count : size() - offset};
  }

  // [span.obs], span observers
  constexpr size_t size() const noexcept { return ExtentStorage::size(); }
  constexpr size_t size_bytes() const noexcept { return size() * sizeof(T); }
  constexpr bool empty() const noexcept CR_WARN_UNUSED_RESULT {
    return size() == 0;
  }

  // [span.elem], span element access
  constexpr T& operator[](size_t idx) const noexcept {
    CR_CHECK(idx < size());
    return *(data() + idx);
  }

  constexpr T& front() const noexcept {
    static_assert(Extent == kDynamicExtent || Extent > 0,
                  "Extent must not be 0");
    CR_CHECK(Extent != kDynamicExtent || !empty());
    return *data();
  }

  constexpr T& back() const noexcept {
    static_assert(Extent == kDynamicExtent || Extent > 0,
                  "Extent must not be 0");
    CR_CHECK(Extent != kDynamicExtent || !empty());
    return *(data() + size() - 1);
  }

  constexpr T* data() const noexcept { return data_; }

  // [span.iter], span iterator support
  constexpr iterator begin() const noexcept {
    return iterator(data_, data_ + size());
  }

  constexpr iterator end() const noexcept {
    return iterator(data_, data_ + size(), data_ + size());
  }

  constexpr reverse_iterator rbegin() const noexcept {
    return reverse_iterator(end());
  }

  constexpr reverse_iterator rend() const noexcept {
    return reverse_iterator(begin());
  }

  // (AI GEN): Maybe unsafe
  // Performs a deep copy of the elements referenced by `other` to those
  // referenced by `this`. The spans must be the same size.
  //
  // If it's known the spans can not overlap, `copy_from_nonoverlapping()`
  // provides an unsafe alternative that avoids intermediate copies.
  //
  template<typename U = element_type,
           std::enable_if_t<!std::is_const<U>::value &&
                            std::is_same<U, element_type>::value>* = nullptr>
  constexpr void copy_from(Span<const element_type, extent> other) {
    // Using `<=` to compare pointers to different allocations is UB;
    // reinterpret_cast is the workaround.
    if (reinterpret_cast<uintptr_t>(to_address(begin())) <=
        reinterpret_cast<uintptr_t>(to_address(other.begin()))) {
      std::copy(other.begin(), other.end(), begin());
    } else {
      std::copy_backward(other.begin(), other.end(), end());
    }
  }
  
  // (AI GEN): Maybe unsafe
  // Like `copy_from()`, but allows the source to be smaller than this span, and
  // will only copy as far as the source size, leaving the remaining elements of
  // this span unwritten.
  //
  // (Not in `std::`; allows caller code to elide repeated size information and
  // makes it easier to preserve fixed-extent spans in the process.)
  template <
      typename R,
      size_t N = internal::Extent<R>,
      std::enable_if_t<
          !std::is_const<element_type>::value &&
              (N <= extent || N == kDynamicExtent) &&
              std::is_convertible<R&&, cr::Span<const element_type>>::value,
          int> = 0>
  constexpr void copy_prefix_from(R&& other) {
    copy_prefix_from_impl(
        std::forward<R>(other),
        std::integral_constant<bool, N == kDynamicExtent>{});
  }

 private:
  // (AI GEN): Maybe unsafe
  template <typename R>
  constexpr void copy_prefix_from_impl(R&& other, std::true_type) {
    first(other.size()).copy_from(std::forward<R>(other));
  }

  // (AI GEN): Maybe unsafe
  template <typename R>
  constexpr void copy_prefix_from_impl(R&& other, std::false_type) {
    first<internal::Extent<R>>().copy_from(std::forward<R>(other));
  }

  T* data_;
};

// Span<T, Extent>::extent can not be declared inline prior to C++17, hence this
// definition is required.
template <class T, size_t Extent>
constexpr size_t Span<T, Extent>::extent;

// [span.objectrep], views of object representation
template <typename T, size_t X>
Span<const uint8_t, (X == kDynamicExtent ? kDynamicExtent : sizeof(T) * X)>
AsConstBytes(Span<T, X> s) noexcept {
  return {reinterpret_cast<const uint8_t*>(s.data()), s.size_bytes()};
}

template <typename T,
          size_t X,
          typename = std::enable_if_t<!std::is_const<T>::value>>
Span<uint8_t, (X == kDynamicExtent ? kDynamicExtent : sizeof(T) * X)>
AsBytes(Span<T, X> s) noexcept {
  return {reinterpret_cast<uint8_t*>(s.data()), s.size_bytes()};
}

// Type-deducing helpers for constructing a span.
template <int&... ExplicitArgumentBarrier, typename It, typename EndOrSize>
constexpr auto MakeSpan(It it, EndOrSize end_or_size) noexcept {
  using T = std::remove_reference_t<internal::iter_reference_t<It>>;
  return Span<T>(it, end_or_size);
}

// MakeSpan utility function that deduces both the span's value_type and extent
// from the passed in argument.
//
// Usage: auto span = cr::MakeSpan(...);
template <int&... ExplicitArgumentBarrier, typename Container>
constexpr auto MakeSpan(Container&& container) noexcept {
  using T =
      std::remove_pointer_t<decltype(cr::data(std::declval<Container>()))>;
  using Extent = internal::Extent<Container>;
  return Span<T, Extent::value>(std::forward<Container>(container));
}

// MakeSpan utility function that allows callers to explicit specify the span's
// extent, the value_type is deduced automatically. This is useful when passing
// a dynamically sized container to a method expecting static spans, when the
// container is known to have the correct size.
//
// Note: This will CR_CHECK that N indeed matches size(container).
//
// Usage: auto static_span = cr::MakeSpan<N>(...);
template <size_t N,
          int&... ExplicitArgumentBarrier,
          typename It,
          typename EndOrSize>
constexpr auto MakeSpan(It it, EndOrSize end_or_size) noexcept {
  using T = std::remove_reference_t<internal::iter_reference_t<It>>;
  return Span<T, N>(it, end_or_size);
}

template <size_t N, int&... ExplicitArgumentBarrier, typename Container>
constexpr auto MakeSpan(Container&& container) noexcept {
  using T =
      std::remove_pointer_t<decltype(cr::data(std::declval<Container>()))>;
  return Span<T, N>(cr::data(container), cr::size(container));
}

}  // namespace cr

// CR_EXTENT returns the size of any type that can be converted to a |cr::Span|
// with definite extent, i.e. everything that is a contiguous storage of some
// sort with static size. Specifically, this works for std::array in a constexpr
// context. Note:
//   * |cr::size| should be preferred for plain arrays.
//   * In run-time contexts, functions such as |std::array::size| should be
//     preferred.
#define CR_EXTENT(x)                                        \
  ::cr::internal::must_not_be_dynamic_extent<decltype( \
      ::cr::MakeSpan(x))::extent>()

#endif  // MINI_CHROMIUM_SRC_CRBASE_CONTAINERS_SPAN_H_