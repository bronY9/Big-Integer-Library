#include "number.h"
#include <cstdint>
#include <ostream>

const int kMod = 0xFF;

bool LastBit(const int2025_t &n, int indx) {
    return (n.bytes[indx] >> 7) & 1;
}

void ChangeSign(int2025_t &num){
    int2025_t single_elem = {};
    single_elem.bytes[0] = 1;
    for (int i = 0; i < kInt2025Bytes; i++){
        num.bytes[i] = num.bytes[i] ^ kMod;
    }
    num = num + single_elem;
}

void MultiplicationBy2(int2025_t &num) {
    bool last = 0, first;
    for (int i = 0; i < kInt2025Bytes; i++){
        first = (num.bytes[i] >> 7) & 1;
        num.bytes[i] = (num.bytes[i] << 1) | (last & 1);
        last = first;
    }
}

void ChangeIfNegative(int2025_t &a, bool &fl){
    if (LastBit(a, kInt2025Bytes - 1)) {
        fl ^= 1;
        ChangeSign(a);
    }
}

int2025_t from_int(int32_t i) {
    int ind_num = 0;
    int2025_t num = {};
    bool is_neg = i < 0;
    uint64_t n = (i < 0) ? -(uint64_t)i : (uint64_t)i;
    while (n > 0){
        num.bytes[ind_num++] = (n & kMod);
        n >>= 8;
    }
    if (is_neg) {
        ChangeSign(num);
    }
    return int2025_t(num);
}

int2025_t from_string(const char* buff) {
    int i = 0;
    bool fl = false;
    if (buff[i] == '-'){
        fl = 1;
        i++;
    }
    if (buff[i] == '+') {
        i++;
    }
    const int num_up_to_eleven = 11;
    int2025_t numbers[num_up_to_eleven] = {};
    for (int i = 0; i <= 10; i++) {
        numbers[i] = from_int(i);
    }
    int2025_t res = {};
    while (buff[i] != '\0') {
        res = res * numbers[10];
        res = res + numbers[buff[i] - '0'];
        i++;
    }
    if (fl) {
        ChangeSign(res);
    }
    return int2025_t(res);
}

int2025_t operator+(const int2025_t& lhs, const int2025_t& rhs) {
    uint16_t sum = 0, over = 0;
    uint16_t a, b;
    int2025_t res = {};
    for (int i = 0; i < kInt2025Bytes; i++){
        sum = lhs.bytes[i] + rhs.bytes[i] + over;
        res.bytes[i] = sum & kMod;
        over = sum >> 8;
    }
    return int2025_t(res);
}

int2025_t operator-(const int2025_t& lhs, const int2025_t& rhs) {
    int2025_t a = lhs;
    int2025_t b = rhs;
    ChangeSign(b);
    return int2025_t(a + b);
}

int2025_t operator*(const int2025_t& lhs, const int2025_t& rhs) {
    bool fl = 0;
    int2025_t a = lhs, b = rhs;
    ChangeIfNegative(a, fl);
    ChangeIfNegative(b, fl);
    uint32_t sum = 0, over = 0;
    int2025_t res = {};
    for (int i = 0; i < kInt2025Bytes; i++) {
        for (int j = 0; j < kInt2025Bytes - i; j++) {
            sum = a.bytes[i] * b.bytes[j] + res.bytes[i + j] + over;
            res.bytes[i + j] = sum & kMod;
            over = sum >> 8;
        }
    }
    if (fl) {
        ChangeSign(res);
    }
    return int2025_t(res);
}

bool operator>(const int2025_t& lhs, const int2025_t& rhs) {
    for (int i = kInt2025Bytes - 1; i >= 0; i--) {
        if (lhs.bytes[i] > rhs.bytes[i]) {
            return true;
        }
        if (lhs.bytes[i] < rhs.bytes[i]) {
            return false;
        }
    }
    return false;
}

int2025_t operator/(const int2025_t& lhs, const int2025_t& rhs) {
    bool fl = 0;
    int2025_t a = lhs, b = rhs;
    ChangeIfNegative(a, fl);
    ChangeIfNegative(b, fl);
    int2025_t carry = {}, res = {};
    if (b == carry) {
        return b;
    }
    for (int i = kInt2025Bytes * 8 - 1; i >= 0; i--) {
        bool bt = (a.bytes[i / 8] >> (i % 8)) & 1;
        MultiplicationBy2(carry);
        carry.bytes[0] |= bt;
        if (!(b > carry)) {
            carry = carry - b;
            res.bytes[i / 8] = res.bytes[i / 8] + (1 << (i % 8));
        }
    }
    if (fl) {
        ChangeSign(res);
    }
    return int2025_t(res);
}

bool operator==(const int2025_t& lhs, const int2025_t& rhs) {
    for (int i = 0; i < kInt2025Bytes; i++) {
        if (lhs.bytes[i] != rhs.bytes[i]) {
            return false;
        }
    }
    return true;
}

bool operator!=(const int2025_t& lhs, const int2025_t& rhs) {
    for (int i = 0; i < kInt2025Bytes; i++) {
        if (lhs.bytes[i] != rhs.bytes[i]) {
            return true;
        }
    }
    return false;
}

std::ostream& operator<<(std::ostream& stream, const int2025_t& value) {
    for (int i = 0; i < kInt2025Bytes; i++) {
        uint8_t byte = value.bytes[i];
        for (int i = 0; i < 8; i++) {
            stream << static_cast<bool> ((byte >> i) & 1);
        }
        stream << " ";
    }
    stream << std::endl;
    for (int i = kInt2025Bytes - 1; i >= 0; i--) {
        stream << static_cast<int> (value.bytes[i]) << " ";
    }

    return stream;
}