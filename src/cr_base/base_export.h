// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CRBASE_BASE_EXPORT_H_
#define MINI_CHROMIUM_SRC_CRBASE_BASE_EXPORT_H_

#include "cr_base/compiler_platform.h"

#if defined(MINI_CHROMIUM_COMPONENT_BUILD)

#if defined(MINI_CHROMIUM_COMPILER_MSVC)
#pragma warning(disable: 4251)
#if defined(CRBASE_IMPLEMENTATION)
#define CRBASE_EXPORT __declspec(dllexport)
#else
#define CRBASE_EXPORT __declspec(dllimport)
#endif  // defined(CRBASE_IMPLEMENTATION)

#elif defined(MINI_CHROMIUM_COMPILER_GCC)
#if defined(CRBASE_IMPLEMENTATION)
#define CRBASE_EXPORT __attribute__((visibility("default")))
#else
#define CRBASE_EXPORT
#endif  // defined(CRBASE_IMPLEMENTATION)

#else  // defined(MINI_CHROMIUM_COMPILER_GCC)
#error Please add support for your compipler in cr_base/base_export.h

#endif // defined(MINI_CHROMIUM_COMPILER_MSVC)

#else  // defined(MINI_CHROMIUM_COMPONENT_BUILD)
#define CRBASE_EXPORT
#endif

#endif  // MINI_CHROMIUM_SRC_CRBASE_BASE_EXPORT_H_