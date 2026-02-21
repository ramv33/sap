#include <map>
#include <string>
#include <vector>
#include <iostream>
#include <iterator>

#include "ArgDef.hpp"
#include "Parser.hpp"

using std::vector;
using std::string;
using std::begin;
using std::end;

namespace sap {

	void Parser::parse(int argc, char **c_argv)
	{
		vector<string> argv(c_argv+1, c_argv+argc);
		bool stoparg = false;

		for (int i = 0; i < argc-1; i++) {
			// std::cout << i << ": " << argv[i] << std::endl;
			if (!stoparg && argv[i] == "--") {
				stoparg = true;
				continue;
			}

			if (stoparg) {
				posargs.push_back(argv[i]);
				continue;
			}

			if (!validopt(argv[i])) {
				std::cout << "positional\n";
				posargs.push_back(argv[i]);
				continue;
			}

			int j = find_def(argv[i]);
			if (j == -1) {
				posargs.push_back(argv[i]);
				continue;
			}

			// std::cout << "found def: ";
			ArgDef def = defs[j];
			// args[def.optname] = "";
			// std::cout << def.optname << ": ";
			if (!def.arg_required) {
				// std::cout << "arg not required\n";
				args[def.optname] = "true";
				continue;
			} else if (++i == argc) {
				std::cerr << "arg not provided" << std::endl;
			} else {
				string val = argv[i];
				args[def.optname] = val;
				// std::cout << "val=" << val << "\n";
			}
		}
	}
}
