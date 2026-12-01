#include "ScalarConverter.hpp"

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

	char* endPtr = NULL;
	double val = std::strtod(literal.c_str(), &endPtr);

	std::string remainder(endPtr);
	if (!remainder.empty() && remainder != "f") {
		std::cout << "char: impossible\nint: impossible\nfloat: impossible\ndouble: impossible" << std::endl;
		return;
	}
	if (remainder == "f" && literal.find('.') == std::string::npos) {
		std::cout << "char: impossible\nint: impossible\nfloat: impossible\ndouble: impossible" << std::endl;
		return;
	}

	// TODO: Hier jetzt val (oder je nach erkanntem Typ int/float/double) sauber ausgeben:
	// - char: prüfen ob val >= 0 && val <= 127, dann std::isprint(static_cast<char>(val))
	// - int: prüfen ob val >= INT_MIN && val <= INT_MAX, sonst "impossible"
	// - float: prüfen ob val >= -FLT_MAX && val <= FLT_MAX, sonst "impossible" (mit std::fixed << std::setprecision(1))
	// - double: mit std::fixed << std::setprecision(1) ausgeben
}
