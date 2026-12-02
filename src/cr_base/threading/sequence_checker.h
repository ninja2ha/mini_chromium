// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CRBASE_SEQUENCE_CHECKER_H_
#define MINI_CHROMIUM_SRC_CRBASE_SEQUENCE_CHECKER_H_

#include "cr_base/logging/logging.h"
#include "cr_base/strings/string_piece.h"
#include "cr_base/threading/sequence_checker_impl.h"
#include "cr_base/compiler_platform.h"

// SequenceChecker is a helper class used to help verify that some methods of a
// class are called sequentially (for thread-safety).
//
// Use the macros below instead of the SequenceChecker directly so that the
// unused member doesn't result in an extra byte (four when padded) per
// instance in production.
//
// This class is much prefered to ThreadChecker for thread-safety checks.
// ThreadChecker should only be used for classes that are truly thread-affine
// (use thread-local-storage or a third-party API that does).
//
// Usage:
//   class MyClass {
//    public:
//     MyClass() {
//       // Detaching on construction is necessary for objects that are
//       // constructed on one sequence and forever after used from another
//       // sequence.
//       CR_DETACH_FROM_SEQUENCE(my_sequence_checker_);
//     }
//
//     ~MyClass() {
//       // SequenceChecker doesn't automatically check it's destroyed on origin
//       // sequence for the same reason it's sometimes detached in the
//       // constructor. It's okay to destroy off sequence if the owner
//       // otherwise knows usage on the associated sequence is done. If you're
//       // not detaching in the constructor, you probably want to explicitly
//       // check in the destructor.
//       CR_DCHECK_CALLED_ON_VALID_SEQUENCE(my_sequence_checker_);
//     }
//     void MyMethod() {
//       CR_DCHECK_CALLED_ON_VALID_SEQUENCE(my_sequence_checker_);
//       ... (do stuff) ...
//       MyOtherMethod();
//     }
//
//     void MyOtherMethod() {
//       foo_ = 42;
//     }
//
//    private:
//      // a CR_DCHECK build will not compile if the member is accessed and these
//      // conditions are not met.
//     int foo_;
//
//     CR_SEQUENCE_CHECKER(my_sequence_checker_);
//   }

#define CR_SEQUENCE_CHECKER_INTERNAL_CONCAT2(a, b) a##b
#define CR_SEQUENCE_CHECKER_INTERNAL_CONCAT(a, b) \
  CR_SEQUENCE_CHECKER_INTERNAL_CONCAT2(a, b)
#define CR_SEQUENCE_CHECKER_INTERNAL_UID(prefix) \
  CR_SEQUENCE_CHECKER_INTERNAL_CONCAT(prefix, __LINE__)

#if CR_DCHECK_IS_ON()
#define CR_SEQUENCE_CHECKER(name) cr::SequenceChecker name
#define CR_DCHECK_CALLED_ON_VALID_SEQUENCE(name, ...)                   \
  cr::ScopedValidateSequenceChecker CR_SEQUENCE_CHECKER_INTERNAL_UID(   \
      scoped_validate_sequence_checker_)(name, ##__VA_ARGS__)
#define CR_DETACH_FROM_SEQUENCE(name) (name).DetachFromSequence()
#else  // CR_DCHECK_IS_ON()
// A no-op expansion that can be followed by a semicolon at class level.
#define CR_SEQUENCE_CHECKER(name) static_assert(true, "")
#define CR_DCHECK_CALLED_ON_VALID_SEQUENCE(name, ...) \
  CR_EAT_STREAM_PARAMETERS(true)
#define CR_DETACH_FROM_SEQUENCE(name)
#endif  // CR_DCHECK_IS_ON()

namespace cr {

// Do nothing implementation, for use in release mode.
//
// Note: You should almost always use the SequenceChecker class (through the
// above macros) to get the right version for your build configuration.
// Note: This is marked with "context" capability in order to support
// thread_annotations.h.
class SequenceCheckerDoNothing {
 public:
  SequenceCheckerDoNothing() = default;

  // Moving between matching sequences is allowed to help classes with
  // SequenceCheckers that want a default move-construct/assign.
  SequenceCheckerDoNothing(SequenceCheckerDoNothing&& other) = default;
  SequenceCheckerDoNothing& operator=(SequenceCheckerDoNothing&& other) =
      default;
  SequenceCheckerDoNothing(const SequenceCheckerDoNothing&) = delete;
  SequenceCheckerDoNothing& operator=(const SequenceCheckerDoNothing&) = delete;

  bool CalledOnValidSequence() const CR_WARN_UNUSED_RESULT {
    return true;
  }
  void DetachFromSequence() {}
};

#if CR_DCHECK_IS_ON()
using SequenceChecker = SequenceCheckerImpl;
#else
using SequenceChecker = SequenceCheckerDoNothing;
#endif  // DCHECK_IS_ON()

#if CR_DCHECK_IS_ON()
class ScopedValidateSequenceChecker {
 public:
  explicit ScopedValidateSequenceChecker(const SequenceChecker& checker) {
    CR_DCHECK(checker.CalledOnValidSequence());
  }

  explicit ScopedValidateSequenceChecker(const SequenceChecker& checker,
                                         const StringPiece& msg) {
    CR_DCHECK(checker.CalledOnValidSequence()) << msg;
  }

  ~ScopedValidateSequenceChecker() {}

 private:
};
#endif

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_SEQUENCE_CHECKER_H_