class Solution {
public:
    bool canPlaceFlowers(vector<int>& flowerbed, int n) {
        if(n == 0) return true;

        int count = n;
        for(int i = 0; i<flowerbed.size() ; i++){
            if(flowerbed[i] == 0){
                // Check if left and right plots are empty or out of bounds
                bool leftEmpty = (i == 0) || (flowerbed[i-1] == 0);
                bool rightEmpty = (i == flowerbed.size() - 1) || (flowerbed[i+1] == 0);
                
                if (leftEmpty && rightEmpty) {
                    flowerbed[i] = 1; // Plant the flower
                    n--;
                }
            }
        }
        
        return n <= 0;
    }
};