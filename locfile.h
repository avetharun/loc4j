#pragma once
#include <cstdint>
#ifndef LOCFILE_H
#define LOCFILE_H
#include <fstream>
#include <vector>
// File length : 0x0014885b
// Encoded in BIG ENDIAN!!
namespace loc4j {
	struct USTR {
		std::string str = "";
		uint16_t length = 0;
		USTR() {}
		USTR(uint16_t len) {
			this->length = len;
			str.resize(len);
		}
		USTR(std::string _str) {
			str = _str;
			length = _str.length();
		}
		operator const char* () {
			return str.c_str();
		}
		operator std::string () {
			return str;
		}
	};
	struct LOCLANGKEY {
		USTR lang_id = USTR("");
		uint32_t length; // Length of the language partition, not the language key
	};
	
	struct LOCLANG {
		USTR lang_id;
		uint32_t num_entries;
		std::vector<USTR> entries;
		void add_entry(USTR entry) {
		}
	};
	struct LOCFILE {
		uint32_t FILE_HEADER; // Possible file header? 0x0000 from all examples
		uint32_t NUMLANGS;
		std::vector<LOCLANGKEY> lang_keys;
		std::vector<LOCLANG> languages;
	};
	
	LOCFILE parse_loc_file(char* bytes, size_t file_length);
}

#endif