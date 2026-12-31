#include <cassert>
#include <string>
#include <vector>
using namespace std;

// TLE
class Solution {
public:
    bool possiblyEquals(const string str1, const string str2) {
        // compare one by one + dfs
        l1 = str1.size(); // length
        l2 = str2.size();
        int r1 = 0, r2 = 0; // residuals
        int s1 = 0, s2 = 0;
        int pool1 = 0, pool2 = 0;
        
        return dfs(str1, str2, s1, s2, pool1, pool2);
    }

private:
    int l1, l2;

    inline bool is_digit(char c) {
        return c >= '0' && c <= '9';
    }

    bool dfs(const string& str1, const string& str2,
            int s1, int s2, int pool1, int pool2) {
        
        // cout << "s1: " << s1 << " s2: " << s2 << " pool1: " << pool1 << " pool2: " << pool2 << "\n";
        if (pool1 != 0 && pool2 != 0) {
            int tmp = min(pool1, pool2);
            pool1 -= tmp;
            pool2 -= tmp;
        }

        // if s1 == l1 => e1 = s1 = l1
        int e1 = s1, e2 = s2;
        while (e1 < l1 && is_digit(str1[e1])) {++e1;}
        while (e2 < l2 && is_digit(str2[e2])) {++e2;}

        if (s1 >= l1) {
            if (s2 >= l2) return pool1 == pool2;
            if (!is_digit(str2[s2]))
                return dfs(str1, str2, s1, s2+1, pool1-1, pool2);
            
            vector<int> poss2 = tolens(str2, s2, e2);
            for (const int p2 : poss2) {
                if (dfs(str1, str2, s1, e2, pool1, p2)) 
                    return true;
            }
            return false;
        }
        if (s2 >= l2) {
            // if (s1 >= l1) return pool1 == pool2;
            if (!is_digit(str1[s1]))
                return dfs(str1, str2, s1+1, s2, pool1, pool2-1);
            
            vector<int> poss1 = tolens(str1, s1, e1);
            for (const int p1 : poss1) {
                if (dfs(str1, str2, e1, s2, p1, pool2)) 
                    return true;
            }
            return false;
        }

        if (s1 != e1 && s2 != e2) {
            // both are digits
            assert(pool1 == 0 && pool2 == 0);
            vector<int> poss1 = tolens(str1, s1, e1);
            vector<int> poss2 = tolens(str2, s2, e2);

            for (const int p1 : poss1) {
                for (const int p2 : poss2) {
                    if (dfs(str1, str2, e1, e2, p1, p2)) 
                        return true;
                }
            }
            return false;
        } else if (s1 != e1 && s2 == e2) {
            // str1[s1] is digit, str2[s2] is char
            assert(pool1 == 0);
            vector<int> poss1 = tolens(str1, s1, e1);
            for (const int p1 : poss1) {
                if (dfs(str1, str2, e1, s2, p1, pool2)) 
                    return true;
            }
            return false;
        } else if (s1 == e1 && s2 != e2) {
            // str1[s1] is char, str2[s2] is digit
            assert(pool2 == 0);
            vector<int> poss2 = tolens(str2, s2, e2);
            for (const int p2 : poss2) {
                if (dfs(str1, str2, s1, e2, pool1, p2)) 
                    return true;
            }
            return false;
        } else {
            // both are chars
            if (pool1 != 0) { 
                // pool1 != 0 && pool2 == 0
                return dfs(str1, str2, s1, s2+1, pool1-1, pool2);
            } else if (pool2 != 0) { 
                // pool1 == 0 && pool2 != 0
                return dfs(str1, str2, s1+1, s2, pool1, pool2-1);
            } else {
                // pool1 == 0 && pool2 == 0
                if (str1[s1] != str2[s2]) return false;
                return dfs(str1, str2, s1+1, s2+1, pool1, pool2);
            }
        }
    }

    vector<int> tolens(const string& str, int s, int e) {
        // calculate possible lengths in str[s, e)
        // e.g. str = "abc123d", s = 3, e = 6
        // -> convert "123" to possible lengths
        // {1+2+3, 12+3, 1+23, 123}
        assert(e <= s+3);
        vector<int> lens;
        lens.reserve(4);
        int a = -1, b = -1, c = -1;
        // cout << "s: " << s << "e: " << e << "\n";

        switch (e-s) {
        case 3:
            a = str[s]-'0';
            b = str[s+1]-'0';
            c = str[s+2]-'0';
            lens.push_back(a+b+c);
            lens.push_back(a*10+b+c);
            lens.push_back(a+b*10+c);
            lens.push_back(a*100+b*10+c);
            break;
        case 2:
            a = str[s]-'0';
            b = str[s+1]-'0';
            lens.push_back(a+b);
            lens.push_back(a*10+b);
            break;
        case 1: 
            a = str[s]-'0';
            lens.push_back(a);
            break;
        default: 
        }

        // cout << str << ", " << s << ": ";
        // for (int len : lens) {
        //     cout << len << " ";
        // }
        // cout << "\n";

        return std::move(lens);
    }
};