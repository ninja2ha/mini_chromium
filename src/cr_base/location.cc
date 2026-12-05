// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_base/location.h"

#if defined(MINI_CHROMIUM_COMPILER_MSVC)
#include <intrin.h>
#endif

#include "cr_base/strings/string_number_conversions.h"
#include "cr_base/strings/stringprintf.h"
#include "cr_base/memory/no_destructor.h"
#include "cr_base/compiler_specific.h"

namespace cr {

Location::Location() = default;
Location::Location(const Location& other) = default;

Location::Location(const char* file_name, const void* program_counter)
    : file_name_(file_name), program_counter_(program_counter) {}

Location::Location(const char* function_name,
                   const char* file_name,
                   int line_number,
                   const void* program_counter)
    : function_name_(function_name),
      file_name_(file_name),
      line_number_(line_number),
      program_counter_(program_counter) {
  // The program counter should not be null except in a default constructed
  // (empty) Location object. This value is used for identity, so if it doesn't
  // uniquely identify a location, things will break.
  //
  // The program counter isn't supported in NaCl so location objects won't work
  // properly in that context.
  CR_DCHECK(program_counter);
}

std::string Location::ToString() const {
  if (has_source_info()) {
    return std::string(function_name_) + "@" + file_name_ + ":" +
           NumberToString(line_number_);
  }
  return StringPrintf("pc:%p", program_counter_);
}

#if defined(MINI_CHROMIUM_COMPILER_MSVC)
#define RETURN_ADDRESS() _ReturnAddress()
#elif defined(MINI_CHROMIUM_COMPILER_GCC)
#define RETURN_ADDRESS() \
  __builtin_extract_return_addr(__builtin_return_address(0))
#else
#define RETURN_ADDRESS() nullptr
#endif

// static
CR_NOINLINE Location Location::CreateFromHere(const char* file_name) {
  return Location(file_name, RETURN_ADDRESS());
}

// static
CR_NOINLINE Location Location::CreateFromHere(const char* function_name,
                                              const char* file_name,
                                              int line_number) {
  return Location(function_name, file_name, line_number, RETURN_ADDRESS());
}

// static 
CR_NOINLINE const Location& Location::Empty() {
  static cr::NoDestructor<Location> location([]{
    return Location(nullptr, nullptr, 0, nullptr);
  }());
  return *location;
}

//------------------------------------------------------------------------------
CR_NOINLINE const void* GetProgramCounter() {
  return RETURN_ADDRESS();
}

}  // namespace cr