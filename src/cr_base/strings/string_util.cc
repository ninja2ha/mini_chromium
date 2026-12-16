// Copyright 2013 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_base/strings/string_util.h"

#include "cr_base/memory/no_destructor.h"
#include "cr_base/strings/string_piece.h"
#include "cr_base/strings/internal/string_util_internal.h"
#include "cr_base/strings/utf_string_conversion_utils.h"

namespace cr {

// -- WriteInto ----------------------------------------------------------------

char* WriteInto(std::string* str, size_t length_with_null) {
  return internal::WriteIntoT(str, length_with_null);
}

char16_t* WriteInto(std::u16string* str, size_t length_with_null) {
  return internal::WriteIntoT(str, length_with_null);
}

char32_t* WriteInto(std::u32string* str, size_t length_with_null) {
  return internal::WriteIntoT(str, length_with_null);
}

wchar_t* WriteInto(std::wstring* str, size_t length_with_null) {
  return internal::WriteIntoT(str, length_with_null);
}

// -- Copies -------------------------------------------------------------------

size_t CopyTo(char* dst, const char* src, size_t dst_size) {
  return internal::lcpyT(dst, src, dst_size);
}

size_t CopyTo(char16_t* dst, const char16_t* src, size_t dst_size) {
  return internal::lcpyT(dst, src, dst_size);
}

size_t CopyTo(char32_t* dst, const char32_t* src, size_t dst_size) {
  return internal::lcpyT(dst, src, dst_size);
}

size_t CopyTo(wchar_t* dst, const wchar_t* src, size_t dst_size) {
  return internal::lcpyT(dst, src, dst_size);
}


// -- IsStringASCII ------------------------------------------------------------

bool IsStringASCII(StringPiece str) {
  return internal::DoIsStringASCII(str.data(), str.length());
}

bool IsStringASCII(StringPiece16 str) {
  return internal::DoIsStringASCII(str.data(), str.length());
}

bool IsStringASCII(StringPiece32 str) {
  return internal::DoIsStringASCII(str.data(), str.length());
}

bool IsStringASCII(WStringPiece str) {
  return internal::DoIsStringASCII(str.data(), str.length());
}

// -- FindFirstNonASCII --------------------------------------------------------

size_t FindFirstNonASCII(StringPiece str) {
  return internal::FindFirstNonASCII(str.data(), str.length());
}

size_t FindFirstNonASCII(StringPiece16 str) {
  return internal::FindFirstNonASCII(str.data(), str.length());
}

size_t FindFirstNonASCII(StringPiece32 str) {
  return internal::FindFirstNonASCII(str.data(), str.length());
}

size_t FindFirstNonASCII(WStringPiece str) {
  return internal::FindFirstNonASCII(str.data(), str.length());
}

// -- ToLowerASCII / ToUpperASCII ----------------------------------------------

// lower
std::string ToLowerASCII(StringPiece str) {
  return internal::ToLowerASCIIImpl(str);
}

std::u16string ToLowerASCII(StringPiece16 str) {
  return internal::ToLowerASCIIImpl(str);
}

std::u32string ToLowerASCII(StringPiece32 str) {
  return internal::ToLowerASCIIImpl(str);
}

std::wstring ToLowerASCII(WStringPiece str) {
  return internal::ToLowerASCIIImpl(str);
}

// upper
std::string ToUpperASCII(StringPiece str) {
  return internal::ToUpperASCIIImpl(str);
}

std::u16string ToUpperASCII(StringPiece16 str) {
  return internal::ToUpperASCIIImpl(str);
}

std::u32string ToUpperASCII(StringPiece32 str) {
  return internal::ToUpperASCIIImpl(str);
}

std::wstring ToUpperASCII(WStringPiece str) {
  return internal::ToUpperASCIIImpl(str);
}

// -- CompareCaseInsensitiveASCII ----------------------------------------------

int CompareCaseInsensitiveASCII(StringPiece a, StringPiece b) {
  return internal::CompareCaseInsensitiveASCIIT(a, b);
}

int CompareCaseInsensitiveASCII(StringPiece16 a, StringPiece16 b) {
  return internal::CompareCaseInsensitiveASCIIT(a, b);
}

int CompareCaseInsensitiveASCII(StringPiece32 a, StringPiece32 b) {
  return internal::CompareCaseInsensitiveASCIIT(a, b);
}

int CompareCaseInsensitiveASCII(WStringPiece a, WStringPiece b) {
  return internal::CompareCaseInsensitiveASCIIT(a, b);
}

// -- EqualsCaseInsensitiveASCII -----------------------------------------------

bool EqualsCaseInsensitiveASCII(StringPiece a, StringPiece b) {
  return a.size() == b.size() &&
         internal::CompareCaseInsensitiveASCIIT(a, b) == 0;
}

bool EqualsCaseInsensitiveASCII(StringPiece16 a, StringPiece16 b) {
  return a.size() == b.size() &&
         internal::CompareCaseInsensitiveASCIIT(a, b) == 0;
}

bool EqualsCaseInsensitiveASCII(StringPiece32 a, StringPiece32 b) {
  return a.size() == b.size() &&
         internal::CompareCaseInsensitiveASCIIT(a, b) == 0;
}

bool EqualsCaseInsensitiveASCII(WStringPiece a, WStringPiece b) {
  return a.size() == b.size() &&
    internal::CompareCaseInsensitiveASCIIT(a, b) == 0;
}

// -- LowerCaseEqualsASCII -----------------------------------------------------

bool LowerCaseEqualsASCII(StringPiece str, StringPiece lowercase_ascii) {
  return internal::DoLowerCaseEqualsASCII(str, lowercase_ascii);
}

bool LowerCaseEqualsASCII(StringPiece16 str, StringPiece lowercase_ascii) {
  return internal::DoLowerCaseEqualsASCII(str, lowercase_ascii);
}

bool LowerCaseEqualsASCII(StringPiece32 str, StringPiece lowercase_ascii) {
  return internal::DoLowerCaseEqualsASCII(str, lowercase_ascii);
}

bool LowerCaseEqualsASCII(WStringPiece str, StringPiece lowercase_ascii) {
  return internal::DoLowerCaseEqualsASCII(str, lowercase_ascii);
}

// -- EqualsASCII --------------------------------------------------------------

bool EqualsASCII(StringPiece16 str, StringPiece ascii) {
  return std::equal(ascii.begin(), ascii.end(), str.begin(), str.end());
}

bool EqualsASCII(StringPiece32 str, StringPiece ascii) {
  return std::equal(ascii.begin(), ascii.end(), str.begin(), str.end());
}

bool EqualsASCII(WStringPiece str, StringPiece ascii) {
  return std::equal(ascii.begin(), ascii.end(), str.begin(), str.end());
}

// -- StartsWith / EndsWith ----------------------------------------------------

// StartsWith
bool StartsWith(StringPiece str,
                StringPiece search_for,
                CompareCase case_sensitivity) {
  return internal::StartsWithT(str, search_for, case_sensitivity);
}

bool StartsWith(StringPiece16 str,
                StringPiece16 search_for,
                CompareCase case_sensitivity) {
  return internal::StartsWithT(str, search_for, case_sensitivity);
}

bool StartsWith(StringPiece32 str,
                StringPiece32 search_for,
                CompareCase case_sensitivity) {
  return internal::StartsWithT(str, search_for, case_sensitivity);
}

bool StartsWith(WStringPiece str,
                WStringPiece search_for,
                CompareCase case_sensitivity) {
  return internal::StartsWithT(str, search_for, case_sensitivity);
}

// EndsWith
bool EndsWith(StringPiece str,
              StringPiece search_for,
              CompareCase case_sensitivity) {
  return internal::EndsWithT(str, search_for, case_sensitivity);
}

bool EndsWith(StringPiece16 str,
              StringPiece16 search_for,
              CompareCase case_sensitivity) {
  return internal::EndsWithT(str, search_for, case_sensitivity);
}

bool EndsWith(StringPiece32 str,
              StringPiece32 search_for,
              CompareCase case_sensitivity) {
  return internal::EndsWithT(str, search_for, case_sensitivity);
}

bool EndsWith(WStringPiece str,
              WStringPiece search_for,
              CompareCase case_sensitivity) {
  return internal::EndsWithT(str, search_for, case_sensitivity);
}

// -- EmptyString --------------------------------------------------------------

const std::string& EmptyString() {
  static const cr::NoDestructor<std::string> s;
  return *s;
}

const std::u16string& EmptyString16() {
  static const cr::NoDestructor<std::u16string> s16;
  return *s16;
}

const std::u32string& EmptyString32() {
  static const cr::NoDestructor<std::u32string> s32;
  return *s32;
}

const std::wstring& EmptyWString() {
  static const cr::NoDestructor<std::wstring> ws;
  return *ws;
}

// -- ContainsOnlyChars --------------------------------------------------------

bool ContainsOnlyChars(StringPiece input, StringPiece characters) {
  return input.find_first_not_of(characters) == StringPiece::npos;
}

bool ContainsOnlyChars(StringPiece16 input, StringPiece16 characters) {
  return input.find_first_not_of(characters) == StringPiece16::npos;
}

bool ContainsOnlyChars(StringPiece32 input, StringPiece32 characters) {
  return input.find_first_not_of(characters) == StringPiece16::npos;
}

bool ContainsOnlyChars(WStringPiece input, WStringPiece characters) {
  return input.find_first_not_of(characters) == WStringPiece::npos;
}

// -- ReplaceChars -------------------------------------------------------------

bool ReplaceChars(StringPiece input,
                  StringPiece replace_chars,
                  StringPiece replace_with,
                  std::string* output) {
  return internal::ReplaceCharsT(input, replace_chars, replace_with, output);
}

bool ReplaceChars(StringPiece16 input,
                  StringPiece16 replace_chars,
                  StringPiece16 replace_with,
                  std::u16string* output) {
  return internal::ReplaceCharsT(input, replace_chars, replace_with, output);
}

bool ReplaceChars(StringPiece32 input,
                  StringPiece32 replace_chars,
                  StringPiece32 replace_with,
                  std::u32string* output) {
  return internal::ReplaceCharsT(input, replace_chars, replace_with, output);
}

bool ReplaceChars(WStringPiece input,
                  WStringPiece replace_chars,
                  WStringPiece replace_with,
                  std::wstring* output) {
  return internal::ReplaceCharsT(input, replace_chars, replace_with, output);
}

// -- RemoveChars --------------------------------------------------------------

bool RemoveChars(StringPiece input, 
                 StringPiece remove_chars, 
                 std::string* output) {
  return internal::ReplaceCharsT(input, remove_chars, StringPiece(), output);
}

bool RemoveChars(StringPiece16 input,
                 StringPiece16 remove_chars,
                 std::u16string* output) {
  return internal::ReplaceCharsT(input, remove_chars, StringPiece16(), output);
}

bool RemoveChars(StringPiece32 input,
                 StringPiece32 remove_chars,
                 std::u32string* output) {
  return internal::ReplaceCharsT(input, remove_chars, StringPiece32(), output);
}

bool RemoveChars(WStringPiece input,
                 WStringPiece remove_chars,
                 std::wstring* output) {
  return internal::ReplaceCharsT(input, remove_chars, WStringPiece(), output);
}

// -- TrimString ---------------------------------------------------------------

bool TrimString(StringPiece input,
                StringPiece trim_chars,
                std::string* output) {
  return internal::TrimStringT(input, trim_chars, TRIM_ALL, output) !=
         TRIM_NONE;
}

bool TrimString(StringPiece16 input,
                StringPiece16 trim_chars,
                std::u16string* output) {
  return internal::TrimStringT(input, trim_chars, TRIM_ALL, output) !=
         TRIM_NONE;
}

bool TrimString(StringPiece32 input,
                StringPiece32 trim_chars,
                std::u32string* output) {
  return internal::TrimStringT(input, trim_chars, TRIM_ALL, output) !=
         TRIM_NONE;
}

bool TrimString(WStringPiece input,
                WStringPiece trim_chars,
                std::wstring* output) {
  return internal::TrimStringT(input, trim_chars, TRIM_ALL, output) !=
         TRIM_NONE;
}

// -- TrimStringPiece ----------------------------------------------------------

StringPiece TrimString(StringPiece input,
                       StringPiece trim_chars,
                       TrimPositions positions) {
  return internal::TrimStringPieceT(input, trim_chars, positions);
}

StringPiece16 TrimString(StringPiece16 input,
                         StringPiece16 trim_chars,
                         TrimPositions positions) {
  return internal::TrimStringPieceT(input, trim_chars, positions);
}

StringPiece32 TrimString(StringPiece32 input,
                         StringPiece32 trim_chars,
                         TrimPositions positions) {
  return internal::TrimStringPieceT(input, trim_chars, positions);
}

WStringPiece TrimString(WStringPiece input,
                        WStringPiece trim_chars,
                        TrimPositions positions) {
  return internal::TrimStringPieceT(input, trim_chars, positions);
}

// -- Whitespace ---------------------------------------------------------------

bool IsUnicodeWhitespace(uint32_t c) {
  // kWhitespaceUTF32 is a NULL-terminated string
  for (const char32_t* cur = kWhitespaceUTF32; *cur; ++cur) {
    if (*cur == c)
      return true;
  }
  return false;
}

// -- TrimWhitespace -----------------------------------------------------------

TrimPositions TrimWhitespaceASCII(StringPiece input,
                                  TrimPositions positions,
                                  std::string* output) {
  return internal::TrimStringT(input, StringPiece(kWhitespaceASCII), 
                               positions, output);
}

StringPiece TrimWhitespaceASCII(StringPiece input, 
                                TrimPositions positions) {
  return internal::TrimStringPieceT(input, StringPiece(kWhitespaceASCII), 
                                    positions);
}

TrimPositions TrimWhitespace(StringPiece16 input,
                             TrimPositions positions,
                             std::u16string* output) {
  return internal::TrimStringT(input, StringPiece16(kWhitespaceUTF16),
                               positions, output);
}

StringPiece16 TrimWhitespace(StringPiece16 input,
                             TrimPositions positions) {
  return internal::TrimStringPieceT(input, StringPiece16(kWhitespaceUTF16), 
                                    positions);
}

TrimPositions TrimWhitespace(StringPiece32 input,
                             TrimPositions positions,
                             std::u32string* output) {
  return internal::TrimStringT(input, StringPiece32(kWhitespaceUTF32),
                               positions, output);
}

StringPiece32 TrimWhitespace(StringPiece32 input,
                             TrimPositions positions) {
  return internal::TrimStringPieceT(input, StringPiece32(kWhitespaceUTF32), 
                                    positions);
}

TrimPositions TrimWhitespace(WStringPiece input,
                             TrimPositions positions,
                             std::wstring* output) {
  return internal::TrimStringT(input, WStringPiece(kWhitespaceWide), 
                               positions, output);
}

WStringPiece TrimWhitespace(WStringPiece input, 
                            TrimPositions positions) {
  return internal::TrimStringPieceT(input, WStringPiece(kWhitespaceWide), 
                                    positions);
}

// -- CollapseWhitespace -------------------------------------------------------

std::string CollapseWhitespaceASCII(StringPiece text,
                                    bool trim_sequences_with_line_breaks) {
  return internal::CollapseWhitespaceT(text, trim_sequences_with_line_breaks);
}

std::u16string CollapseWhitespace(StringPiece16 text,
                                  bool trim_sequences_with_line_breaks) {
  return internal::CollapseWhitespaceT(text, trim_sequences_with_line_breaks);
}

std::u32string CollapseWhitespace(StringPiece32 text,
                                  bool trim_sequences_with_line_breaks) {
  return internal::CollapseWhitespaceT(text, trim_sequences_with_line_breaks);
}

std::wstring CollapseWhitespaceASCII(WStringPiece text,
                                     bool trim_sequences_with_line_breaks) {
  return internal::CollapseWhitespaceT(text, trim_sequences_with_line_breaks);
}

// -- UTF8 ---------------------------------------------------------------------

bool IsStringUTF8(StringPiece str) {
  return internal::DoIsStringUTF8<IsValidCharacter>(str);
}

bool IsStringUTF8AllowingNoncharacters(StringPiece str) {
  return internal::DoIsStringUTF8<IsValidCodepoint>(str);
}

// --

char HexDigitToInt(char c) {
  CR_DCHECK(IsAsciiHexDigit(c));
  if (c >= '0' && c <= '9')
    return static_cast<char>(c - '0');
  return (c >= 'A' && c <= 'F') ? static_cast<char>(c - 'A' + 10)
    : static_cast<char>(c - 'a' + 10);
}

}  // namesapce cr