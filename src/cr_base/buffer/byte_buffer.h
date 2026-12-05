//
// Copyright 2004 The WebRTC Project Authors. All rights reserved.
//
// Use of this source code is governed by a BSD-style license
// that can be found in the LICENSE file in the root of the source
// tree. An additional intellectual property rights grant can be found
// in the file PATENTS.  All contributing project authors may
// be found in the AUTHORS file in the root of the source tree.
//

#ifndef MINI_CHROMIUM_SRC_CRBASE_BUFFER_BYTE_BUFFER_H_
#define MINI_CHROMIUM_SRC_CRBASE_BUFFER_BYTE_BUFFER_H_

#include <stddef.h>
#include <stdint.h>
#include <string>

#include "cr_base/base_export.h"
#include "cr_base/byte_order.h"
#include "cr_base/containers/span.h"
#include "cr_base/containers/optional.h"
#include "cr_base/strings/string_piece.h"
#include "cr_base/buffer/internal/buffer.h"

namespace cr {

class CRBASE_EXPORT ByteBuffer {
 public:
  enum ByteOrder {
    ORDER_NETWORK = 0,  // Default, use network byte order (big endian).
    ORDER_HOST,         // Use the native order of the host.
  };
  explicit ByteBuffer(ByteOrder byte_order) : byte_order_(byte_order) {}

  ByteOrder order() const { return byte_order_; }

 private:
  ByteOrder byte_order_;
};

// --- ByteBufferWriter --------------------------------------------------------

class CRBASE_EXPORT ByteBufferWriter : public ByteBuffer {
 public:
  ByteBufferWriter(const ByteBufferWriter&) = delete;
  ByteBufferWriter& operator=(const ByteBufferWriter&) = delete;

  explicit ByteBufferWriter(ByteOrder byte_order);

  // copy data..
  ByteBufferWriter(const void* data, size_t data_len, ByteOrder byte_order);

  // Retruns the start of buffer_.
  uint8_t* data() { return buffer_.data(); }
  const uint8_t* data() const { return buffer_.data(); }

  // Returns the buffer length | size.
  size_t length() const { return buffer_.size(); }
  size_t size() const { return buffer_.size(); }
  size_t capacity() const { return buffer_.capacity(); }
  bool empty() const {return buffer_.size() == 0; }

  // Resize the buffer to the specified |size|.
  void resize(size_t size) { buffer_.SetSize(size); }

  // Clears the contents of the buffer. After this, Length() will be 0.
  void clear() { buffer_.Clear(); }

  // Write value to the buffer. Resizes the buffer when it is
  // neccessary.
  void WriteBool(bool val);
  void WriteUInt8(uint8_t val);
  void WriteUInt16(uint16_t val);
  void WriteUInt24(uint32_t val);
  void WriteUInt32(uint32_t val);
  void WriteUInt64(uint64_t val);
  // Serializes an unsigned varint in the format described by
  // https://developers.google.com/protocol-buffers/docs/encoding#varints
  // with the caveat that integers are 64-bit, not 128-bit.
  void WriteUVarint(uint64_t val);
  void WriteString(const StringPiece& val);
  void WriteBytes(const void* data, size_t data_len);

  void WriteU8LengthPrefixed(const cr::StringPiece& piece);
  void WriteU16LengthPrefixed(const cr::StringPiece& piece);
  void WriteU32LengthPrefixed(const cr::StringPiece& piece);

  // Grow up the given number of bytes and returns a char* that can be written
  // into. Useful for functions that require a char* buffer and not a
  // ByteBufferWriter.
  uint8_t* GrowUp(size_t len) {
    buffer_.SetSize(buffer_.size() + len);
    return buffer_.data();
  }

 private:
  static constexpr size_t kDefaultCapacity = 128; // 1024

  void Construct(const void* data, size_t data_size) {
    if (data) {
      buffer_.AppendData(static_cast<const uint8_t*>(data), data_size);
    } else {
      buffer_.EnsureCapacity(data_size);
    }
  }

  BufferT<uint8_t> buffer_;
};

// --- ByteBufferPieceWriter ---------------------------------------------------

class CRBASE_EXPORT BytePieceWriter : public ByteBuffer {
 public:
  BytePieceWriter(ByteOrder order);
  BytePieceWriter(void* bytes, size_t bytes_size, ByteOrder order);

  // Retruns the start of data.
  uint8_t* data() { return bytes_; }
  const uint8_t* data() const { return bytes_; }

  // Returns the buffer length | size.
  size_t length() const { return size_; }
  size_t size() const { return size_; }
  size_t capacity() const { return size_; }
  bool empty() const { return size_ == 0; }

  // Returns number of unprocessed bytes.
  size_t remainings() const {
    CR_DCHECK(size_wrote_ <= size_);
    return size_ - size_wrote_;
  }

  // Returns the data that be wrote at next.
  uint8_t* next_to_write() {
    CR_DCHECK(size_wrote_ <= size_);
    return bytes_ + size_wrote_; 
  }

  // Returns number of bytes that are wrote.
  size_t wrote() const {
    return size_wrote_;
  }

  // Resets the data and size to write..
  void Construct(void* bytes, size_t count_of_bytes);

  bool WriteBool(bool val);
  bool WriteUInt8(uint8_t val);
  bool WriteUInt16(uint16_t val);
  bool WriteUInt24(uint32_t val);
  bool WriteUInt32(uint32_t val);
  bool WriteUInt64(uint64_t val);
  bool WriteUVarint(uint64_t val);
  bool WriteString(cr::StringPiece val);
  bool WriteBytes(const void* bytes, size_t len);

  // Moves current position |size| bytes forward. Returns false if
  // there is less than |size| bytes left in the buffer. Consume doesn't
  // permanently remove data, so remembered write positions are still valid
  // after this call.
  bool Consume(size_t size);

 protected:
  ByteOrder order_;
  uint8_t* bytes_; 
  size_t size_;
  size_t size_wrote_;   // number of wrote bytes
};

// --- BytePieceReader ---------------------------------------------------

// The ByteBufferReader references the passed data, i.e. the pointer must be
// valid during the lifetime of the reader.
class CRBASE_EXPORT BytePieceReader : public ByteBuffer {
 public:
  BytePieceReader(ByteOrder byte_order);
  BytePieceReader(const void* bytes, size_t len, ByteOrder byte_order);
  BytePieceReader(const ByteBufferWriter& data);

  const uint8_t* data() const { return bytes_; }
  size_t size() const { return size_; }

  // Returns number of unprocessed bytes.
  size_t remainings() const { 
    CR_DCHECK(size_readed_ <= size_);
    return size_ - size_readed_;
  }

  // Returns the data that be readed at next.
  const uint8_t* next_to_read() {
    CR_DCHECK(size_readed_ <= size_);
    return bytes_ + size_readed_;
  }

  // Returns number of bytes that are readed.
  size_t readed() const {
    return size_readed_;
  }

  // Resets the data and size to read..
  void Construct(const void* bytes, size_t size);

  // Read a next value from the buffer. Return false if there isn't
  // enough data left for the specified type.
  bool ReadBool(bool* val);
  bool ReadUInt8(uint8_t* val);
  bool ReadUInt16(uint16_t* val);
  bool ReadUInt24(uint32_t* val);
  bool ReadUInt32(uint32_t* val);
  bool ReadUInt64(uint64_t* val);
  bool ReadUVarint(cr::Optional<uint64_t>* val);
  // Appends next |len| bytes from the buffer to |val|. Returns false
  // if there is less than |len| bytes left.
  bool ReadString(std::string* val, size_t len);
  bool ReadBytes(void* data, size_t data_len);

  bool ReadU8LengthPrefixed(cr::StringPiece* piece);
  bool ReadU16LengthPrefixed(cr::StringPiece* piece);
  bool ReadU32LengthPrefixed(cr::StringPiece* piece);

  // Moves current position |size| bytes forward. Returns false if
  // there is less than |size| bytes left in the buffer. Consume doesn't
  // permanently remove data, so remembered read positions are still valid
  // after this call.
  bool Consume(size_t size);
 
  bool Seek(size_t pos);

 protected:
  const uint8_t* bytes_;
  size_t size_;
  size_t size_readed_;
};

// --- NetByteBufferWriter -----------------------------------------------------

class CRBASE_EXPORT NetByteBufferWriter : public ByteBufferWriter {
 public:
  NetByteBufferWriter(const NetByteBufferWriter&) = delete;
  NetByteBufferWriter& operator=(const NetByteBufferWriter&) = delete;

  NetByteBufferWriter() : ByteBufferWriter(ORDER_NETWORK) {};
};

// --- NetBytePieceReader ------------------------------------------------------

class CRBASE_EXPORT NetBytePieceReader : public BytePieceReader {
public:
  NetBytePieceReader() : BytePieceReader(ORDER_NETWORK) {}
  NetBytePieceReader(const void* data, size_t len) 
      : BytePieceReader(data, len, ORDER_NETWORK) {}
};

// --- HostByteBufferWriter ----------------------------------------------------

class CRBASE_EXPORT HostByteBufferWriter : public ByteBufferWriter {
 public:
  HostByteBufferWriter(const HostByteBufferWriter&) = delete;
  HostByteBufferWriter& operator=(const HostByteBufferWriter&) = delete;

  HostByteBufferWriter() : ByteBufferWriter(ORDER_HOST) {};
};

// -- Span ---------------------------------------------------------------------

inline Span<uint8_t> AsBytes(ByteBufferWriter& data) {
  return Span<uint8_t>(data.data(), data.length());
}

inline Span<const uint8_t> AsConstBytes(const ByteBufferWriter& data) {
  return Span<const uint8_t>(data.data(), data.length());
}

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_BUFFER_BYTE_BUFFER_H_