
class Solution {
public:
    string maskPII(string s) {

        // CASE 1: EMAIL
        if(s.find('@') != string::npos) {

            transform(s.begin(), s.end(), s.begin(), ::tolower);

            int at = s.find('@');

            string ans = "";

            ans += s[0];
            ans += "*****";
            ans += s.substr(at - 1);

            return ans;
        }

        // CASE 2: PHONE NUMBER
        string digits = "";

        for(char ch : s) {
            if(isdigit(ch)) {
                digits += ch;
            }
        }

        int country = digits.size() - 10;

        string ans = "";

        if(country > 0) {
            ans += "+";
            ans += string(country, '*');
            ans += "-";
        }

        ans += "***-***-";
        ans += digits.substr(digits.size() - 4);

        return ans;
    }
};
