
class Solution {
public:
    bool detectCapitalUse(string word) {
        int n = word.size();

        int upper = 0;
        int lower = 0;

        for(char ch : word) {
            if(ch >= 65 && ch <= 90) {
                upper++;
            }
            else {
                lower++;
            }
        }

        // All uppercase
        if(upper == n) return true;

        // All lowercase
        if(lower == n) return true;

        // First uppercase, remaining lowercase
        if(word[0] >= 65 && word[0] <= 90 && lower == n-1) {
            return true;
        }

        return false;
    }
};
