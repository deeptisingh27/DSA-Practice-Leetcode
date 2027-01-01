// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        //Linear Search TC = O(n) : gives TLE
        /*
        for(int i = 1; i<=n ; i++){
            if(isBadVersion(i)) return i;
        }
        return 0;
        */

        //Binary Search TC = O(log n)
        int left = 1;
        int right = n;
        
        while (left < right){
            int mid = left + (right - left) / 2;
            
            if(isBadVersion(mid)){
                // mid is bad, so the first bad version is at mid or earlier
                right = mid;
            } 
            else{
                // mid is good, so the first bad version must be after mid
                left = mid + 1;
            }
        }
        
        // When left == right, we've converged on the first bad version
        return left;
    }
};