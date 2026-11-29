#include "util.h"
#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

int clampInt(int val, int minVal, int maxVal) {
    if (minVal > maxVal) {
        return minVal;
    }
    if (val < minVal) {
        return minVal;
    }
    if (val > maxVal) {
        return maxVal;
    }
    return val;
}


void trimWhitespace(char* str){
    if(str == nullptr){
        return;
    }
    int i;
    char arr[256];
    for(i = 0; str[i] != '\0'; i++){
        arr[i] = str[i];
        
    } 
    arr[i] = '\0';

    int left = 0;
    for(int i = left; arr[i] == ' ' ;i++){
        left++;
    }
    int k = 0;
    for(int i = left; arr[i] != '\0'; i++){
        str[k] = arr[i];
        k++;
    }
    for(; k > 0 && str[k-1] == ' ';k--){
    }
    str[k] = '\0';

}

bool stringEquals(const char* a, const char* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }                                                                 
    char arr1[256];
    char arr2[256];
    int i=0;
    for(i=0;a[i]!='\0';i++)
    {
        arr1[i]=a[i];
    }
        arr1[i]='\0';
    for(i=0;b[i]!='\0';i++)
    {
        arr2[i]=b[i];
    }
        arr2[i]='\0';    
     for(i=0;arr1[i]!='\0' || arr2[i]!='\0';i++)
     {
        if(arr1[i]!=arr2[i])
        {
            return false;
        }
     } 
     return true;  
}

void printHeader(const char* title) {
    const char* safeTitle = (title != nullptr) ? title : "";
    cout << "===========================================\n";
    cout << " " << safeTitle << "\n";
    cout << "===========================================\n";
}

void clearScreen() {
   for(int i=0;i<100;i++)
   {
    cout<<endl;
   }
}

// Primitive helper utilities, clamping, and screen control
