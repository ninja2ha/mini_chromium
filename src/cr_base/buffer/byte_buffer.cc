//
// Copyright 2004 The WebRTC Project Authors. All rights reserved.
//
// Use of this source code is governed by a BSD-style license
// that can be found in the LICENSE file in the root of the source
// tree. An additional intellectual property rights grant can be found
// in the file PATENTS.  All contributing project authors may
// be found in the AUTHORS file in the root of the source tree.
//

#include "cr_base/buffer/byte_buffer.h"

#include <string.h>

#include "cr_base/numerics/safe_conversions.h"
#include "cr_base/compiler_platform.h"

namespace cr {

// --- ByteBufferWriter --------------------------------------------------------
ByteBufferWriter::ByteBufferWriter(ByteOrder byte_order) 
    : ByteBuffer(byte_order) {
  Construct(nullptr, kDefaultCapacity);
}

ByteBufferWriter::ByteBufferWriter(const void* data, size_t data_len, 
                                   ByteOrder byte_order) 
    : ByteBuffer(byte_order) {
  Construct(data, data_len);
}

void ByteBufferWriter::WriteBool(bool val) {
  WriteUInt8(static_cast<uint8_t>(val));
}

void ByteBufferWriter::WriteUInt8(uint8_t val) {
  WriteBytes(&val, sizeof(val));
}

void ByteBufferWriter::WriteUInt16(uint16_t val) {
  if (order() == ORDER_NETWORK) {
    val = cr::HostToNet16(val);
  }
  WriteBytes(&val, sizeof(val));
}

void ByteBufferWriter::WriteUInt24(uint32_t val) {
  if (order() == ORDER_NETWORK) {
    val = cr::HostToNet32(val);
  }

#if defined(MINI_CHROMIUM_ARCH_CPU_LITTLE_ENDIAN)
  constexpr bool host_is_bigendian = false;
#else
  constexpr bool host_is_bigendian = true;
#endif
  char* start = reinterpret_cast<char*>(&val);
  if (order() == ORDER_NETWORK || host_is_bigendian) {
    ++start;
  }
  WriteBytes(start, 3);
}

void ByteBufferWriter::WriteUInt32(uint32_t val) {
  if (order() == ORDER_NETWORK) {
    val = cr::HostToNet32(val);
  }
  WriteBytes(&val, sizeof(val));
}

void ByteBufferWriter::WriteUInt64(uint64_t val) {
  if (order() == ORDER_NETWORK) {
    val = cr::HostToNet64(val);
  }
  WriteBytes(&val, sizeof(val));
}

void ByteBufferWriter::WriteUVarint(uint64_t val) {
  while (val >= 0x80) {
    // Write 7 bits at a time, then set the msb to a continuation byte
    // (msb=1).
    char byte = static_cast<char>(val) | 0x80;
    WriteBytes(&byte, 1);
    val >>= 7;
  }
  char last_byte = static_cast<char>(val);
  WriteBytes(&last_byte, 1);
}

void ByteBufferWriter::WriteString(const StringPiece& val) {
  WriteBytes(val.data(), val.length());
}

void ByteBufferWriter::WriteBytes(const void* data, size_t data_len) {
  if (data)
    buffer_.AppendData(static_cast<const uint8_t*>(data), data_len);
  else
    buffer_.Append(data_len);
}

void ByteBufferWriter::WriteU8LengthPrefixed(const cr::StringPiece& piece) {
  size_t len = piece.length();
  if (cr::IsValueInRangeForNumericType<uint8_t>(len)) {
    WriteUInt8(static_cast<uint8_t>(len));
    WriteString(piece);
  } else {
    WriteUInt8(0);
  }
}

void ByteBufferWriter::WriteU16LengthPrefixed(const cr::StringPiece& piece) {
  size_t len = piece.length();
  if (cr::IsValueInRangeForNumericType<uint16_t>(len)) {
    WriteUInt16(static_cast<uint16_t>(len));
    WriteString(piece);
  } else {
    WriteUInt16(0);
  }
}

void ByteBufferWriter::WriteU32LengthPrefixed(const cr::StringPiece& piece) {
  size_t len = piece.length();
  if (cr::IsValueInRangeForNumericType<uint32_t>(len)) {
    WriteUInt32(static_cast<uint32_t>(len));
    WriteString(piece);
  } else {
    WriteUInt32(0);
  }
}


// --- ByteBufferPieceWriter ---------------------------------------------------

BytePieceWriter::BytePieceWriter(ByteOrder order)
    : ByteBuffer(order) {
  Construct(nullptr, 0);
}

BytePieceWriter::BytePieceWriter(void* bytes, size_t bytes_size,
                                 ByteOrder order) 
    : ByteBuffer(order) {
  Construct(bytes, bytes_size);
}

///BytePieceWriter::BytePieceWriter(ByteBufferWriter& data)
///    : ByteBuffer(data.order()) {
///  Construct(data.data(), data.length());
///}

void BytePieceWriter::Construct(void* bytes, size_t bytes_size) {
  bytes_ =  static_cast<uint8_t*>(bytes);
  size_ = bytes_size;
  size_wrote_ = 0;
}

bool BytePieceWriter::WriteBool(bool val) {
  return WriteUInt8(static_cast<uint8_t>(val));
}

bool BytePieceWriter::WriteUInt8(uint8_t val) {
  if (remainings() < sizeof(val))
    return false;
  
  *next_to_write() = val;
  size_wrote_ += sizeof(val);
  return true;
}

bool BytePieceWriter::WriteUInt16(uint16_t val) {
  if (remainings() < sizeof(val))
    return false;

  if (order() == ORDER_NETWORK)
    val = cr::HostToNet16(val);

  *reinterpret_cast<uint16_t*>(next_to_write()) = val;
  size_wrote_ += sizeof(val);
  return true;
}

bool BytePieceWriter::WriteUInt24(uint32_t val) {
  if (order() == ORDER_NETWORK)
    val = cr::NetToHost32(val);

#if defined(MINI_CHROMIUM_ARCH_CPU_LITTLE_ENDIAN)
  constexpr bool host_is_bigendian = false;
#else
  constexpr bool host_is_bigendian = true;
#endif

  char* ptr = reinterpret_cast<char*>(&val);
  if (order() == ORDER_NETWORK || host_is_bigendian)
    ptr++;
  return WriteBytes(ptr, 3);
}

bool BytePieceWriter::WriteUInt32(uint32_t val) {
  if (remainings() < sizeof(val))
    return false;

  if (order() == ORDER_NETWORK)
    val = cr::HostToNet32(val);

  *reinterpret_cast<uint32_t*>(next_to_write()) = val;
  size_wrote_ += sizeof(val);
  return true;
}

bool BytePieceWriter::WriteUInt64(uint64_t val) {
  if (remainings() < sizeof(val))
    return false;

  if (order() == ORDER_NETWORK)
    val = cr::HostToNet64(val);

  *reinterpret_cast<uint64_t*>(next_to_write()) = val;
  size_wrote_ += sizeof(val);
  return true;
}

bool BytePieceWriter::WriteUVarint(uint64_t val) {
  char bytes[10];
  int bytes_to_write = 0;

  while (val >= 0x80) {
    // Write 7 bits at a time, then set the msb to a continuation byte
    // (msb=1).
    char byte = static_cast<char>(val) | 0x80;
    bytes[bytes_to_write++] = byte;
    val >>= 7;
  }
  bytes[bytes_to_write++] = static_cast<char>(val); // last_byte

  CR_DCHECK(bytes_to_write <= 10);
  return WriteBytes(bytes, bytes_to_write);
}

bool BytePieceWriter::WriteString(cr::StringPiece val) {
  return WriteBytes(val.data(), val.length());
}

bool BytePieceWriter::WriteBytes(const void* bytes, size_t len) {
  if (remainings() < len)
    return false;

  if (bytes)
    memcpy(next_to_write(), bytes, len);

  size_wrote_ += len;
  return true;
}

bool BytePieceWriter::Consume(size_t size) {
  if (remainings() < size)
    return false;

  size_wrote_ += size;
  return true;
}

// --- BytePieceReader ---------------------------------------------------

BytePieceReader::BytePieceReader(ByteOrder byte_order)
    : ByteBuffer(byte_order) {
  Construct(nullptr, 0);
}

BytePieceReader::BytePieceReader(const void* bytes,
                                 size_t len,
                                 ByteOrder byte_order)
    : ByteBuffer(byte_order) {
  Construct(static_cast<const uint8_t*>(bytes), len);
}

BytePieceReader::BytePieceReader(const ByteBufferWriter& data)
    : ByteBuffer(data.order()) {
  Construct(data.data(), data.length());
}

void BytePieceReader::Construct(const void* bytes, size_t len) {
  bytes_ = static_cast<const uint8_t*>(bytes);
  size_ = len;
  size_readed_ = 0;
}

bool BytePieceReader::ReadBool(bool* val) {
  if (!val)
    return false;

  return ReadBytes(val, sizeof(*val));
}

bool BytePieceReader::ReadUInt8(uint8_t* val) {
  if (remainings() < sizeof(*val))
    return false; // overflow...

  if (val)
    *val = *next_to_read();

  size_readed_ += sizeof(*val);
  return true;
}

bool BytePieceReader::ReadUInt16(uint16_t* val) {
  if (remainings() < sizeof(*val))
    return false; // overflow...

  if (val) {
    *val = *reinterpret_cast<const uint16_t*>(next_to_read());

    if (order() == ORDER_NETWORK)
      *val = NetToHost16(*val);
  }

  size_readed_ += sizeof(*val);
  return true;
}

bool BytePieceReader::ReadUInt24(uint32_t* val) {
#if defined(MINI_CHROMIUM_ARCH_CPU_LITTLE_ENDIAN)
  constexpr bool host_is_bigendian = false;
#else
  constexpr bool host_is_bigendian = true;
#endif
  uint32_t v = 0;
  char* read_into = reinterpret_cast<char*>(&v);
  if (order() == ORDER_NETWORK || host_is_bigendian) {
    ++read_into;
  }

  if (!ReadBytes(&read_into, 3))
    return false;
  
  if (val && order() == ORDER_NETWORK)
    *val = cr::NetToHost32(v);
  return true;
}

bool BytePieceReader::ReadUInt32(uint32_t* val) {
  if (remainings() < sizeof(*val))
    return false; // overflow...

  if (val) {
    *val = *reinterpret_cast<const uint32_t*>(next_to_read());

    if (order() == ORDER_NETWORK)
      *val = NetToHost32(*val);
  }

  size_readed_ += sizeof(*val);
  return true;
}

bool BytePieceReader::ReadUInt64(uint64_t* val) {
  if (remainings() < sizeof(*val))
    return false; // overflow...

  if (val) {
    *val = *reinterpret_cast<const uint64_t*>(next_to_read());

    if (order() == ORDER_NETWORK)
      *val = NetToHost64(*val);
  }

  size_readed_ += sizeof(*val);
  return true;
}

bool BytePieceReader::ReadUVarint(Optional<uint64_t>* val) {
  const char* start = reinterpret_cast<const char*>(next_to_read());
  size_t readed = 0;

  // Integers are deserialized 7 bits at a time, with each byte having a
  // continuation byte (msb=1) if there are more bytes to be read.
  uint64_t v = 0;
  for (int i = 0; i < 64; i += 7) {
    if (readed > remainings())
      break; // overflowed...

    char byte = *(start + readed);
    readed++;

    // Read the first 7 bits of the byte, then offset by bits read so far.
    v |= (static_cast<uint64_t>(byte) & 0x7F) << i;
    // True if the msb is not a continuation byte.
    if (static_cast<uint64_t>(byte) < 0x80) {
      if (val) {
        *val = v;
        size_readed_ += readed;
      }
      return true;
    }
  }

  if (val)
    *val = cr::nullopt;
  return false;
}

bool BytePieceReader::ReadString(std::string* val, size_t len) {
  if (remainings() < len)
    return false;  // overflow...

  if (val)
    val->append(reinterpret_cast<const char*>(next_to_read()), len);

  size_readed_ += len;
  return true;
}

bool BytePieceReader::ReadBytes(void* data, size_t data_len) {
  if (remainings() < data_len)
    return false;

  if (data)
    memcpy(data, next_to_read(), data_len);

  size_readed_ += data_len;
  return true;
}

bool BytePieceReader::ReadU8LengthPrefixed(cr::StringPiece* piece) {
  uint8_t len;
  if (!ReadUInt8(&len))
    return false; // overflow..
  
  const char* original_ptr = reinterpret_cast<const char*>(
      next_to_read());

  if (!Consume(len))
    return false; // overflow..

  *piece = cr::StringPiece(original_ptr, len);
  return true;
}

bool BytePieceReader::ReadU16LengthPrefixed(cr::StringPiece* piece) {
  uint16_t len;
  if (!ReadUInt16(&len))
    return false; // overflow..

  const char* original_ptr = reinterpret_cast<const char*>(
      next_to_read());

  if (!Consume(len))
    return false; // overflow..

  *piece = cr::StringPiece(original_ptr, len);
  return true;
}

bool BytePieceReader::ReadU32LengthPrefixed(cr::StringPiece* piece) {
  uint32_t len;
  if (!ReadUInt32(&len))
    return false; // overflow..
  
  const char* original_ptr = reinterpret_cast<const char*>(
      next_to_read());

  if (!Consume(len))
    return false; // overflow..

  *piece = cr::StringPiece(original_ptr, len);
  return true;
}

bool BytePieceReader::Consume(size_t size) {
  if (remainings() < size)
    return false;

  size_readed_ += size;
  return true;
}

bool BytePieceReader::Seek(size_t pos) {
  if (pos > size_)
    return false;

  size_readed_ = pos;
  return true;
}

}  // namespace cr