#pragma once

#include <algorithm>
#include <cmath>
#include <csetjmp>
#include <cstdlib>
#include <iostream>
#include <random>
#include <stack>
#include <string>
#include <vector>

using number = double;
using str = std::string;

static int _basic_line = 0;
static bool _trace = false;

#define BL(n) _basic_line = n

static std::jmp_buf _error_jump;
static int _error_label = 0;
static int _err_code = 0;
static int _err_line = 0;

#define ON_ERROR_GOTO(n)      \
    do {                      \
        _error_label = n;     \
        if (setjmp(_error_jump) != 0) goto L##n; \
    } while (0)

#define ON_ERROR_OFF _error_label = 0
#define ERR _err_code
#define ERL _err_line

#define BASIC_ERROR(code)                                          \
    do {                                                           \
        _err_code = code;                                          \
        _err_line = _basic_line;                                   \
        if (_error_label) longjmp(_error_jump, 1);                \
        std::cerr << "?ERROR " << code << " IN LINE " << _err_line << std::endl; \
        std::exit(1);                                              \
    } while (0)

#define ERR_DIVISION_BY_ZERO 11
#define ERR_OVERFLOW 6
#define ERR_OUT_OF_DATA 4
#define ERR_ILLEGAL_QUANTITY 5
#define ERR_TYPE_MISMATCH 13

enum class _ReturnAddr : int {};
static std::stack<_ReturnAddr> _gosub_stack;

#define LET
#define PRINT std::cout <<
#define PRINTLN std::cout << std::endl
#define INPUT(var)           \
    do {                     \
        std::cout << "? ";   \
        std::cin >> var;     \
    } while (0)

#define INPUTS(var)                       \
    do {                                  \
        std::cout << "? ";                \
        std::getline(std::cin >> std::ws, var); \
    } while (0)

#define GOTO(n) goto L##n
#define IF(cond) if (cond)
#define THEN {
#define ELSE } else {
#define ENDIF }
#define FOR(v, a, b) for (v = a; v <= b; v++)
#define FORSTEP(v, a, b, s) for (v = a; (s > 0) ? (v <= b) : (v >= b); v += s)
#define NEXT }
#define DIM(name, size) std::vector<number> name((size) + 1, 0)
#define DIMS(name, size) std::vector<str> name((size) + 1, "")
#define REM(...)
#define END return 0
#define STOP                                                         \
    do {                                                             \
        std::cerr << "BREAK IN LINE " << _basic_line << std::endl; \
        return 0;                                                    \
    } while (0)

#define TRON _trace = true
#define TROFF _trace = false

#define AND &&
#define OR ||
#define NOT !

#define NL std::endl
#define COMMA << "\t" <<
#define SEMI <<

inline number safe_div(number a, number b) {
    if (b == 0) {
        BASIC_ERROR(ERR_DIVISION_BY_ZERO);
    }
    return a / b;
}

#define ABS(x) std::abs(x)
#define INT(x) std::floor(x)
#define SQR(x) std::sqrt(x)
#define SIN(x) std::sin(x)
#define COS(x) std::cos(x)
#define TAN(x) std::tan(x)
#define ATN(x) std::atan(x)
#define LOG(x) std::log(x)
#define EXP(x) std::exp(x)
#define SGN(x) (((x) > 0) - ((x) < 0))
#define RND() ((number)std::rand() / RAND_MAX)

#define LEN(s) (int)(s).length()
#define LEFT(s, n) (s).substr(0, n)
#define RIGHT(s, n) (s).substr((s).length() - (n))
#define MID(s, i, n) (s).substr((i)-1, n)
#define CHR(n) str(1, (char)(n))
#define ASC(s) (int)(unsigned char)(s)[0]
#define STRS(n) std::to_string(n)
#define VAL(s) std::stod(s)
#define TAB(n) str(n, ' ')
#define SPC(n) str(n, ' ')
#define INSTR(h, n) (int)((h).find(n) + 1)
#define UCASE(s) [] (str _s) { std::transform(_s.begin(), _s.end(), _s.begin(), ::toupper); return _s; }(s)
#define LCASE(s) [] (str _s) { std::transform(_s.begin(), _s.end(), _s.begin(), ::tolower); return _s; }(s)

struct _DataItem {
    enum Type { NUM, STR } type;
    number n;
    str s;
};

static std::vector<_DataItem> _data_store;
static int _data_pointer = 0;

inline void _data_add(number n) {
    _data_store.push_back({_DataItem::NUM, n, ""});
}

inline void _data_add(const str& s) {
    _data_store.push_back({_DataItem::STR, 0, s});
}

inline number _read_number() {
    if (_data_pointer >= (int)_data_store.size()) {
        BASIC_ERROR(ERR_OUT_OF_DATA);
    }
    auto item = _data_store[_data_pointer++];
    if (item.type != _DataItem::NUM) {
        BASIC_ERROR(ERR_TYPE_MISMATCH);
    }
    return item.n;
}

inline str _read_string() {
    if (_data_pointer >= (int)_data_store.size()) {
        BASIC_ERROR(ERR_OUT_OF_DATA);
    }
    auto item = _data_store[_data_pointer++];
    if (item.type != _DataItem::STR) {
        BASIC_ERROR(ERR_TYPE_MISMATCH);
    }
    return item.s;
}

#define READ(var) var = _read_number()
#define READS(var) var = _read_string()
#define RESTORE _data_pointer = 0
#define DATA_NUM(n) _data_add(n)
#define DATA_STR(s) _data_add(s)
