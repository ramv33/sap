#ifndef ARGDEF_HPP
#define ARGDEF_HPP

#include <string>

namespace sap {

struct ArgDef {
	std::string longopt;
	std::string help_text;
	std::string shortopt;
	std::string optname;
	bool arg_required;
	bool required;
	bool hidden;
};

}

#endif
