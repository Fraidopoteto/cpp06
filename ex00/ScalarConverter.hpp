#ifndef SCALARCONVERTER_HPP
# define SCALARCONVERTER_HPP

# include <iostream>
# include <string>
# include <cstdlib>
# include <climits>
# include <cfloat>
# include <cmath>
# include <cctype>
# include <iomanip>

class ScalarConverter
{
	private:
		ScalarConverter();
		ScalarConverter(const ScalarConverter& arg);
		ScalarConverter& operator=(const ScalarConverter& rhs);
		~ScalarConverter();

	public:
		static void	convert(const std::string& arg);
};

#endif
