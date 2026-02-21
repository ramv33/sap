#include <iostream>

#include "Parser.hpp"

int main(int argc, char **argv)
{
	sap::ArgDef def1;
	def1.longopt = "--key";
	def1.shortopt = "-k";
	def1.optname = "key";
	def1.arg_required = true;
	sap::ArgDef def2;
	def2.longopt = "--verbose";
	def2.shortopt = "-v";
	def2.optname = "verbose";
	def2.arg_required = false;

	std::vector<sap::ArgDef> argdefs {def1, def2};
	sap::Parser args {argdefs};

	args.parse(argc, argv);
	std::cout << "key = " << args["key"] << std::endl;
	if (args["verbose"] == "true")
		std::cout << "verbose\n";

	return 0;
}
