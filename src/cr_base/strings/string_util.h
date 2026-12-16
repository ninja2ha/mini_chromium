// Copyright 2013 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169


// This file defines utility functions for working with strings.
#ifndef MINI_CHROMIUM_SRC_CRBASE_STRINGS_STRING_ASCII_STRING_UTIL_H_
#define MINI_CHROMIUM_SRC_CRBASE_STRINGS_STRING_ASCII_STRING_UTIL_H_

#include <type_traits>

#include "cr_base/base_export.h"
#include "cr_base/strings/string_piece.h"

namespace cr {

// -- WriteInto ------------------------------------------------------------

// Reserves enough memory in |str| to accommodate |length_with_null| characters,
// sets the size of |str| to |length_with_null - 1| characters, and returns a
// pointer to the underlying contiguous array of characters.  This is typically
// used when calling a function that writes results into a character array, but
// the caller wants the data to be managed by a string-like object.  It is
// convenient in that is can be used inline in the call, and fast in that it
// avoids copying the results of the call from a char* into a string.
//
// Internally, this takes linear time because the resize() call 0-fills the
// underlying array for potentially all
// (|length_with_null - 1| * sizeof(string_type::value_type)) bytes.  Ideally we
// could avoid this aspect of the resize() call, as we expect the caller to
// immediately write over this memory, but there is no other way to set the size
// of the string, and not doing that will mean people who access |str| rather
// than str.c_str() will get back a string of whatever size |str| had on entry
// to this function (probably 0).
CRBASE_EXPORT char* WriteInto(std::string* str, size_t length_with_null);
CRBASE_EXPORT char16_t* WriteInto(std::u16string* str, size_t length_with_null);
CRBASE_EXPORT char32_t* WriteInto(std::u32string* str, size_t length_with_null);
CRBASE_EXPORT wchar_t* WriteInto(std::wstring* str, size_t length_with_null);

// -- Copies -------------------------------------------------------------------

// BSD-style safe and consistent string copy functions.
// Copies |src| to |dst|, where |dst_size| is the total allocated size of |dst|.
// Copies at most |dst_size|-1 characters, and always NULL terminates |dst|, as
// long as |dst_size| is not 0.  Returns the length of |src| in characters.
// If the return value is >= dst_size, then the output was truncated.
// NOTE: All sizes are in number of characters, NOT in bytes.
CRBASE_EXPORT size_t CopyTo(char* dst, 
                            const char* src, size_t dst_size);
CRBASE_EXPORT size_t CopyTo(char16_t* dst, 
                            const char16_t* src, size_t dst_size);
CRBASE_EXPORT size_t CopyTo(char32_t* dst, 
                            const char32_t* src, size_t dst_size);
CRBASE_EXPORT size_t CopyTo(wchar_t* dst, 
                            const wchar_t* src, size_t dst_size);

// -- IsStringASCII ------------------------------------------------------------

// Returns true if |str| contains only valid ASCII character values.
// Note 1: IsStringASCII executes in time determined solely by the
// length of the string, not by its contents, so it is robust against
// timing attacks for all strings of equal length.
// Note 2: IsStringASCII assumes the input is likely all ASCII, and
// does not leave early if it is not the case.
CRBASE_EXPORT bool IsStringASCII(StringPiece str);
CRBASE_EXPORT bool IsStringASCII(StringPiece16 str);
CRBASE_EXPORT bool IsStringASCII(StringPiece32 str);
CRBASE_EXPORT bool IsStringASCII(WStringPiece str);

// -- FindFirstNonASCII --------------------------------------------------------

// Returns the 0-based index of the first non-ASCII character in |str|, or
// |str.length()| if |str| contains only ASCII characters.
CRBASE_EXPORT size_t FindFirstNonASCII(StringPiece str);
CRBASE_EXPORT size_t FindFirstNonASCII(StringPiece16 str);
CRBASE_EXPORT size_t FindFirstNonASCII(StringPiece32 str);
CRBASE_EXPORT size_t FindFirstNonASCII(WStringPiece str);

// -- ToLowerASCII / ToUpperASCII ----------------------------------------------

// ASCII-specific tolower.  The standard library's tolower is locale sensitive,
// so we don't want to use it here.
template <typename CharT, 
          typename = std::enable_if_t<std::is_integral<CharT>::value>>
constexpr CharT ToLowerASCII(CharT c) {
  return (c >= 'A' && c <= 'Z') ? (c + ('a' - 'A')) : c;
}

// ASCII-specific toupper.  The standard library's toupper is locale sensitive,
// so we don't want to use it here.
template <typename CharT, 
          typename = std::enable_if_t<std::is_integral<CharT>::value>>
CharT ToUpperASCII(CharT c) {
  return (c >= 'a' && c <= 'z') ? static_cast<CharT>(c + 'A' - 'a') : c;
}

// Converts the given string to it's ASCII-lowercase equivalent.
CRBASE_EXPORT std::string ToLowerASCII(StringPiece str);
CRBASE_EXPORT std::u16string ToLowerASCII(StringPiece16 str);
CRBASE_EXPORT std::u32string ToLowerASCII(StringPiece32 str);
CRBASE_EXPORT std::wstring ToLowerASCII(WStringPiece str);

// Converts the given string to it's ASCII-uppercase equivalent.
CRBASE_EXPORT std::string ToUpperASCII(StringPiece str);
CRBASE_EXPORT std::u16string ToUpperASCII(StringPiece16 str);
CRBASE_EXPORT std::u32string ToUpperASCII(StringPiece32 str);
CRBASE_EXPORT std::wstring ToUpperASCII(WStringPiece str);

// -- CompareCaseInsensitiveASCII ----------------------------------------------

// Functor for ASCII case-insensitive comparisons for STL algorithms like
// std::search. Non-ASCII bytes (or UTF-16 code units in `cr::StringPiece16`)
// are permitted but will be compared as-is.
//
// Note that a full Unicode version of this functor is not possible to write
// because case mappings might change the number of characters, depend on
// context (combining accents), and require handling UTF-16. If you need
// proper Unicode support, use cr::i18n::ToLower/FoldCase and then just
// use a normal operator== on the result.
template <typename Char, 
          typename = std::enable_if_t<std::is_integral<Char>::value>>
struct CaseInsensitiveCompareASCII {
 public:
  bool operator()(Char x, Char y) const {
    // This is efficient because the per-character ToLowerASCII() does not
    // need to allocate.
    return ToLowerASCII(x) == ToLowerASCII(y);
  }
};

// Like strcasecmp for ASCII case-insensitive comparisons only. Returns:
//   -1  (a < b)
//    0  (a == b)
//    1  (a > b)
// (unlike strcasecmp which can return values greater or less than 1/-1). To
// compare all Unicode code points case-insensitively, use cr::i18n::ToLower
// or cr::i18n::FoldCase and then just call the normal string operators on the
// result.
//
// Non-ASCII bytes (or UTF-16 code units in `cr::StringPiece16`) are permitted
// but will be compared unmodified.
CRBASE_EXPORT int CompareCaseInsensitiveASCII(StringPiece a, StringPiece b);
CRBASE_EXPORT int CompareCaseInsensitiveASCII(StringPiece16 a, StringPiece16 b);
CRBASE_EXPORT int CompareCaseInsensitiveASCII(StringPiece32 a, StringPiece32 b);
CRBASE_EXPORT int CompareCaseInsensitiveASCII(WStringPiece a, WStringPiece b);

// -- EqualsCaseInsensitiveASCII -----------------------------------------------

// Equality for ASCII case-insensitive comparisons. For full Unicode support,
// use cr::i18n::ToLower or cr::i18h::FoldCase and then compare with either
// == or !=.
CRBASE_EXPORT bool EqualsCaseInsensitiveASCII(StringPiece a, StringPiece b);
CRBASE_EXPORT bool EqualsCaseInsensitiveASCII(StringPiece16 a, StringPiece16 b);
CRBASE_EXPORT bool EqualsCaseInsensitiveASCII(StringPiece32 a, StringPiece32 b);
CRBASE_EXPORT bool EqualsCaseInsensitiveASCII(WStringPiece a, WStringPiece b);


// -- LowerCaseEqualsASCII -----------------------------------------------------

// Compare the lower-case form of the given string against the given
// previously-lower-cased ASCII string (typically a constant).
CRBASE_EXPORT bool LowerCaseEqualsASCII(StringPiece str,
                                        StringPiece lowercase_ascii);
CRBASE_EXPORT bool LowerCaseEqualsASCII(StringPiece16 str,
                                        StringPiece lowercase_ascii);
CRBASE_EXPORT bool LowerCaseEqualsASCII(StringPiece32 str,
                                        StringPiece lowercase_ascii);
CRBASE_EXPORT bool LowerCaseEqualsASCII(WStringPiece str,
                                        StringPiece lowercase_ascii);

// -- EqualsASCII --------------------------------------------------------------

// Performs a case-sensitive string compare of the given 16-bit string against
// the given 8-bit ASCII string (typically a constant). The behavior is
// undefined if the |ascii| string is not ASCII.
CRBASE_EXPORT bool EqualsASCII(StringPiece16 str, StringPiece ascii);
CRBASE_EXPORT bool EqualsASCII(StringPiece32 str, StringPiece ascii);
CRBASE_EXPORT bool EqualsASCII(WStringPiece str, StringPiece ascii);

// -- StartsWith / EndsWith ----------------------------------------------------

// Indicates case sensitivity of comparisons. Only ASCII case insensitivity
// is supported. Full Unicode case-insensitive conversions would need to go in
// base/i18n so it can use ICU.
//
// If you need to do Unicode-aware case-insensitive StartsWith/EndsWith, it's
// best to call cr::i18n::ToLower() or cr::i18n::FoldCase() (see
// base/i18n/case_conversion.h for usage advice) on the arguments, and then use
// the results to a case-sensitive comparison.
enum class CompareCase {
  SENSITIVE,
  INSENSITIVE_ASCII,
};

CRBASE_EXPORT bool StartsWith(
    StringPiece str,
    StringPiece search_for,
    CompareCase case_sensitivity = CompareCase::SENSITIVE);
CRBASE_EXPORT bool StartsWith(
    StringPiece16 str,
    StringPiece16 search_for,
    CompareCase case_sensitivity = CompareCase::SENSITIVE);
CRBASE_EXPORT bool StartsWith(
    StringPiece32 str,
    StringPiece32 search_for,
    CompareCase case_sensitivity = CompareCase::SENSITIVE);
  CRBASE_EXPORT bool StartsWith(
    WStringPiece str,
    WStringPiece search_for,
    CompareCase case_sensitivity = CompareCase::SENSITIVE);

CRBASE_EXPORT bool EndsWith(
    StringPiece str,
    StringPiece search_for,
    CompareCase case_sensitivity = CompareCase::SENSITIVE);
CRBASE_EXPORT bool EndsWith(
    StringPiece16 str,
    StringPiece16 search_for,
    CompareCase case_sensitivity = CompareCase::SENSITIVE);
CRBASE_EXPORT bool EndsWith(
    StringPiece32 str,
    StringPiece32 search_for,
    CompareCase case_sensitivity = CompareCase::SENSITIVE);
CRBASE_EXPORT bool EndsWith(
    WStringPiece str,
    WStringPiece search_for,
    CompareCase case_sensitivity = CompareCase::SENSITIVE);

// -- EmptyString --------------------------------------------------------------

// These threadsafe functions return references to globally unique empty
// strings.
//
// It is likely faster to construct a new empty string object (just a few
// instructions to set the length to 0) than to get the empty string instance
// returned by these functions (which requires threadsafe static access).
//
// Therefore, DO NOT USE THESE AS A GENERAL-PURPOSE SUBSTITUTE FOR DEFAULT
// CONSTRUCTORS. There is only one case where you should use these: functions
// which need to return a string by reference (e.g. as a class member
// accessor), and don't have an empty string to use (e.g. in an error case).
// These should not be used as initializers, function arguments, or return
// values for functions which return by value or outparam.
CRBASE_EXPORT const std::string& EmptyString();
CRBASE_EXPORT const std::u16string& EmptyString16();
CRBASE_EXPORT const std::u32string& EmptyString32();
CRBASE_EXPORT const std::wstring& EmptyWString();

// -- ContainsOnlyChars --------------------------------------------------------

// Returns true if |input| is empty or contains only characters found in
// |characters|.
CRBASE_EXPORT bool ContainsOnlyChars(StringPiece input, 
                                     StringPiece characters);
CRBASE_EXPORT bool ContainsOnlyChars(StringPiece16 input,
                                     StringPiece16 characters);
CRBASE_EXPORT bool ContainsOnlyChars(StringPiece32 input,
                                     StringPiece32 characters);
CRBASE_EXPORT bool ContainsOnlyChars(WStringPiece input,
                                     WStringPiece characters);

// -- ReplaceChars -------------------------------------------------------------

// Replaces characters in |replace_chars| from anywhere in |input| with
// |replace_with|.  Each character in |replace_chars| will be replaced with
// the |replace_with| string.  Returns true if any characters were replaced.
// |replace_chars| must be null-terminated.
// NOTE: Safe to use the same variable for both |input| and |output|.
CRBASE_EXPORT bool ReplaceChars(StringPiece input,
                                StringPiece replace_chars,
                                StringPiece replace_with,
                                std::string* output);
CRBASE_EXPORT bool ReplaceChars(StringPiece16 input,
                                StringPiece16 replace_chars,
                                StringPiece16 replace_with,
                                std::u16string* output);
CRBASE_EXPORT bool ReplaceChars(StringPiece32 input,
                                StringPiece32 replace_chars,
                                StringPiece32 replace_with,
                                std::u32string* output);
CRBASE_EXPORT bool ReplaceChars(WStringPiece input,
                                WStringPiece replace_chars,
                                WStringPiece replace_with,
                                std::wstring* output);
                                
// -- RemoveChars --------------------------------------------------------------

// Removes characters in |remove_chars| from anywhere in |input|.  Returns true
// if any characters were removed.  |remove_chars| must be null-terminated.
// NOTE: Safe to use the same variable for both |input| and |output|.
CRBASE_EXPORT bool RemoveChars(StringPiece input,
                               StringPiece remove_chars,
                               std::string* output);
CRBASE_EXPORT bool RemoveChars(StringPiece16 input,
                               StringPiece16 remove_chars,
                               std::u16string* output);
CRBASE_EXPORT bool RemoveChars(StringPiece32 input,
                               StringPiece32 remove_chars,
                               std::u32string* output);
CRBASE_EXPORT bool RemoveChars(WStringPiece input,
                               WStringPiece remove_chars,
                               std::wstring* output);

// -- TrimString ---------------------------------------------------------------

enum TrimPositions {
  TRIM_NONE = 0,
  TRIM_LEADING = 1 << 0,
  TRIM_TRAILING = 1 << 1,
  TRIM_ALL = TRIM_LEADING | TRIM_TRAILING,
};

// Removes characters in |trim_chars| from the beginning and end of |input|.
// The 8-bit version only works on 8-bit characters, not UTF-8. Returns true if
// any characters were removed.
//
// It is safe to use the same variable for both |input| and |output| (this is
// the normal usage to trim in-place).
CRBASE_EXPORT bool TrimString(StringPiece input,
                              StringPiece trim_chars,
                              std::string* output);
CRBASE_EXPORT bool TrimString(StringPiece16 input,
                              StringPiece16 trim_chars,
                              std::u16string* output);
CRBASE_EXPORT bool TrimString(StringPiece32 input,
                              StringPiece32 trim_chars,
                              std::u32string* output);
CRBASE_EXPORT bool TrimString(WStringPiece input,
                              WStringPiece trim_chars,
                              std::wstring* output);

// StringPiece versions of the above. The returned pieces refer to the original 
// buffer.
CRBASE_EXPORT StringPiece TrimString(StringPiece input,
                                     StringPiece trim_chars,
                                     TrimPositions positions);
CRBASE_EXPORT StringPiece16 TrimString(StringPiece16 input,
                                       StringPiece16 trim_chars,
                                       TrimPositions positions);
CRBASE_EXPORT StringPiece32 TrimString(StringPiece32 input,
                                       StringPiece32 trim_chars,
                                       TrimPositions positions);
CRBASE_EXPORT WStringPiece TrimString(WStringPiece input,
                                      WStringPiece trim_chars,
                                      TrimPositions positions);

// -- WideSpaces constants -----------------------------------------------------

// Contains the set of characters representing whitespace in the corresponding
// encoding. Null-terminated. The ASCII versions are the whitespaces as defined
// by HTML5, and don't include control characters.
CRBASE_EXPORT extern const char     kWhitespaceASCII[];
CRBASE_EXPORT extern const char16_t kWhitespaceASCIIAsUTF16[];  // No unicode.
CRBASE_EXPORT extern const char32_t kWhitespaceASCIIAsUTF32[];  // No unicode.

CRBASE_EXPORT extern const char16_t kWhitespaceUTF16[];  // Includes Unicode.
CRBASE_EXPORT extern const char32_t kWhitespaceUTF32[];  // Includes Unicode.
CRBASE_EXPORT extern const wchar_t* kWhitespaceWide;     // Includes Unicode.

template <typename Char>
constexpr inline bool IsAsciiWhitespace(Char c) {
  return c == ' ' || c == '\r' || c == '\n' || c == '\t' || c == '\f';
}

// Returns true if it's a Unicode whitespace character.
CRBASE_EXPORT bool IsUnicodeWhitespace(uint32_t c);

// -- TrimWhitespaceASCII ------------------------------------------------------

// Trims any whitespace from either end of the input string.
//
// The StringPiece versions return a substring referencing the input buffer.
// The ASCII versions look only for ASCII whitespace.
//
// The std::string versions return where whitespace was found.
// NOTE: Safe to use the same variable for both input and output.
CRBASE_EXPORT TrimPositions TrimWhitespaceASCII(StringPiece input,
                                                TrimPositions positions,
                                                std::string* output);
CRBASE_EXPORT StringPiece TrimWhitespaceASCII(StringPiece input,
                                              TrimPositions positions);

CRBASE_EXPORT TrimPositions TrimWhitespace(StringPiece16 input,
                                           TrimPositions positions,
                                           std::u16string* output);
CRBASE_EXPORT StringPiece16 TrimWhitespace(StringPiece16 input,
                                           TrimPositions positions);

CRBASE_EXPORT TrimPositions TrimWhitespace(StringPiece32 input,
                                           TrimPositions positions,
                                           std::u32string* output);
CRBASE_EXPORT StringPiece32 TrimWhitespace(StringPiece32 input,
                                           TrimPositions positions);

CRBASE_EXPORT TrimPositions TrimWhitespace(WStringPiece input,
                                           TrimPositions positions,
                                           std::wstring* output);
CRBASE_EXPORT WStringPiece TrimWhitespace(WStringPiece input,
                                          TrimPositions positions);

// -- CollapseWhitespace -------------------------------------------------------

// Searches for CR or LF characters.  Removes all contiguous whitespace
// strings that contain them.  This is useful when trying to deal with text
// copied from terminals.
// Returns |text|, with the following three transformations:
// (1) Leading and trailing whitespace is trimmed.
// (2) If |trim_sequences_with_line_breaks| is true, any other whitespace
//     sequences containing a CR or LF are trimmed.
// (3) All other whitespace sequences are converted to single spaces.
CRBASE_EXPORT std::string CollapseWhitespaceASCII(
    StringPiece text,
    bool trim_sequences_with_line_breaks);
CRBASE_EXPORT std::u16string CollapseWhitespace(
    StringPiece16 text,
    bool trim_sequences_with_line_breaks);
CRBASE_EXPORT std::u32string CollapseWhitespace(
    StringPiece32 text,
    bool trim_sequences_with_line_breaks);
CRBASE_EXPORT std::wstring CollapseWhitespaceASCII(
    WStringPiece text,
    bool trim_sequences_with_line_breaks);
    
////////////////////////////////////////////////////////////////////////////////
// UTF-8

// Returns true if |str| is structurally valid UTF-8 and also doesn't
// contain any non-character code point (e.g. U+10FFFE). Prohibiting
// non-characters increases the likelihood of detecting non-UTF-8 in
// real-world text, for callers which do not need to accept
// non-characters in strings.
CRBASE_EXPORT bool IsStringUTF8(StringPiece str);

// Returns true if |str| contains valid UTF-8, allowing non-character
// code points.
CRBASE_EXPORT bool IsStringUTF8AllowingNoncharacters(StringPiece str);

// -- ASCII Units --------------------------------------------------------------

// Determines the type of ASCII character, independent of locale (the C
// library versions will change based on locale).

template <typename Char>
constexpr inline bool IsAsciiAlpha(Char c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

template <typename Char>
constexpr inline bool IsAsciiUpper(Char c) {
  return c >= 'A' && c <= 'Z';
}

template <typename Char>
constexpr inline bool IsAsciiLower(Char c) {
  return c >= 'a' && c <= 'z';
}

template <typename Char>
constexpr inline bool IsAsciiDigit(Char c) {
  return c >= '0' && c <= '9';
}

template <typename Char>
constexpr inline bool IsAsciiHexDigit(Char c) {
  return (c >= '0' && c <= '9') || 
         (c >= 'a' && c <= 'f') || 
         (c >= 'A' && c <= 'F');
}

template <typename Char>
constexpr inline bool IsAsciiPrintable(Char c) {
  return c >= ' ' && c <= '~';
}


// Returns the integer corresponding to the given hex character. For example:
//    '4' -> 4
//    'a' -> 10
//    'B' -> 11
// Assumes the input is a valid hex character.
CRBASE_EXPORT char HexDigitToInt(char c);
inline char HexDigitToInt(char16_t c) {
  CR_DCHECK(IsAsciiHexDigit(c));
  return HexDigitToInt(static_cast<char>(c));
}

// -- Converter ----------------------------------------------------------------

// Utility functions to access the underlying string buffer as a wide char
// pointer.
//
// Note: These functions violate strict aliasing when char16_t and wchar_t are
// unrelated types. We thus pass -fno-strict-aliasing to the compiler on
// non-Windows platforms [1], and rely on it being off in Clang's CL mode [2].
//
// [1] https://crrev.com/b9a0976622/build/config/compiler/BUILD.gn#244
// [2]
// https://github.com/llvm/llvm-project/blob/1e28a66/clang/lib/Driver/ToolChains/Clang.cpp#L3949
#if defined(MINI_CHROMIUM_WCHAR_T_IS_UTF16)

inline wchar_t* AsWide(char16_t* str) {
  return reinterpret_cast<wchar_t*>(str);
}

inline wchar_t* AsWide(std::u16string& str) {
  return reinterpret_cast<wchar_t*>(data(str));
}

inline const wchar_t* AsConstWide(const char16_t* str) {
  return reinterpret_cast<const wchar_t*>(str);
}

inline const wchar_t* AsConstWide(StringPiece16 str) {
  return reinterpret_cast<const wchar_t*>(str.data());
}

inline WStringPiece AsWStringPiece(StringPiece16 str) {
  return WStringPiece(AsConstWide(str.data()), str.length());
}

inline std::wstring AsWString(StringPiece16 str) {
  if (str.empty())
    return std::wstring();
  return std::wstring(AsConstWide(str.data()), str.length());
}

// Utility functions to access the underlying string buffer as a char16_t
// pointer.
inline char16_t* AsUnicode16(wchar_t* str) {
  return reinterpret_cast<char16_t*>(str);
}

inline char16_t* AsUnicode16(std::wstring& str) {
  return reinterpret_cast<char16_t*>(data(str));
}

inline const char16_t* AsConstUnicode16(const wchar_t* str) {
  return reinterpret_cast<const char16_t*>(str);
}

inline const char16_t* AsConstUnicode16(WStringPiece str) {
  return reinterpret_cast<const char16_t*>(str.data());
}

inline StringPiece16 AsStringPiece16(WStringPiece str) {
  return StringPiece16(AsConstUnicode16(str.data()), str.length());
}

inline std::u16string AsString16(WStringPiece str) {
  if (str.empty())
    return std::u16string();
  return std::u16string(AsConstUnicode16(str.data()), str.length());
}

#elif defined(MINI_CHROMIUM_WCHAR_T_IS_UTF32)

inline wchar_t* AsWide(char32_t* str) {
  return reinterpret_cast<wchar_t*>(str);
}

inline wchar_t* AsWide(std::u32string& str) {
  return reinterpret_cast<wchar_t*>(data(str));
}

inline const wchar_t* AsConstWide(const char32_t* str) {
  return reinterpret_cast<const wchar_t*>(str);
}

inline const wchar_t* AsConstWide(StringPiece32 str) {
  return reinterpret_cast<const wchar_t*>(str.data());
}

inline WStringPiece AsWStringPiece(StringPiece32 str) {
  return WStringPiece(AsConstWide(str.data()), str.length());
}

inline std::wstring AsWString(StringPiece32 str) {
  if (str.empty())
    return std::wstring();
  return std::wstring(AsConstWide(str.data()), str.length());
}

// Utility functions to access the underlying string buffer as a char32_t
// pointer.
inline char32_t* AsUnicode32(wchar_t* str) {
  return reinterpret_cast<char32_t*>(str);
}

inline char32_t* AsUnicode32(std::wstring& str) {
  return reinterpret_cast<char32_t*>(data(str));
}

inline const char32_t* AsConstUnicode32(const wchar_t* str) {
  return reinterpret_cast<const char32_t*>(str);
}

inline const char32_t* AsConstUnicode32(WStringPiece str) {
  return reinterpret_cast<const char32_t*>(str.data());
}

inline StringPiece32 AsStringPiece32(WStringPiece str) {
  return StringPiece32(AsConstUnicode32(str.data()), str.length());
}

inline std::u32string AsString32(WStringPiece str) {
  if (str.empty())
    return std::u32string();
  return std::u32string(AsConstUnicode32(str.data()), str.length());
}

#endif // defined(MINI_CHROMIUM_WCHAR_T_IS_UTF16)

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_STRINGS_STRING_ASCII_STRING_UTIL_H_
