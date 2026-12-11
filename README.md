# RSA Project using NTL Library

Files:
CPP_Experiment.cpp : Main C++ source file

Compilation:
g++ CPP_Experiment.cpp -o CPP_Experiment -std=c++11 -pthread -march=native
-lntl -lgmp

Run:
./CPP_Experiment

Description:
This program implements RSA key generation, encryption, and decryption
using the NTL library for big integer arthmetic.

RSA Code Explanation:

--------------------------------------------------
Includes
--------------------------------------------------
#include <iostream>
Used for input and output (cin, cout).

#include <vector>
Used to store encrypted values of each character.

#include <string>
Used to handle text input and output.

#include <limits>
Used to clear the input buffer before using getline.

#include <NTL/ZZ.h>
Includes the NTL big integer type (ZZ) and number theory functions.

--------------------------------------------------
Namespaces
--------------------------------------------------
using namespace std;
Allows using cout, cin, string, vector without std:: prefix.

using namespace NTL;
Allows using ZZ, GCD, PowerMod, InvMod without NTL:: prefix.

--------------------------------------------------
Function: chooseE
--------------------------------------------------
ZZ chooseE(const ZZ& phi)

This function chooses the public exponent e.

- ZZ: big integer type from NTL.
- const ZZ& phi:
  The value of phi is passed by reference to avoid copying
  large numbers, and const means it cannot be modified.

The loop:
for (ZZ e = ZZ(3); e < phi; e += 2)

Starts checking odd values of e beginning from 3.
RSA usually uses odd e values.

Condition:
if (GCD(e, phi) == 1)

Checks if e and phi are coprime.
GCD is an NTL function.
If true, e is valid and returned.

If no valid e is found, the function returns -1.

--------------------------------------------------
Main Function
--------------------------------------------------
int main()

This is where the RSA algorithm is executed.

--------------------------------------------------
Step 1: Read p and q
--------------------------------------------------
ZZ p, q;

Declares two big integers.

cin >> p;
cin >> q;

Reads two numbers from the user.

--------------------------------------------------
Prime Check
--------------------------------------------------
ProbPrime(p) and ProbPrime(q)

NTL function that checks if a number is prime.
Also ensures p and q are not equal.

If the condition fails, the program prints an error
message and stops.

--------------------------------------------------
Step 2: Compute n and phi
--------------------------------------------------
ZZ n = p * q;

Computes RSA modulus n.

ZZ phi = (p - 1) * (q - 1);

Computes Euler’s totient function φ(n).

--------------------------------------------------
Step 3: Choose e
--------------------------------------------------
ZZ e = chooseE(phi);

Calls the function that finds a valid public exponent e.

If e equals -1, the program stops.

--------------------------------------------------
Step 4: Compute d
--------------------------------------------------
ZZ d = InvMod(e, phi);

InvMod is an NTL function.
It computes the modular inverse of e modulo phi.

This gives the private key exponent d.

--------------------------------------------------
Step 5: Encrypt and Decrypt an Integer
--------------------------------------------------
ZZ M;

Reads a plaintext integer.

The program checks that:
0 ≤ M < n

Encryption:
ZZ C = PowerMod(M, e, n);

PowerMod computes M^e mod n efficiently.
This is the ciphertext.

Decryption:
ZZ M2 = PowerMod(C, d, n);

Computes C^d mod n, which recovers the original M.

--------------------------------------------------
Step 6: Read a Text Message
--------------------------------------------------
cin.ignore(numeric_limits<streamsize>::max(), '\n');

Clears leftover input so getline works correctly.

getline(cin, text);

Reads a full sentence including spaces.

--------------------------------------------------
Step 7: Encrypt the Text
--------------------------------------------------
Each character is encrypted separately.

Characters are converted to ASCII values,
then to ZZ type.

vector<ZZ> cipher;

Stores encrypted values of characters.

PowerMod is used again to encrypt each character.

--------------------------------------------------
Step 8: Decrypt the Text
--------------------------------------------------
Each encrypted ZZ value is decrypted using:

PowerMod(cipher[i], d, n)

The result is converted back to long,
then to char, and appended to the output string.

--------------------------------------------------
Summary of NTL Functions Used
--------------------------------------------------
ZZ            : Big integer type
ProbPrime()  : Prime test
GCD()        : Greatest common divisor
InvMod()     : Modular inverse
PowerMod()   : Modular exponentiation
conv<long>() : Convert ZZ to normal integer

--------------------------------------------------
End of Explanation
--------------------------------------------------
