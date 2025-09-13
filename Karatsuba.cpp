#include <iostream>
#include <vector>

using namespace std;

class BigInt {
public:
    vector<int8_t> digits;

    BigInt() {
        digits = {0};
    }
    BigInt(const BigInt& other) {
        int64_t n = other.digits.size();
        digits.assign(n, 0);
        for(int64_t i=0; i<n; ++i) {
            digits[i] = other.digits[i];
        }
    }

    BigInt(const string& num) {
        digits.clear();
        int64_t n = num.size();
        for(int64_t i=n-1; i>=0; --i) {
            digits.push_back(static_cast<int8_t>(num[i]-'0'));
        }
        trim();
    }
    void trim() {
        while (digits.size() > 1 && digits.back() == 0)
            digits.pop_back();
    }

    string toString() const {
        string s;
        for (int64_t i = digits.size() - 1; i >= 0; --i)
            s.push_back(static_cast<char>('0' + digits[i]));
        return s;
    }
    int8_t& operator[](int64_t ind) {
        return this->digits[ind];
    }

    BigInt operator+(BigInt other) {
        BigInt res(*this);
        int64_t m = other.digits.size();
        for(int64_t i=0; i<m; ++i) {
            if(i == res.digits.size()-1) {
                res.digits.push_back(0);
            }
            int8_t sum = res[i] + other[i];
            res[i] = sum % 10;
            res[i+1] += sum / 10;
        }
        res.trim();
        return res;
    }

    BigInt mul(BigInt other) const {
        BigInt res;

        int64_t n = this->digits.size();
        int64_t m = other.digits.size();

        res.digits.assign(n+m+1, 0);

        for(int64_t i=0; i<n; ++i) {

            short carry = 0;
            for(int64_t j=0; j<m || carry; ++j) {
                short mul = res[i+j] + (j<m ? this->digits[i] * other[j] : 0) + carry;

                res[i+j] = mul%10;
                carry = mul/10;
            }


        }

        res.trim();
        return res;
    }
};



int main() {

    string s;
    cin >> s;
    BigInt num(s);
    cout << num.toString() << endl;

    cin >> s;
    BigInt num2(s);

    cout << num2.toString() << endl;

    BigInt res = num+num2;
    cout << res.toString() << endl;
    res = num.mul(num2);
    cout << res.toString() << endl;

    return 0;
}