#include "ScalarConverter.hpp"
#include <cctype>
#include <cfloat>
#include <climits>

ScalarConverter::ScalarConverter() {}
ScalarConverter::ScalarConverter(const ScalarConverter& src) { (void)src; }
ScalarConverter& ScalarConverter::operator=(const ScalarConverter& rhs) { (void)rhs; return *this; }
ScalarConverter::~ScalarConverter() {}

static bool isPseudoLiteral(const std::string& s) {
	return (s == "nan" || s == "nanf" || s == "+inf" || s == "+inff" || s == "-inf" || s == "-inff");
}

static void printPseudo(const std::string& s) {
	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;
	if (s == "nan" || s == "nanf") {
		std::cout << "float: nanf" << std::endl;
		std::cout << "double: nan" << std::endl;
	} else if (s[0] == '+') {
		std::cout << "float: +inff" << std::endl;
		std::cout << "double: +inf" << std::endl;
	} else {
		std::cout << "float: -inff" << std::endl;
		std::cout << "double: -inf" << std::endl;
	}
}

static void	printCharacter(const double val) {
	if (val >= 0 && val <= 127) {
		if (std::isprint(static_cast<char>(val))){
			std::cout << "char: '" << static_cast<char>(val) << "'" << std::endl;
			return ;
		}
		std::cout << "char: Non displayable" << std::endl;
		return ;
	}
	std::cout << "char: impossible" << std::endl;
}

static void	printInteger(const double val) {
	if (val >= INT_MIN && val <= INT_MAX) {
		std::cout << "int: " << static_cast<int>(val) << std::endl;
		return ;
	}
	std::cout << "int: impossible" << std::endl;
}

static void	printFloat(const double val) {
	if (val >= -FLT_MAX && val <= FLT_MAX) {
		std::cout << "float: " << std::fixed << std::setprecision(1) << static_cast<float>(val) << "f" << std::endl;
		return ;
	}
	std::cout << "float: impossible" << std::endl;
}

static void	printDouble(const double val) {
	std::cout << "double: " << std::fixed << std::setprecision(1) << val << std::endl;
}

void ScalarConverter::convert(const std::string& literal) {
	if (literal.empty()) {
		std::cout << "Invalid input" << std::endl;
		return;
	}

	if (isPseudoLiteral(literal)) {
		printPseudo(literal);
		return;
	}

	if (literal.length() == 1 && !std::isdigit(literal[0])) {
		char c = literal[0];

		std::cout << "char: '" << c << "'" << std::endl;
		std::cout << "int: " << static_cast<int>(c) << std::endl;
		std::cout << "float: " << std::fixed << std::setprecision(1) << static_cast<float>(c) << "f" << std::endl;
		std::cout << "double: " << std::fixed << std::setprecision(1) << static_cast<double>(c) << std::endl;
		return;
	}
	if (literal.length() == 3 && literal[0] == '\'' && literal[2] == '\'') {
		char c = literal[1];

		std::cout << "char: '" << c << "'" << std::endl;
		std::cout << "int: " << static_cast<int>(c) << std::endl;
		std::cout << "float: " << std::fixed << std::setprecision(1) << static_cast<float>(c) << "f" << std::endl;
		std::cout << "double: " << std::fixed << std::setprecision(1) << static_cast<double>(c) << std::endl;
		return;
	}

	errno = 0;
	char* endPtr = NULL;
	double val = std::strtod(literal.c_str(), &endPtr);


	if (errno == ERANGE) {
		std::cout << "char: impossible\nint: impossible\nfloat: impossible\ndouble: impossible" << std::endl;
		return;
	}

	std::string remainder(endPtr);
	if (!remainder.empty() && remainder != "f") {
		std::cout << "char: impossible\nint: impossible\nfloat: impossible\ndouble: impossible" << std::endl;
		return;
	}
	if (remainder == "f" && literal.find('.') == std::string::npos) {
		std::cout << "char: impossible\nint: impossible\nfloat: impossible\ndouble: impossible" << std::endl;
		return;
	}
	
	printCharacter(val);
	printInteger(val);
	printFloat(val);
	printDouble(val);
}
