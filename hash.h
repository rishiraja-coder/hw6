#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
        // Add your code here
        unsigned long long w[5] = {0,0,0,0,0};

        int n = k.size();
        int end = n; 

        int chunkCount = 0;
        if(n != 0){
            chunkCount = (n + 5) / 6;
        }

        for(int g = 0; g < chunkCount; g++)
        {
            if(g >= 5) 
            {
                break;
            }

            int start = end - 6;
            if(start < 0)
            {
                start = 0;
            }

            unsigned long long val = 0;
            for(int i = start; i < end; i++)
            {
                val = val * 36 + letterDigitToNumber(k[i]);
            }

            int idx = 4 - g;
            w[idx] = val;
            end = start;
        }

        unsigned long long total = 0;
        for(int i = 0; i < 5; i++)
        {
            total = total + rValues[i] * w[i];
        }

        return (HASH_INDEX_T)total;
    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        // Add code here or delete this helper function if you do not want it
        char temp = tolower(letter);
        if(temp >= 'a' && temp <= 'z')
        {
            return temp - 'a';
        }
        else if(temp >= '0' && temp <= '9')
        {
            return temp - '0' + 26;
        }

        return 0;
    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
