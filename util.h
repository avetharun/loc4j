#pragma once

#ifndef LOC4J_UTIL_H
#define LOC4J_UTIL_H
#include <cstdint>
#include <memory>
#include "locfile.h"
#include <numeric>
#include <bit>
typedef unsigned char      uint08_t;
namespace loc4jutil {

	uint16_t efix16(uint16_t number) {
		if (std::endian::native == std::endian::little) {
			return (number << 8) | (number >> 8);
		}
		return number;
	}

	uint32_t efix32(uint32_t number) {
		if (std::endian::native == std::endian::little) {
			return ((number & 0xFF) << 24) | ((number & 0xFF00) << 8) | ((number & 0xFF0000) >> 8) | (number >> 24);
		}
		else {
			return number;
		}
	}
	
	uint64_t efix64(uint64_t number) {
		if (std::endian::native == std::endian::little) {
			return ((number & 0x00000000000000FFULL) << 56) |
				((number & 0x000000000000FF00ULL) << 40) |
				((number & 0x0000000000FF0000ULL) << 24) |
				((number & 0x00000000FF000000ULL) << 8) |
				((number & 0x000000FF00000000ULL) >> 8) |
				((number & 0x0000FF0000000000ULL) >> 24) |
				((number & 0x00FF000000000000ULL) >> 40) |
				((number & 0xFF00000000000000ULL) >> 56);
		}
		return number;
	}


	template <typename T> static inline T rd_t(char* buffer, size_t offset) {return *(T*)(buffer + offset); }
	uint08_t static inline rd_u8(char* buffer, size_t offset) { return rd_t<uint08_t>(buffer, offset); }
	uint16_t static inline rd_u16(char* buffer, size_t offset) {
		return efix16(rd_t<uint16_t>(buffer, offset));
	}
	uint32_t static inline rd_u32(char* buffer, size_t offset) { return efix32(rd_t<uint32_t>(buffer, offset)); }
	uint64_t static inline rd_u64(char* buffer, size_t offset) { return efix64(rd_t<uint64_t>(buffer, offset)); }
	loc4j::USTR	 static inline rd_str(char* buffer, size_t offset) {
		uint16_t slen = rd_u16(buffer, offset);
		loc4j::USTR ustr(slen);
		ustr.str.resize(slen);
		memcpy(ustr.str.data(), buffer + (offset + 2), slen);
		return ustr;
	}
	static inline void rdp_advance(size_t* offset, size_t amount) {
		*offset += amount;
	}
	template <typename T> static inline T rdp_t(char* buffer, size_t* offset) {
		T out = rd_t<T>(buffer, *offset);
		rdp_advance(offset, sizeof(T));
		return out;
	}

	uint08_t static inline rdp_u8(char* buffer, size_t* offset) { return rdp_t<uint08_t>(buffer, offset); }
	uint16_t static inline rdp_u16(char* buffer, size_t* offset) { return efix16(rdp_t<uint16_t>(buffer, offset)); }
	uint32_t static inline rdp_u32(char* buffer, size_t* offset) { return efix32(rdp_t<uint32_t>(buffer, offset)); }
	uint64_t static inline rdp_u64(char* buffer, size_t* offset) { return efix64(rdp_t<uint64_t>(buffer, offset)); }


	loc4j::USTR	 static inline rdp_str(char* buffer, size_t* offset) {
		uint16_t slen = rd_u16(buffer, *offset);
		loc4j::USTR ustr(slen);
		ustr.str.resize(slen);
		memcpy(ustr.str.data(), buffer + (*offset + 2), slen);
		rdp_advance(offset, (size_t)slen + 2);
		return ustr;
	}
};

#endif
