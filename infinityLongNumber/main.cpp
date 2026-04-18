#include "arbitraryPrecisionArithmetic.h"
#include <iostream>

int main()
{
	std::string str1, str2;
	std::cout << "Enter the first large number: ";
	std::cin >> str1;
	std::cout << "Enter the second large number: ";
	std::cin >> str2;
	arbitraryPrecisionArithmetic num1(str1);
	arbitraryPrecisionArithmetic num2(str2);
	std::cout << "num1: " << num1.toString() << std::endl;
	std::cout << "num2: " << num2.toString() << std::endl;
	std::cout << "num1 + num2: " << (num1 + num2).toString() << std::endl;
	std::cout << "num1 - num2: " << (num1 - num2).toString() << std::endl;
	std::cout << "num1 * num2: " << (num1 * num2).toString() << std::endl;
	std::cout << "num1 / num2: " << (num1 / num2).toString() << std::endl;
	std::cout << "num1 % num2: " << (num1 % num2).toString() << std::endl;
	return 0;
}
