// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CRMOJO_MOJO_EXPORT_H_
#define MINI_CHROMIUM_SRC_CRMOJO_MOJO_EXPORT_H_

#include "cr_base/compiler_platform.h"

#if defined(MINI_CHROMIUM_COMPONENT_BUILD)
#if defined(MINI_CHROMIUM_COMPILER_MSVC)
#pragma warning(disable: 4251)

#if defined(CRMOJO_IMPLEMENTATION)
#define CRMOJO_EXPORT __declspec(dllexport)
#else
#define CRMOJO_EXPORT __declspec(dllimport)
#endif  // defined(CRMOJO_IMPLEMENTATION)

#else  // defined(CRMOJO_IMPLEMENTATION)
#if defined(CRMOJO_IMPLEMENTATION)
#define CRMOJO_EXPORT __attribute__((visibility("default")))
#else
#define CRMOJO_EXPORT
#endif  // defined(CRMOJO_IMPLEMENTATION)
#endif

#else  // defined(MINI_CHROMIUM_COMPONENT_BUILD)
#define CRMOJO_EXPORT
#endif

#endif  // MINI_CHROMIUM_SRC_CRMOJO_MOJO_EXPORT_H_