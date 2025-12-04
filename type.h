#pragma once


// typedef int

typedef char int8; // int8, aka char
typedef short int16; // int16, aka short
typedef int int32; // int32, aka int
typedef long long int64; // int64, aka long long


// typedef unsigned int

typedef unsigned char uint8; // uint8, aka unsigned char
typedef unsigned short uint16; // uint16, aka unsigned short
typedef unsigned int uint32; // uint32, aka unsigned int
typedef unsigned long long uint64; // uint64, aka unsigned long long


// mask

const uint64 MASK32 = 0xFFFFFFFFULL;
const uint32 MASK16 = 0xFFFFi32;
const uint16 MASK8 = 0xFFi16;


// max, min, abs

template <typename T>
constexpr T max(T a, T b) { return a > b ? a : b; }

template <typename T>
constexpr T min(T a, T b) { return a < b ? a : b; }

template <typename T>
constexpr T abs(T a) { return a > 0 ? a : -a; }


// base

const uint64 BASE = 1'000'000'000'000'000'000ULL;
const uint64 BASE_DIGITS = 19;

// sign

const bool POSITIVE = true;
const bool NEGATIVE = false;