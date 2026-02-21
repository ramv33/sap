#include <string>
#include <vector>
#include <map>
#include <set>

#include "ArgDef.hpp"

namespace sap {

class Parser {
private:
	std::vector<ArgDef> defs;
	std::map<std::string, std::string> args;
	std::vector<std::string> posargs;
	std::set<std::string> validopts;
	bool ignore_invalidopts;

	int find_def(std::string opt)
	{
		if (!validopt(opt))
			return -1;

		for (size_t i = 0; i < defs.size(); i++) {
			if (defs[i].longopt == opt || defs[i].shortopt == opt)
				return i;
		}

		return -1;
	}

public:
	Parser() : ignore_invalidopts{true} {}

	Parser(std::vector<ArgDef> defs, bool b=true)
	  : defs{defs}, ignore_invalidopts{b}
	{
		for (auto &def : defs) {
			if (!def.shortopt.empty())
				validopts.insert(def.shortopt);
			if (!def.longopt.empty())
				validopts.insert(def.longopt);
			// std::cout << "shortopt = " << def.shortopt
			// 	<< ", longopt = " << def.longopt << std::endl;
		}
	}

	void add(ArgDef def)
	{
		defs.push_back(def);
		if (!def.shortopt.empty())
			validopts.insert(def.shortopt);
		if (!def.longopt.empty())
			validopts.insert(def.longopt);
		// std::cout << "shortopt = " << def.shortopt
		// 	<< ", longopt = " << def.longopt << std::endl;
	}

	bool validopt(std::string arg)
	{
		// std::cout << "[validopt] " << arg << std::endl;
		return validopts.contains(arg);
	}

	void set_ignore_invalidopts(bool b)
	{
		ignore_invalidopts = b;
	}

	bool get_ignore_invalidopts()
	{
		return ignore_invalidopts;
	}

	std::string operator[](std::string optname)
	{
		return args[optname];
	}

	ArgDef get_def(std::string optname)
	{
		for (auto& def: defs)
			if (def.optname == optname)
				return def;
	}


	void parse(int argc, char **argv);
};

}
