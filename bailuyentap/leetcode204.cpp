#include <iostream>
using namespace std;

class bai1 {
public:
    bool isPrime(int x)
    {
        if(x < 2) return false;
        
        for (int i = 2; i * i <= x; i++)
        {
            if(x % i == 0)
            {
                return false;
            }
        }
        return true; // isPrime
    }


    int countPrimes(int n)
    {
        int count = 0;
        for(int j = 2; j < n; j++)
        {
            if(isPrime(j))
            {
                count++;
            }
        }
        return count;
    }
};

int main ()
{
    bai1 dt;
    int n = 10;
    cout << "So luong so nguyen to nho hon " << n << " la: " << dt.countPrimes(n) << endl;
    
    system("pause");
    return 0;
}