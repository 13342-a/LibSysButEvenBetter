#pragma once

#include <iostream>
#include <string_view>
#include <string>

namespace Util
{
	class IOManager
	{
		std::istream* in;
		std::ostream* out;
	public:
		//explicit specifier forces all constructions to be explicit i.e. no implicit type conversing
		explicit IOManager(std::istream& pin = std::cin, std::ostream& pout = std::cout) :
			in(&pin), out(&pout) {}
		//~IOManager() = default; <- actually writing this may cause suppressed auto stuff
		
		IOManager(const IOManager& other) = delete;
		IOManager& operator= (const IOManager& other) = delete;
		IOManager(IOManager&& other) = delete;
		IOManager& operator= (IOManager&& other) = delete;

		bool readLine(std::string& line);
		void writeLine(std::string_view line);

		void setIn(std::istream& newin);
		void setOut(std::ostream& newout);
	};
}