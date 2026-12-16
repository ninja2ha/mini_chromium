// Copyright 2018 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_base/random/token.h"

#include <inttypes.h>

#include "cr_base/logging/logging.h"
#include "cr_base/hash/hash.h"
#include "cr_base/strings/string_piece.h"
#include "cr_base/strings/stringprintf.h"
#include "cr_base/random/rand_util.h"

namespace cr {

// static
Token Token::CreateRandom() {
  Token token;

  // Use base::RandBytes instead of crypto::RandBytes, because crypto calls the
  // base version directly, and to prevent the dependency from base/ to crypto/.
  cr::RandBytes(&token, sizeof(token));

  CR_CHECK(!token.is_zero());

  return token;
}

std::string Token::ToString() const {
  return cr::StringPrintf("%016" PRIX64 "%016" PRIX64, words_[0], words_[1]);
}

// static
cr::Optional<Token> Token::FromString(StringPiece string_representation) {
  if (string_representation.size() != 32) {
    return cr::nullopt;
  }
  uint64_t words[2];
  for (size_t i = 0; i < 2; i++) {
    uint64_t word = 0;
    // This j loop is similar to HexStringToUInt64 but we are intentionally
    // strict about case, accepting 'A' but rejecting 'a'.
    for (size_t j = 0; j < 16; j++) {
      const char c = string_representation[(16 * i) + j];
      if (('0' <= c) && (c <= '9')) {
        word = (word << 4) | static_cast<uint64_t>(c - '0');
      } else if (('A' <= c) && (c <= 'F')) {
        word = (word << 4) | static_cast<uint64_t>(c - 'A' + 10);
      } else {
        return cr::nullopt;
      }
    }
    words[i] = word;
  }
  return cr::Optional<Token>(cr::internal::in_place_t(), words[0], words[1]);
}

size_t TokenHash::operator()(const Token& token) const {
  return HashInts64(token.high(), token.low());
}

}  // namespace cr