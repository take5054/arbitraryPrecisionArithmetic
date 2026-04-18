#pragma once

#include <string>
#include <vector>

struct arbitraryPrecisionArithmetic
{
public:
	arbitraryPrecisionArithmetic();
	arbitraryPrecisionArithmetic(const std::string& number);
	~arbitraryPrecisionArithmetic();

	// ----- äÓñ{ìIÇ»ëÄçÏ -----
	std::string toString() const;
	arbitraryPrecisionArithmetic pow(const arbitraryPrecisionArithmetic& exponent) const;
	arbitraryPrecisionArithmetic sqrt() const;
	arbitraryPrecisionArithmetic gcd(const arbitraryPrecisionArithmetic& other) const;
	arbitraryPrecisionArithmetic lcm(const arbitraryPrecisionArithmetic& other) const;
	arbitraryPrecisionArithmetic factorial() const;
	arbitraryPrecisionArithmetic fibonacci() const;
	arbitraryPrecisionArithmetic modInverse(const arbitraryPrecisionArithmetic& modulus) const;
	arbitraryPrecisionArithmetic modPow(const arbitraryPrecisionArithmetic& exponent, const arbitraryPrecisionArithmetic& modulus) const;
	arbitraryPrecisionArithmetic modSqrt(const arbitraryPrecisionArithmetic& modulus) const;
	arbitraryPrecisionArithmetic modExp(const arbitraryPrecisionArithmetic& exponent, const arbitraryPrecisionArithmetic& modulus) const;
	arbitraryPrecisionArithmetic numberOfDigits() const;
	arbitraryPrecisionArithmetic numberOfDigits(const arbitraryPrecisionArithmetic& base) const;

	// ----- ë„ì¸ââéZéq -----
	arbitraryPrecisionArithmetic& operator=(const arbitraryPrecisionArithmetic& other) = default;
	arbitraryPrecisionArithmetic& operator=(const std::string& str);
	arbitraryPrecisionArithmetic& operator=(int value);
	arbitraryPrecisionArithmetic& operator=(long long value);
	arbitraryPrecisionArithmetic& operator=(unsigned int value);
	arbitraryPrecisionArithmetic& operator=(unsigned long long value);

	// ----- î‰ärââéZéq -----
	bool operator==(const arbitraryPrecisionArithmetic& other) const;
	bool operator!=(const arbitraryPrecisionArithmetic& other) const;
	bool operator<(const arbitraryPrecisionArithmetic& other) const;
	bool operator<=(const arbitraryPrecisionArithmetic& other) const;
	bool operator>(const arbitraryPrecisionArithmetic& other) const;
	bool operator>=(const arbitraryPrecisionArithmetic& other) const;

	// ----- éZèpéZéq -----
	arbitraryPrecisionArithmetic operator+(const arbitraryPrecisionArithmetic& other) const;
	arbitraryPrecisionArithmetic operator-(const arbitraryPrecisionArithmetic& other) const;
	arbitraryPrecisionArithmetic operator*(const arbitraryPrecisionArithmetic& other) const;
	arbitraryPrecisionArithmetic operator/(const arbitraryPrecisionArithmetic& other) const;
	arbitraryPrecisionArithmetic operator%(const arbitraryPrecisionArithmetic& other) const;
	arbitraryPrecisionArithmetic operator^(const arbitraryPrecisionArithmetic& other) const;
	arbitraryPrecisionArithmetic operator~() const;
	arbitraryPrecisionArithmetic operator-() const;
	arbitraryPrecisionArithmetic operator++() const;
	arbitraryPrecisionArithmetic operator--() const;
	arbitraryPrecisionArithmetic operator+=(const arbitraryPrecisionArithmetic& other);
	arbitraryPrecisionArithmetic operator-=(const arbitraryPrecisionArithmetic& other);
	arbitraryPrecisionArithmetic operator*=(const arbitraryPrecisionArithmetic& other);
	arbitraryPrecisionArithmetic operator/=(const arbitraryPrecisionArithmetic& other);
	arbitraryPrecisionArithmetic operator%=(const arbitraryPrecisionArithmetic& other);
	arbitraryPrecisionArithmetic operator^=(const arbitraryPrecisionArithmetic& other);

	// ----- ÉrÉbÉgââéZéq -----
	arbitraryPrecisionArithmetic operator<<(const arbitraryPrecisionArithmetic& other) const;
	arbitraryPrecisionArithmetic operator>>(const arbitraryPrecisionArithmetic& other) const;
	arbitraryPrecisionArithmetic operator&(const arbitraryPrecisionArithmetic& other) const;
	arbitraryPrecisionArithmetic operator|(const arbitraryPrecisionArithmetic& other) const;
	arbitraryPrecisionArithmetic operator&=(const arbitraryPrecisionArithmetic& other);
	arbitraryPrecisionArithmetic operator|=(const arbitraryPrecisionArithmetic& other);
	arbitraryPrecisionArithmetic operator<<=(const arbitraryPrecisionArithmetic& other);
	arbitraryPrecisionArithmetic operator>>=(const arbitraryPrecisionArithmetic& other);

private:
	std::vector<long> digits;
	bool isNegative;

	constexpr static long BASE = 1000000000;
	constexpr static long BASE_DIGITS = 9;

	// ì‡ïîÉwÉãÉpÅ[ä÷êî
	void removeLeadingZeros();
};
