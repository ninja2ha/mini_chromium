// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CRWINCORE_EXPORT_H_
#define MINI_CHROMIUM_SRC_CRWINCORE_EXPORT_H_

#include "cr_base/compiler_platform.h"

#if defined(MINI_CHROMIUM_COMPONENT_BUILD)
#if defined(MINI_CHROMIUM_COMPILER_MSVC)
#pragma warning(disable: 4251)

#if defined(CRWINCORE_IMPLEMENTATION)
#define CRWINCORE_EXPORT __declspec(dllexport)
#else
#define CRWINCORE_EXPORT __declspec(dllimport)
#endif  // defined(CRWINCORE_IMPLEMENTATION)

#else  // defined(CRWINCORE_IMPLEMENTATION)
#if defined(CRWINCORE_IMPLEMENTATION)
#define CRWINCORE_EXPORT __attribute__((visibility("default")))
#else
#define CRWINCORE_EXPORT
#endif  // defined(CRWINCORE_IMPLEMENTATION)
#endif

#else  // defined(MINI_CHROMIUM_COMPONENT_BUILD)
#define CRWINCORE_EXPORT
#endif

#endif  // MINI_CHROMIUM_SRC_CRWINCORE_EXPORT_H_