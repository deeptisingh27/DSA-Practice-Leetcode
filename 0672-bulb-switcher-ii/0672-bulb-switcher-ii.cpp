class Solution {
public:
    int flipLights(int n, int presses) {
        // 0 presses means all bulbs stay in their initial "on" state
        if (presses == 0) return 1;

        // n == 1: 2 states ([on], [off])
        if (n == 1) return 2;
        
        // n == 2: 
        // presses = 1 : 3 states ([off,off], [on,off], [off,on])
        // presses >= 2 : all 4 states are reachable
        if (n == 2) return (presses == 1) ? 3 : 4;
        
        // n >= 3:
        if (presses == 1) return 4;
        if (presses == 2) return 7;
        return 8; //pressees >= 3
    }
};