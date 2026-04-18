#include "arbitraryPrecisionArithmetic.h"
#include <algorithm>
#include <stdexcept>

arbitraryPrecisionArithmetic::arbitraryPrecisionArithmetic()
	: digits(1, 0), isNegative(false)
{

}

arbitraryPrecisionArithmetic::arbitraryPrecisionArithmetic(const std::string& number)
	: isNegative(false)
{
	if (number.empty() || (number.size() == 1 && number[0] == '-'))
	{
		digits.push_back(0);
		return;
	}

	size_t start = 0;
	if (number[0] == '-')
	{
		isNegative = true;
		start = 1;
	}

	for (long i = static_cast<long>(number.size()); i > static_cast<long>(start); i -= BASE_DIGITS)
	{
		long begin = std::max(static_cast<long>(start), i - BASE_DIGITS);
		long len = i - begin;
		digits.push_back(std::stol(number.substr(begin, len)));
	}

	removeLeadingZeros();
}

arbitraryPrecisionArithmetic::~arbitraryPrecisionArithmetic()
{
	digits.clear();
}

void arbitraryPrecisionArithmetic::removeLeadingZeros()
{
	while (digits.size() > 1 && digits.back() == 0)
		digits.pop_back();
	if (digits.size() == 1 && digits[0] == 0)
		isNegative = false;
}

std::string arbitraryPrecisionArithmetic::toString() const
{
	if (digits.empty())
		return "0";

	std::string result;
	if (isNegative)
		result += '-';

	result += std::to_string(digits.back());
	for (long i = static_cast<long>(digits.size()) - 2; i >= 0; --i)
	{
		std::string segment = std::to_string(digits[i]);
		result += std::string(BASE_DIGITS - segment.size(), '0') + segment;
	}

	return result;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::pow(const arbitraryPrecisionArithmetic& exponent) const
{
	return (*this) ^ exponent;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::sqrt() const
{
	if (isNegative)
		throw std::invalid_argument("Cannot calculate square root of negative number");

	arbitraryPrecisionArithmetic left("0"), right = *this, mid;
	while (left <= right)
	{
		mid = (left + right) / arbitraryPrecisionArithmetic("2");
		if (mid * mid <= *this)
			left = mid + arbitraryPrecisionArithmetic("1");
		else
			right = mid - arbitraryPrecisionArithmetic("1");
	}
	return left - arbitraryPrecisionArithmetic("1");
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::gcd(const arbitraryPrecisionArithmetic& other) const
{
	if (*this == arbitraryPrecisionArithmetic("0"))
		return other;
	if (other == arbitraryPrecisionArithmetic("0"))
		return *this;
	arbitraryPrecisionArithmetic a = *this, b = other;
	a.isNegative = false;
	b.isNegative = false;
	while (b != arbitraryPrecisionArithmetic("0"))
	{
		arbitraryPrecisionArithmetic temp = b;
		b = a % b;
		a = temp;
	}
	return a;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::lcm(const arbitraryPrecisionArithmetic& other) const
{
	return (*this / this->gcd(other)) * other;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::factorial() const
{
	if (isNegative)
		throw std::invalid_argument("Cannot calculate factorial of negative number");

	arbitraryPrecisionArithmetic result("1");
	for (arbitraryPrecisionArithmetic i("2"); i <= *this; i = i + arbitraryPrecisionArithmetic("1"))
		result = result * i;
	return result;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::fibonacci() const
{
	if (isNegative)
		throw std::invalid_argument("Cannot calculate fibonacci of negative number");

	if (*this == arbitraryPrecisionArithmetic("0"))
		return arbitraryPrecisionArithmetic("0");
	if (*this == arbitraryPrecisionArithmetic("1"))
		return arbitraryPrecisionArithmetic("1");
	arbitraryPrecisionArithmetic a("0"), b("1"), c;
	for (arbitraryPrecisionArithmetic i("2"); i <= *this; i = i + arbitraryPrecisionArithmetic("1"))
	{
		c = a + b;
		a = b;
		b = c;
	}
	return c;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::modInverse(const arbitraryPrecisionArithmetic& modulus) const
{
	arbitraryPrecisionArithmetic m0 = modulus, t, q;
	arbitraryPrecisionArithmetic x0("0"), x1("1");
	arbitraryPrecisionArithmetic a = *this;
	if (modulus == arbitraryPrecisionArithmetic("1"))
		return arbitraryPrecisionArithmetic("0");
	arbitraryPrecisionArithmetic modulusCopy = modulus;
	while (a > arbitraryPrecisionArithmetic("1"))
	{
		q = a / modulusCopy;
		t = modulusCopy;
		arbitraryPrecisionArithmetic tempMod = a % modulusCopy;
		modulusCopy = tempMod;
		a = t;
		t = x0;
		x0 = x1 - q * x0;
		x1 = t;
	}
	if (x1 < arbitraryPrecisionArithmetic("0"))
		x1 = x1 + m0;
	return x1;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::modPow(const arbitraryPrecisionArithmetic& exponent, const arbitraryPrecisionArithmetic& modulus) const
{
	arbitraryPrecisionArithmetic result("1");
	arbitraryPrecisionArithmetic base = *this % modulus;
	arbitraryPrecisionArithmetic exp = exponent;
	while (exp > arbitraryPrecisionArithmetic("0"))
	{
		if ((exp.digits[0] % 2) == 1)
			result = (result * base) % modulus;
		base = (base * base) % modulus;
		exp = exp / arbitraryPrecisionArithmetic("2");
	}
	return result;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::modSqrt(const arbitraryPrecisionArithmetic& modulus) const
{
	if (*this == arbitraryPrecisionArithmetic("0"))
		return arbitraryPrecisionArithmetic("0");
	if (modulus == arbitraryPrecisionArithmetic("2"))
		return *this % modulus;
	if (modPow((modulus - arbitraryPrecisionArithmetic("1")) / arbitraryPrecisionArithmetic("2"), modulus) != arbitraryPrecisionArithmetic("1"))
		return arbitraryPrecisionArithmetic("-1");
	arbitraryPrecisionArithmetic s("0"), q = modulus - arbitraryPrecisionArithmetic("1");
	while (q % arbitraryPrecisionArithmetic("2") == arbitraryPrecisionArithmetic("0"))
	{
		s = s + arbitraryPrecisionArithmetic("1");
		q = q / arbitraryPrecisionArithmetic("2");
	}
	arbitraryPrecisionArithmetic z("2");
	while (z.modPow((modulus - arbitraryPrecisionArithmetic("1")) / arbitraryPrecisionArithmetic("2"), modulus) == arbitraryPrecisionArithmetic("1"))
		z = z + arbitraryPrecisionArithmetic("1");
	arbitraryPrecisionArithmetic m = s, c = z.modPow(q, modulus), r = modPow((q + arbitraryPrecisionArithmetic("1")) / arbitraryPrecisionArithmetic("2"), modulus), t = modPow(q, modulus);
	while (t != arbitraryPrecisionArithmetic("0") && t != arbitraryPrecisionArithmetic("1"))
	{
		arbitraryPrecisionArithmetic temp = t;
		arbitraryPrecisionArithmetic i("0");
		while (temp != arbitraryPrecisionArithmetic("1"))
		{
			temp = temp.modPow(arbitraryPrecisionArithmetic("2"), modulus);
			i = i + arbitraryPrecisionArithmetic("1");
			if (i == m)
				return arbitraryPrecisionArithmetic("-1");
		}
		arbitraryPrecisionArithmetic b = c.modPow(arbitraryPrecisionArithmetic("1") << (m - i - arbitraryPrecisionArithmetic("1")), modulus);
		m = i;
		c = b.modPow(arbitraryPrecisionArithmetic("2"), modulus);
		r = (r * b) % modulus;
		t = (t * c) % modulus;
	}
	return r;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::modExp(const arbitraryPrecisionArithmetic& exponent, const arbitraryPrecisionArithmetic& modulus) const
{
	return modPow(exponent, modulus);
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::numberOfDigits() const
{
	if (digits.size() == 1 && digits[0] == 0)
		return arbitraryPrecisionArithmetic("1");
	long totalDigits = (digits.size() - 1) * BASE_DIGITS;
	long highDigit = digits.back();
	while (highDigit > 0)
	{
		totalDigits++;
		highDigit /= 10;
	}
	return arbitraryPrecisionArithmetic(std::to_string(totalDigits));
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::numberOfDigits(const arbitraryPrecisionArithmetic& base) const
{
	arbitraryPrecisionArithmetic count("0");
	arbitraryPrecisionArithmetic value = *this;
	value.isNegative = false;
	while (value > arbitraryPrecisionArithmetic("0"))
	{
		value = value / base;
		count = count + arbitraryPrecisionArithmetic("1");
	}
	return count;
}

arbitraryPrecisionArithmetic& arbitraryPrecisionArithmetic::operator=(const std::string& str)
{
	*this = arbitraryPrecisionArithmetic(str);
	return *this;
}

arbitraryPrecisionArithmetic& arbitraryPrecisionArithmetic::operator=(int value)
{
	return *this = std::to_string(value);
}

arbitraryPrecisionArithmetic& arbitraryPrecisionArithmetic::operator=(long long value)
{
	return *this = std::to_string(value);
}

arbitraryPrecisionArithmetic& arbitraryPrecisionArithmetic::operator=(unsigned int value)
{
	return *this = std::to_string(value);
}

arbitraryPrecisionArithmetic& arbitraryPrecisionArithmetic::operator=(unsigned long long value)
{
	return *this = std::to_string(value);
}

bool arbitraryPrecisionArithmetic::operator==(const arbitraryPrecisionArithmetic& other) const
{
	return isNegative == other.isNegative && digits == other.digits;
}

bool arbitraryPrecisionArithmetic::operator!=(const arbitraryPrecisionArithmetic& other) const
{
	return !(*this == other);
}

bool arbitraryPrecisionArithmetic::operator<(const arbitraryPrecisionArithmetic& other) const
{
	if (isNegative != other.isNegative)
		return isNegative;

	bool result = false;
	if (digits.size() != other.digits.size())
		result = digits.size() < other.digits.size();
	else
	{
		for (long i = static_cast<long>(digits.size()) - 1; i >= 0; --i)
		{
			if (digits[i] != other.digits[i])
			{
				result = digits[i] < other.digits[i];
				break;
			}
		}
	}

	return isNegative ? !result : result;
}

bool arbitraryPrecisionArithmetic::operator<=(const arbitraryPrecisionArithmetic& other) const
{
	return *this < other || *this == other;
}

bool arbitraryPrecisionArithmetic::operator>(const arbitraryPrecisionArithmetic& other) const
{
	return !(*this <= other);
}

bool arbitraryPrecisionArithmetic::operator>=(const arbitraryPrecisionArithmetic& other) const
{
	return !(*this < other);
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator+(const arbitraryPrecisionArithmetic& other) const
{
	if (isNegative && !other.isNegative)
	{
		arbitraryPrecisionArithmetic temp = *this;
		temp.isNegative = false;
		return other - temp;
	}
	if (!isNegative && other.isNegative)
	{
		arbitraryPrecisionArithmetic temp = other;
		temp.isNegative = false;
		return *this - temp;
	}

	arbitraryPrecisionArithmetic result;
	result.digits.clear();
	result.isNegative = isNegative;

	long long carry = 0;
	size_t maxSize = std::max(digits.size(), other.digits.size());

	for (size_t i = 0; i < maxSize || carry; ++i)
	{
		long long sum = carry;
		if (i < digits.size())
			sum += digits[i];
		if (i < other.digits.size())
			sum += other.digits[i];

		result.digits.push_back(sum % BASE);
		carry = sum / BASE;
	}

	result.removeLeadingZeros();
	return result;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator-(const arbitraryPrecisionArithmetic& other) const
{
	if (isNegative && !other.isNegative)
	{
		arbitraryPrecisionArithmetic temp = *this;
		temp.isNegative = false;
		arbitraryPrecisionArithmetic result = temp + other;
		result.isNegative = true;
		return result;
	}
	if (!isNegative && other.isNegative)
	{
		arbitraryPrecisionArithmetic temp = other;
		temp.isNegative = false;
		return *this + temp;
	}

	arbitraryPrecisionArithmetic a = *this, b = other;
	a.isNegative = false;
	b.isNegative = false;

	bool resultNegative = false;
	if (a < b)
	{
		std::swap(a, b);
		resultNegative = !isNegative;
	}
	else
	{
		resultNegative = isNegative;
	}

	arbitraryPrecisionArithmetic result;
	result.digits.clear();
	result.isNegative = resultNegative;

	long long borrow = 0;
	for (size_t i = 0; i < a.digits.size(); ++i)
	{
		long long diff = a.digits[i] - borrow;
		if (i < b.digits.size())
			diff -= b.digits[i];

		if (diff < 0)
		{
			diff += BASE;
			borrow = 1;
		}
		else
			borrow = 0;

		result.digits.push_back(diff);
	}

	result.removeLeadingZeros();
	return result;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator*(const arbitraryPrecisionArithmetic& other) const
{
	arbitraryPrecisionArithmetic result;
	result.digits.resize(digits.size() + other.digits.size(), 0);
	result.isNegative = isNegative != other.isNegative;

	for (size_t i = 0; i < digits.size(); ++i)
	{
		long long carry = 0;
		for (size_t j = 0; j < other.digits.size() || carry; ++j)
		{
			long long product = result.digits[i + j] + carry +
				static_cast<long long>(digits[i]) * (j < other.digits.size() ? other.digits[j] : 0);
			result.digits[i + j] = product % BASE;
			carry = product / BASE;
		}
	}

	result.removeLeadingZeros();
	return result;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator/(const arbitraryPrecisionArithmetic& other) const
{
	if (other == arbitraryPrecisionArithmetic("0"))
		throw std::invalid_argument("Division by zero");

	arbitraryPrecisionArithmetic a = *this, b = other;
	bool resultNegative = isNegative != other.isNegative;
	a.isNegative = false;
	b.isNegative = false;

	if (a < b)
		return arbitraryPrecisionArithmetic("0");

	std::string aStr = a.toString();
	std::string bStr = b.toString();
	std::string result;
	arbitraryPrecisionArithmetic current("0");

	for (size_t i = 0; i < aStr.size(); ++i)
	{
		current = current * arbitraryPrecisionArithmetic("10") + arbitraryPrecisionArithmetic(std::string(1, aStr[i]));

		int count = 0;
		while (current >= b)
		{
			current = current - b;
			++count;
		}
		result += std::to_string(count);
	}

	arbitraryPrecisionArithmetic finalResult(result.empty() ? "0" : result);
	finalResult.isNegative = resultNegative && finalResult != arbitraryPrecisionArithmetic("0");
	return finalResult;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator%(const arbitraryPrecisionArithmetic& other) const
{
	if (other == arbitraryPrecisionArithmetic("0"))
		throw std::invalid_argument("Modulo by zero");

	arbitraryPrecisionArithmetic a = *this, b = other;
	bool resultNegative = isNegative;
	a.isNegative = false;
	b.isNegative = false;

	if (a < b)
	{
		arbitraryPrecisionArithmetic result = *this;
		return result;
	}

	std::string aStr = a.toString();
	arbitraryPrecisionArithmetic current("0");

	for (size_t i = 0; i < aStr.size(); ++i)
	{
		current = current * arbitraryPrecisionArithmetic("10") + arbitraryPrecisionArithmetic(std::string(1, aStr[i]));
		while (current >= b)
			current = current - b;
	}

	current.isNegative = resultNegative && current != arbitraryPrecisionArithmetic("0");
	return current;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator^(const arbitraryPrecisionArithmetic& other) const
{
	if (other.isNegative)
		throw std::invalid_argument("Negative exponent not supported");

	arbitraryPrecisionArithmetic result("1");
	arbitraryPrecisionArithmetic base = *this;
	arbitraryPrecisionArithmetic exponent = other;

	while (exponent > arbitraryPrecisionArithmetic("0"))
	{
		if ((exponent.digits[0] % 2) == 1)
			result = result * base;
		base = base * base;
		exponent = exponent / arbitraryPrecisionArithmetic("2");
	}
	return result;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator<<(const arbitraryPrecisionArithmetic& other) const
{
	return *this * (arbitraryPrecisionArithmetic("2") ^ other);
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator>>(const arbitraryPrecisionArithmetic& other) const
{
	return *this / (arbitraryPrecisionArithmetic("2") ^ other);
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator&(const arbitraryPrecisionArithmetic& other) const
{
	std::string aStr = this->toString();
	std::string bStr = other.toString();

	arbitraryPrecisionArithmetic result;
	result.digits.clear();
	size_t maxSize = std::max(digits.size(), other.digits.size());

	for (size_t i = 0; i < maxSize; ++i)
	{
		long digit1 = (i < digits.size()) ? digits[i] : 0;
		long digit2 = (i < other.digits.size()) ? other.digits[i] : 0;
		result.digits.push_back(digit1 & digit2);
	}

	result.removeLeadingZeros();
	return result;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator|(const arbitraryPrecisionArithmetic& other) const
{
	arbitraryPrecisionArithmetic result;
	result.digits.clear();
	size_t maxSize = std::max(digits.size(), other.digits.size());

	for (size_t i = 0; i < maxSize; ++i)
	{
		long digit1 = (i < digits.size()) ? digits[i] : 0;
		long digit2 = (i < other.digits.size()) ? other.digits[i] : 0;
		result.digits.push_back(digit1 | digit2);
	}

	result.removeLeadingZeros();
	return result;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator~() const
{
	arbitraryPrecisionArithmetic result = *this;
	result.isNegative = !result.isNegative;
	result = result - arbitraryPrecisionArithmetic("1");
	return result;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator-() const
{
	arbitraryPrecisionArithmetic result = *this;
	if (result != arbitraryPrecisionArithmetic("0"))
		result.isNegative = !result.isNegative;
	return result;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator++() const
{
	return *this + arbitraryPrecisionArithmetic("1");
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator--() const
{
	return *this - arbitraryPrecisionArithmetic("1");
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator+=(const arbitraryPrecisionArithmetic& other)
{
	*this = *this + other;
	return *this;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator-=(const arbitraryPrecisionArithmetic& other)
{
	*this = *this - other;
	return *this;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator*=(const arbitraryPrecisionArithmetic& other)
{
	*this = *this * other;
	return *this;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator/=(const arbitraryPrecisionArithmetic& other)
{
	*this = *this / other;
	return *this;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator%=(const arbitraryPrecisionArithmetic& other)
{
	*this = *this % other;
	return *this;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator^=(const arbitraryPrecisionArithmetic& other)
{
	*this = *this ^ other;
	return *this;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator<<=(const arbitraryPrecisionArithmetic& other)
{
	*this = *this << other;
	return *this;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator>>=(const arbitraryPrecisionArithmetic& other)
{
	*this = *this >> other;
	return *this;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator&=(const arbitraryPrecisionArithmetic& other)
{
	*this = *this & other;
	return *this;
}

arbitraryPrecisionArithmetic arbitraryPrecisionArithmetic::operator|=(const arbitraryPrecisionArithmetic& other)
{
	*this = *this | other;
	return *this;
}
