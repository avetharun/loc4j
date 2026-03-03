// loc4j.cpp : Defines the entry point for the application.
//

#include "loc4j.h"

#include <fstream>
#include <sstream>
#include "argparse.hpp"
#include "locfile.h"
enum RUNTYPE {
	COMPILE, DECOMPILE, NONE
};
static RUNTYPE _runtype = RUNTYPE::NONE;
int main(int argc, char** argv) {
	// TODO: Implement compilation and decompilation via arguments. (At the moment, reverse engineering the filetype takes priority)
	argparse::ArgumentParser program("loc4j");
	auto& group = program.add_mutually_exclusive_group(true);
	group.add_argument("-d").action([&](const auto&) {_runtype = DECOMPILE; }).implicit_value(true);
	group.add_argument("-c").action([&](const auto &) {_runtype = COMPILE; }).implicit_value(true);
	program.add_argument("files").remaining();
	std::vector<std::string> files;
	try {
		program.parse_args(argc, argv);
	}
	catch (const std::exception& err) {
		std::cerr << err.what() << std::endl;
		std::cerr << program;
		std::exit(1);
	}
	try {
		if (!program.is_used("-d") && !program.is_used("-c")) {
			printf("Required either \"-c\" for COMPILE or \"-d\" for DECOMPILE");
			return 1;
		}
		files = program.get<std::vector<std::string>>("files");
	}
	catch (std::logic_error& e) {
		std::cout << "No files provided" << std::endl;
	}
	if (_runtype == RUNTYPE::DECOMPILE) {
		FILE* file = fopen(files.at(0).c_str(), "rb");
		char* buffer;
		long length;
		/// File validation & loading
		{
			if (file == NULL) {
				perror("Error opening file");
				return NULL;
			}
			if (fseek(file, 0, SEEK_END) != 0) {
				perror("Error seeking to end of file");
				fclose(file);
				return NULL;
			}
			length = ftell(file);
			if (length == -1) {
				perror("Error getting file size");
				fclose(file);
				return NULL;
			}
			if (fseek(file, 0, SEEK_SET) != 0) {
				perror("Error seeking to start of file");
				fclose(file);
				return NULL;
			}
			buffer = (char*)malloc(length + 1); // +1 for a potential null terminator if treating as a string
			if (buffer == NULL) {
				perror("Error allocating memory");
				fclose(file);
				return NULL;
			}
			// Read the entire file into the buffer
			size_t bytes_read = fread(buffer, 1, length, file);
			if (bytes_read != length) {
				perror("Error reading file content");
				free(buffer);
				fclose(file);
				return NULL;
			}
			fclose(file);
			buffer[length] = '\0';
		};
		loc4j::LOCFILE loc = loc4j::parse_loc_file(buffer, length);
		std::filesystem::create_directory("localization");
		long i = 0;
		for (loc4j::LOCLANG language : loc.languages) {
			//const char* oname = (char*)malloc();
			auto oname = (std::string("localization/") + language.lang_id.str.c_str() + ".txt");
			std::filesystem::remove(oname.c_str());
			printf("'%s' -> '%s'\n", language.lang_id.str.c_str(), oname.c_str());
			FILE* ofile = fopen(oname.c_str(), "w");
			long ei = 0;
			for (loc4j::USTR entry : language.entries) {
				fprintf(ofile, "%s\n", entry.str.size(), entry.str.c_str());
				//printf("Wrote %s\n", entry.str.c_str());
				//fputc('\n', ofile);
				ei++;
			}
			fclose(ofile);
			i++;
		}
	}
	return 0;
}
