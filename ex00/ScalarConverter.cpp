#include "ScalarConverter.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <climits>
#include <cfloat>
#include <cerrno>

ScalarConverter::ScalarConverter()
{
}

ScalarConverter::ScalarConverter(const ScalarConverter &src)
{
	(void)src;
}

ScalarConverter::~ScalarConverter()
{
}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter &src)
{ 
	(void)src;
	return (*this);
}

static bool isPseudo(const std::string &literal)
{
	const char* pseudoWords[] = { "nan", "nanf", "+inf", "+inff", "-inf", "-inff" };
	for (int i = 0; i < 6; ++i)
		if (literal == pseudoWords[i])
			return (true);
	return (false);
}

static bool isChar(const std::string& str)
{
	return (str.size() == 1 && !isdigit(str[0]) && isprint(static_cast<unsigned char>(str[0])));
}

static bool isInt(const std::string& str)
{
	size_t i = 0;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str.size() == 1)
			return (false);
		i++;
	}
	for (; i < str.size(); i++)
	{
		if (!isdigit(str[i]))
			return (false);
	}
	return (true);
}

static bool isFloat(const std::string& str)
{
	if (str.size() < 3 || str[str.size() - 1] != 'f')
		return (false);
	bool dot = false;
	bool digit = false;
	size_t i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	for (; i < str.size() - 1; i++)
	{
		if (str[i] == '.')
		{
			if (dot)
				return (false);
			dot = true;
		}
		else if (isdigit(str[i]))
			digit = true;
		else
			return (false);
	}
	return (dot && digit);
}

static bool isDouble(const std::string& str)
{
	if (str.size() < 2)
		return (false);
	size_t i = 0;
	bool dot = false;
	bool digit = false;
	if (str[i] == '+' || str[i] == '-')
		i++;
	for (; i < str.size() - 1; i++)
	{
		if (str[i] == '.')
		{
			if (dot)
				return (false);
			dot = true;
		}
		else if (isdigit(str[i]))
			digit = true;
		else
			return (false);
	}
	return (dot && digit);
}

static int detectType(const std::string &literal)
{
	bool (*checkers[])(const std::string &) = 
	{
		&isChar,
		&isInt,
		&isFloat,
		&isDouble
	};
	for (int i = 0; i < 4; i++)
	{
		if (checkers[i](literal) == true)
			return (i);
	}
	return (4);
}

static int getPrecision(const std::string &literal)
{
	size_t dot = literal.find('.');
	if (dot == std::string::npos)
		return (1);
	size_t fpos = literal.find('f');
	if (fpos == std::string::npos)
		fpos = literal.size();
	return (static_cast<int>(fpos - dot - 1));
}

static void printChar(double dval)
{
	if (dval < 0 || dval > 127)
		std::cout << "char: impossible\n";
	else if (!isprint(static_cast<unsigned char>(dval)))
		std::cout << "char: Non displayable\n";
	else
		std::cout << "char: '" << static_cast<char>(dval) << "'\n";
}

static void printInt(double dval)
{
	if (dval < static_cast<double>(INT_MIN) || dval > static_cast<double>(INT_MAX))
		std::cout << "int: impossible\n";
	else
		std::cout << "int: " << static_cast<int>(dval) << "\n";
}

static void printFloat(double dval, int precision)
{
	if (dval > FLT_MAX || dval < -FLT_MAX)
	{
		std::cout << "float: impossible\n";
		return;
	}
	float fval = static_cast<float>(dval);
	if (fabs(fval) > 16777216.0f)
		std::cout << std::scientific << std::setprecision(6);
	else
		std::cout << std::fixed << std::setprecision(precision); 
	std::cout << "float: " << fval << "f\n";
}

static void printDouble(double dval, int precision)
{
	if (fabs(dval) > 9007199254740991.0)
		std::cout << std::scientific << std::setprecision(6);
	else
		std::cout << std::fixed << std::setprecision(precision);
	std::cout << "double: " << dval << "\n";
}

static void convertNumber(const std::string &literal)
{
	char *end = NULL;
	errno = 0;
	double dval = std::strtod(literal.c_str(), &end);
	if (dval == 0)
		dval = 0;
	if ((*end != '\0' && *end != 'f') || errno == ERANGE)
	{
		std::cout << "char: impossible\nint: impossible\nfloat: impossible\ndouble: impossible\n";
		return;
	}
	int precision = getPrecision(literal);
	if (precision > 6) precision = 6;
	printChar(dval);
	printInt(dval);
	printFloat(dval, precision);
	printDouble(dval, precision);
}

static void convertChar(const std::string &literal)
{
	char c = literal[0];
	std::cout << "char: '" << c << "'\n";
	std::cout << "int: " << static_cast<int>(c) << "\n";
	std::cout << "float: " << static_cast<float>(c) << ".0f\n";
	std::cout << "double: " << static_cast<double>(c) << ".0\n";
}

static void convertUnknown(const std::string &literal)
{
	(void)literal;
	std::cout << "char: impossible\nint: impossible\nfloat: impossible\ndouble: impossible\n";
}

void ScalarConverter::convert(const std::string &literal)
{
	if (literal.empty())
	{
		std::cout << "Empty String.\n";
		return;
	}
	if (isPseudo(literal))
	{
		std::cout << "char: impossible\nint: impossible\n";
		if (literal == "nan" || literal == "nanf")
			std::cout << "float: nanf\ndouble: nan\n"; 
		else if (literal == "+inf" || literal == "+inff")
			std::cout << "float: +inff\ndouble: +inf\n";
		else if (literal == "-inf" || literal == "-inff")
			std::cout << "float: -inff\ndouble: -inf\n";
		return;
	}
	int type = detectType(literal);
	switch (type)
	{
		case 0: convertChar(literal); break;
		case 1:
		case 2:
		case 3: convertNumber(literal); break;
		default: convertUnknown(literal); break;
	}
}
