static long long gcd_ll(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

static long long lcm_ll(long long a, long long b) {
    return (a / gcd_ll(a, b)) * b;
}

int nthUglyNumber(int n, int a, int b, int c) {
    long long ab = lcm_ll(a, b);
    long long ac = lcm_ll(a, c);
    long long bc = lcm_ll(b, c);
    long long abc = lcm_ll(ab, c);

    long long low = 1, high = 2000000000LL;

    while (low < high) {
        long long mid = low + (high - low) / 2;
        long long cnt = (mid / a) + (mid / b) + (mid / c)
                      - (mid / ab) - (mid / ac) - (mid / bc)
                      + (mid / abc);

        if (cnt >= n) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }

    return (int)low;
}