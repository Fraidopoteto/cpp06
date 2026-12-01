#include "ScalarConverter.hpp"

int main(int argc, char **argv)
{
	if (argc != 2)
		std::cout << "Usage: ./convert arg\n";

	ScalarConverter::convert(argv[1]);
}