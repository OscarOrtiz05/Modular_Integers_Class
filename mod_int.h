// Created by oscal on 10/9/2025.


#ifndef MOD_INT_MOD_INT_H
#define MOD_INT_MOD_INT_H

#include <type_traits>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <utility>

template<typename T = uint16_t, typename = std::enable_if_t<
    std::disjunction_v<
        std::is_same<T, uint8_t>,
        std::is_same<T, uint16_t>,
        std::is_same<T, uint32_t>,
        std::is_same<T, uint64_t>
    >
>>
class mod_int {
    T value; //value of the integer
    T modulo; //modulo

    inline static T global_modulo = 4; //default modulo, can be changed

    //Private methods
    static constexpr bool is_power_of_two(T m) noexcept {
        return m && (m & m - 1) == 0;
    }

public:

    // --------- CONSTRUCTOR ---------
    //explicit construction, takes default parameters of 0 and global_modulo
    constexpr explicit mod_int(T v = 0, T m = global_modulo)
           : value(m == 0 ? throw std::invalid_argument("Modulo mustn't be 0") : v % m),
             modulo(m) {}

    // --------- STATIC CONFIGURATION METHOD ---------
    //Sets the value of the global modulo
    constexpr static void set_global_modulo(const T m){
        //Throws an error if the modulo is 0
        if (m == 0) throw std::invalid_argument("mod_int: modulo must be positive");

        //Sets the values of the modulo
        global_modulo = m;
    }

    //Gets global modulo
    [[nodiscard]] static constexpr T get_global_modulo() noexcept { return global_modulo; }

    // --------- GETTERS ---------
    //[[nodiscard]] to avoid useless declarations
    [[nodiscard]] constexpr T get_value() const noexcept{ return value; }
    [[nodiscard]] constexpr T get_modulo() const noexcept{ return modulo; }
    [[nodiscard]] constexpr explicit operator T() const  noexcept{ return value; }

    // --------- INVERSES ---------
    // [[nodiscard]] to prevent from them being misused
    [[nodiscard]] constexpr mod_int additive_inverse() const noexcept
    { return mod_int(value == 0 ? 0 : modulo - value, modulo); } //additive inverse
    [[nodiscard]] mod_int multiplicative_inverse() const {
        T a = value, b = modulo;
        int64_t u = 1, v = 0;  // use 64-bit signed to avoid narrowing/overflow issues

        while (b != 0) {
            const T q = a / b;
            a -= q * b;
            std::swap(a, b);

            u -= static_cast<int64_t>(q) * v;
            std::swap(u, v);
        }

        if (a != 1) throw std::runtime_error("No multiplicative inverse exists (not coprime)");

        if (u < 0) u += modulo;
        return mod_int(static_cast<T>(u), modulo);
    }

    // --------- COMPARISON OPERATORS ---------
    constexpr bool operator==(const mod_int& other) const noexcept { //equals operator
        //First compares modulos
        if (modulo != other.modulo) return false;

        //Compares values
        return value == other.value;
    }
    constexpr bool operator!=(const mod_int& other) const noexcept { //not equals operator
        //Returns the negation of an equality comparison
        return !(*this == other);
    }

    // --------- ARITHMETIC OPERATORS ---------
    constexpr mod_int operator+(const mod_int& other) const { //addition operator
        //Modulos must match to add objects
        if (modulo != other.modulo) throw std::runtime_error("Modulo mismatch");

        //Adds values and adjusts the sum to stay in range
        return mod_int((value+other.value) % modulo, modulo);
    }
    constexpr mod_int operator-(const mod_int& other) const { //subtraction operator
        //Modulos must match to subtract objects
        if (modulo != other.modulo) throw std::runtime_error("Modulo mismatch");

        //Adds the additive inverse of the subtrahend
        return *this + other.additive_inverse();
    }
    constexpr mod_int operator*(const mod_int& other) const { //multiplication operator
        //Modulos must match to multiply objects
        if (modulo != other.modulo) throw std::runtime_error("Modulo mismatch");

        //Multiplies the values and adjusts the product to stay in range
        return mod_int(static_cast<T>((value*other.value) % modulo), modulo);
    }
    mod_int operator/(const mod_int& other) const { //division operator
        //Modulos must match to divide objects
        if (modulo != other.modulo) throw std::runtime_error("Modulo mismatch");

        //Multiplies by the multiplicative inverse of the divisor
        return *this * other.multiplicative_inverse();
    }
    constexpr mod_int operator+() const noexcept { return *this; } //Unary + operator
    constexpr mod_int operator-() const noexcept { return additive_inverse(); } //Unary - operator

    //---------COMPOUND ASSIGNMENT OPERATORS---------
    constexpr mod_int& operator+=(const mod_int& other) { return *this = *this + other; }
    constexpr mod_int& operator-=(const mod_int& other) { return *this = *this - other; }
    constexpr mod_int& operator*=(const mod_int& other) { return *this = *this * other; }
    mod_int& operator/=(const mod_int& other) { return *this = *this / other; }

    //---------RIGHT HAND SIDE INTEGER---------
    constexpr mod_int operator+( const T& rhs ) const { return *this + mod_int(rhs,this->modulo); }
    constexpr mod_int operator-( const T& rhs ) const { return *this - mod_int(rhs,this->modulo); }
    constexpr mod_int operator*( const T& rhs ) const { return *this * mod_int(rhs,this->modulo); }
    mod_int operator/( const T& rhs ) const { return *this / mod_int(rhs,this->modulo); }

    //---------LEFT HAND SIDE INTEGER---------
    constexpr friend mod_int operator+( const T lhs, const mod_int& rhs )
    { return mod_int(lhs,rhs.modulo) + rhs; }
    constexpr friend mod_int operator-( const T lhs, const mod_int& rhs )
    { return mod_int(lhs,rhs.modulo) - rhs; }
    constexpr friend mod_int operator*( const T lhs, const mod_int& rhs )
    { return mod_int(lhs,rhs.modulo) * rhs; }
    friend mod_int operator/( const T lhs, const mod_int& rhs ) { return mod_int(lhs,rhs.modulo) / rhs; }

    //---------ASSIGNMENT OPERATOR MIXED---------
    constexpr mod_int& operator=(const T& v) noexcept { value = v % modulo; return *this; }

    //---------COMPOUND ASSIGNMENT OPERATORS MIXED---------
    constexpr mod_int& operator+=( const T& rhs ) { return *this = *this + rhs; }
    constexpr mod_int& operator-=(const T& rhs ) { return *this = *this - rhs; }
    constexpr mod_int& operator*=(const T& rhs ) { return *this = *this * rhs; }
    mod_int& operator/=(const T& rhs ) { return *this = *this / rhs; }

    // --------- INCREMENT/DECREMENT ---------
    constexpr mod_int& operator++() noexcept { //Prefix
        //adds one to value (keeping it in range) and returns the object
        value = (value+1) % modulo;
        return *this;
    }
    constexpr mod_int operator++(int) noexcept { //Postfix
        //Adds one to the value (keeping it range) returning the previous version
        const mod_int temp = *this;
        ++(*this);
        return temp;
    }
    constexpr mod_int& operator--() noexcept { //Prefix
        //subtracts one to value (keeping it in range) and returns the object
        value = value == 0 ? modulo - 1 : value - 1;
        return *this;
    }
    constexpr mod_int operator--(int) noexcept { //Postfix
        //Subtracts one to the value (keeping it in range) returning the previous version
        const mod_int temp = *this;
        --(*this);
        return temp;
    }

    //---------BITWISE BINARY OPERATORS---------
    constexpr mod_int operator&(const mod_int& other) const {
        if (modulo != other.modulo) throw std::runtime_error("Modulo mismatch");
        if (!is_power_of_two(modulo)) throw std::runtime_error("Bitwise operations only valid for mod 2^k");

        return mod_int(value & other.value, modulo);
    }
    constexpr mod_int operator|(const mod_int& other) const {
        if (modulo != other.modulo) throw std::runtime_error("Modulo mismatch");
        if (!is_power_of_two(modulo)) throw std::runtime_error("Bitwise operations only valid for mod 2^k");

        return mod_int(value | other.value, modulo);
    }
    constexpr mod_int operator^(const mod_int& other) const {
        if (modulo != other.modulo) throw std::runtime_error("Modulo mismatch");
        if (!is_power_of_two(modulo)) throw std::runtime_error("Bitwise operations only valid for mod 2^k");

        return mod_int(value ^ other.value, modulo);
    }
    constexpr mod_int operator~() const {
        if (!is_power_of_two(modulo)) throw std::runtime_error("Bitwise operations only valid for mod 2^k");

        //And with modulo - 1 to bit mask the extra bits
        return mod_int(~value & modulo - 1, modulo);
    }
    constexpr mod_int operator>>(T shift) const {
        if (!is_power_of_two(modulo)) throw std::runtime_error("Bitwise operations only valid for mod 2^k");

        return mod_int(value >> shift, modulo);
    }
    constexpr mod_int operator<<(T shift) const {
        if (!is_power_of_two(modulo)) throw std::runtime_error("Bitwise operations only valid for mod 2^k");

        //And with modulo - 1 to bit mask extra bits
        return mod_int(value << shift & modulo - 1 , modulo);
    }

    //---------COMPOUND BITWISE ASSIGNMENT---------
    constexpr mod_int& operator&=(const mod_int& other) { return *this = *this & other; }
    constexpr mod_int& operator|=(const mod_int& other) { return *this = *this | other; }
    constexpr mod_int& operator^=(const mod_int& other) { return *this = *this ^ other; }
    constexpr mod_int& operator>>=(T shift) { return *this = this >> shift; }
    constexpr mod_int& operator<<=(T shift) { return *this = *this << shift; }

    //---------UTILITIES---------
    //Greatest common divisor and least common multiple
    [[nodiscard]] constexpr static T gcd(T a, T b) noexcept {
        while (b != 0) {
            T temp = b;
            b = a % b;
            a = temp;
        }

        return a;
    }
    [[nodiscard]] constexpr static T lcm(T a, T b) noexcept {
        return a * b / gcd(a, b);
    }

    //Combination
    [[nodiscard]] static mod_int nCr(const T& n, const T& r) {
        if (r>n) return 0;

        mod_int num(1), den(1);
        for (T i = 0; i < r; ++i) {
            num *= n - i;
            den *= i + 1;
        }

        return num / den;
    }

    //Exponentiation
    [[nodiscard]] constexpr mod_int pow(T exp) const noexcept {
        mod_int base = *this;
        mod_int result(1, modulo);
        while (exp > 0) {
            if (exp & 1) result *= base;
            base *= base;
            exp >>= 1;
        }
        return result;
    }

    //Simple methods to check if 0 or 1
    [[nodiscard]] constexpr bool is_zero() const noexcept {return value == 0;}
    [[nodiscard]] constexpr bool is_one() const noexcept {return value == 1;}

    //Determines if value is coprime to modulo
    [[nodiscard]] constexpr bool is_coprime() const noexcept { return gcd(value, modulo) == 1; }

    // --------- STREAM OPERATORS ---------
    //Overloads stream operators to display values and receive values
    friend std::ostream& operator<<(std::ostream& os, const mod_int& m) {
        os << m.value << " (mod " << m.modulo << ")";
        return os;
    }
    friend std::istream& operator>>(std::istream& is, mod_int& n) {
        T val;
        if (!(is >> val)) {
            is.setstate(std::ios::failbit);
            return is;
        }

        // Always use default_mod if no second number is explicitly provided
        n = mod_int(val, global_modulo);
        return is;
    }

};

#endif //MOD_INT_MOD_INT_H