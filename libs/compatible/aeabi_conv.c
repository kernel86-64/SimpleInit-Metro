#include <stdint.h>

double __aeabi_ul2d(uint64_t a) {
    if (a == 0) {
        return 0.0;
    }
    int shift = __builtin_clzll(a);
    int exp = 63 - shift;
    uint64_t mant;
    if (exp <= 52) {
        mant = a << (52 - exp);
    } else {
        int rshift = exp - 52;
        uint64_t round_bit = 1ULL << (rshift - 1);
        uint64_t sticky = (a & (round_bit - 1)) != 0;
        mant = a >> rshift;
        if ((a & round_bit) && (sticky || (mant & 1))) {
            mant++;
            if (mant == (1ULL << 53)) {
                mant >>= 1;
                exp++;
            }
        }
    }
    union {
        uint64_t u;
        double d;
    } res;
    res.u = ((uint64_t)(exp + 1023) << 52) | (mant & ((1ULL << 52) - 1));
    return res.d;
}

double __aeabi_l2d(int64_t a) {
    if (a == 0) {
        return 0.0;
    }
    uint64_t sign = 0;
    uint64_t ua;
    if (a < 0) {
        sign = 1ULL << 63;
        ua = (uint64_t)(-(a + 1)) + 1ULL;
    } else {
        ua = (uint64_t)a;
    }
    union {
        uint64_t u;
        double d;
    } res;
    res.d = __aeabi_ul2d(ua);
    res.u |= sign;
    return res.d;
}

int64_t __aeabi_d2lz(double a) {
    union {
        double d;
        uint64_t u;
    } in;
    in.d = a;
    int sign = (int)(in.u >> 63);
    int exp = (int)((in.u >> 52) & 0x7FF) - 1023;
    uint64_t mant = (in.u & ((1ULL << 52) - 1)) | (1ULL << 52);

    if (exp < 0) {
        return 0;
    }
    if (exp >= 63) {
        return sign ? INT64_MIN : INT64_MAX;
    }
    uint64_t val = (exp >= 52) ? (mant << (exp - 52)) : (mant >> (52 - exp));
    return sign ? -(int64_t)val : (int64_t)val;
}

int64_t __aeabi_f2lz(float a) {
    union {
        float f;
        uint32_t u;
    } in;
    in.f = a;
    int sign = (int)(in.u >> 31);
    int exp = (int)((in.u >> 23) & 0xFF) - 127;
    uint64_t mant = (uint64_t)((in.u & ((1U << 23) - 1)) | (1U << 23));

    if (exp < 0) {
        return 0;
    }
    if (exp >= 63) {
        return sign ? INT64_MIN : INT64_MAX;
    }
    uint64_t val = (exp >= 23) ? (mant << (exp - 23)) : (mant >> (23 - exp));
    return sign ? -(int64_t)val : (int64_t)val;
}
