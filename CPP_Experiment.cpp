#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <NTL/ZZ.h>

using namespace std;
using namespace NTL;

ZZ chooseE(const ZZ& phi) {
    for (ZZ e = ZZ(3); e < phi; e += 2) {
        if (GCD(e, phi) == 1) return e;
    }
    return ZZ(-1);
}

int main() {
    ZZ p, q;
    cout << "Enter a prime number for p: ";
    cin >> p;
    cout << "Enter a prime number for q: ";
    cin >> q;

    if (!ProbPrime(p) || !ProbPrime(q) || p == q) {
        cout << "p and q must be different prime numbers.\n";
        return 0;
    }

    ZZ n = p * q;
    ZZ phi = (p - 1) * (q - 1);

    cout << "n is " << n << "\n";
    cout << "totient is " << phi << "\n";

    ZZ e = chooseE(phi);
    if (e == -1) {
        cout << "Failed to find e.\n";
        return 0;
    }
    cout << "Selected e: " << e << "\n";

    ZZ d = InvMod(e, phi);
    cout << "Selected d: " << d << "\n";

    ZZ M;
    cout << "Enter a non-negative integer less than n to encrypt: ";
    cin >> M;

    if (M < 0 || M >= n) {
        cout << "M must be in range [0, n-1].\n";
        return 0;
    }

    ZZ C = PowerMod(M, e, n);
    cout << "The ciphertext is: " << C << "\n";

    ZZ M2 = PowerMod(C, d, n);
    cout << "The decrypted plaintext is: " << M2 << "\n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string text;
    cout << "Enter a sentence to encrypt:\n";
    getline(cin, text);

    if (n <= 255) {
        cout << "Warning: n is small (n <= 255). Use bigger primes for ASCII.\n";
    }

    vector<ZZ> cipher;
    cipher.reserve(text.size());

    for (unsigned char ch : text) {
        ZZ mChar = ZZ((long)ch);
        cipher.push_back(PowerMod(mChar, e, n));
    }

    cout << "The ciphertext is:\n";
    for (const ZZ& x : cipher) cout << x << " ";
    cout << "\n";

    string decrypted;
    decrypted.reserve(cipher.size());

    for (const ZZ& x : cipher) {
        ZZ mChar = PowerMod(x, d, n);
        long v = conv<long>(mChar);
        decrypted.push_back((char)v);
    }

    cout << "The decrypted plaintext is:\n" << decrypted << "\n";
    return 0;
}
