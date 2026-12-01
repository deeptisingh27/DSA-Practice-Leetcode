class Solution {
public:
    long long lcm(long long x, long long y) {
        return (x / gcd(x, y)) * y;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long A = a, B = b, C = c;
        
        // Precompute pairwise and triple LCMs
        long long ab = lcm(A, B);
        long long bc = lcm(B, C);
        long long ac = lcm(A, C);
        long long abc = lcm(ab, C);
        
        long long low = 1;
        long long high = 2000000000LL; // 2 * 10^9 per problem constraints
        
        while (low < high) {
            long long mid = low + (high - low) / 2;
            
            // Principle of Inclusion-Exclusion
            long long count = (mid / A) + (mid / B) + (mid / C)
                            - (mid / ab) - (mid / bc) - (mid / ac)
                            + (mid / abc);
            
            if (count < n) {
                low = mid + 1;
            } else {
                high = mid; // mid could be the answer, keep it in search space
            }
        }
        
        return static_cast<int>(low);
    }
};