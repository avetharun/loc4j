#include "locfile.h"
#include "util.h"
#include <iostream>
#include <cassert>
using namespace loc4j;

#include <unordered_map>
LOCFILE loc4j::parse_loc_file(char* bytes, size_t file_length) {
	auto locfile = LOCFILE();
	size_t _offset=0;
	size_t* offset = &_offset;
	locfile.FILE_HEADER = loc4jutil::rdp_u32(bytes, offset);
	locfile.NUMLANGS = loc4jutil::rdp_u32(bytes, offset);
	//locfile.lang_keys = (LOCLANGKEY*)malloc(sizeof(LOCLANGKEY) * locfile.NUMLANGS);
	std::cout << "Current offset: " << std::hex << std::showbase << _offset << "\n";
	for (unsigned i = 0; i < locfile.NUMLANGS; i++) {
		auto ustr = loc4jutil::rdp_str(bytes, offset);
		long langLength = (long)loc4jutil::rdp_u32(bytes, offset);
		std::cout << "Lang Length: " << std::hex << std::showbase << langLength<< "\n";
		printf("Language: %.*s: ", ustr.length, ustr.str.c_str());
		printf("%u bytes in length\n", langLength);
		LOCLANGKEY key = LOCLANGKEY();
		key.lang_id = ustr;
		key.length = langLength;
		locfile.lang_keys.push_back(key);
		
	}
	std::cout << "Current offset: " << std::hex << std::showbase << _offset << "\n";
	_offset += 3; // Not sure what these 3 bytes are for, but they exist
	long ENDOFFSET = _offset;
	for (unsigned li = 0; li < locfile.NUMLANGS; li++) {
		long LANGBEGIN = _offset;
		assert(loc4jutil::rdp_u16(bytes, offset) == 0x0101); // Begin language specifier?
		auto ucurlang = loc4jutil::rdp_str(bytes, offset);
		long expected_entries = loc4jutil::rdp_u32(bytes, offset);
		int actual_entries = 0;
		LOCLANG lang;
		lang.lang_id = USTR(ucurlang);
		printf("Beginning language '%.*s' with length %u\n", lang.lang_id.length, lang.lang_id.str.c_str(), locfile.lang_keys[li].length);
		while (actual_entries < expected_entries) {
			auto ustr = loc4jutil::rdp_str(bytes, offset);
			printf("\t'%.*s'\n", ustr.length, ustr.str.c_str());
			lang.entries.push_back(ustr);
			actual_entries++;
		}
		lang.num_entries = actual_entries;
		_offset = LANGBEGIN + locfile.lang_keys[li].length;
		printf("Entries (Actual): %d | Expected: %d\n", actual_entries, expected_entries);
		assert(actual_entries == expected_entries);
		locfile.languages.push_back(lang);
		//std::cout << "Current offset: " << std::hex << std::showbase << _offset << "\n";
	}
	return locfile;
}
