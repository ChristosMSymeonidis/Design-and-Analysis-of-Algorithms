#include <stdio.h>

// Recursive function to convert decimal to binary
long long dec2bin1(int num){
    if(num == 0){
        return 0;
    }else{
        //
        return (num % 2 + 10 * dec2bin1(num / 2));
    }
}

// Iterative function to convert decimal to binary
long long dec2bin2(int num){
    long long bin = 0;
    long long rem, i = 1;
    // Loop to convert decimal to binary
    while(num != 0){
        rem = num % 2; // Get the remainder
        num = num / 2; // Get the quotient
        bin = bin + rem * i; // Add the remainder to the binary number
        i = i * 10;
    }
    return bin;
}


int main(){

    int num = 0;
    do{
        printf("Please enter a positive interger number:");
        scanf("%d", &num);
    } while(num < 0); 

    printf("The binary representation of %d is %lld with recursive function\n", num, dec2bin1(num));
    printf("The binary representation of %d is %lld with iterative function\n", num, dec2bin2(num));
}