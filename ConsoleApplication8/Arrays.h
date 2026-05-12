#pragma once

#include <iostream>

using namespace std;

namespace Arrays {

    int Random(int From, int To) {
        int random = rand() % (To - From + 1) + From;
        return random;
    }
    void RandomArr(int Arr[100], int& length) {
        for (int i = 0; i < length; i++) {
            Arr[i] = Random(1, 10);
        }
    }
//    void CopyReversedArr(int Arr[20], int& length, int RevArr[20]) {
//        for (int i = 0; i < length; i++) {
//            RevArr[i] = Arr[length - 1 - i];
//        }
//    }
//    void PrintArr(int Arr[100], int length) {
//        cout << endl;
//        if (Arr[0] != NULL) {
//            for (int i = 0; i < length; i++) {
//                cout << Arr[i] << " ";
//            }cout << endl;
//        }
//    }
//    bool isPalindrome(int Arr[20], int& length) {
//        for (int i = 0; i < length; i++) {
//            if (Arr[i] != Arr[length-1-i])
//               return false;
//    }return true;
//  }
//
//    /*int CopyArr(int Arrs[100], int Arrayc[100], int length) {
//        int j = 0;
//        for (int i = 0; i < length; i++) {
//            if (MyMath::PrimeCheck(Arrs[i]) == true) {
//                Arrayc[i] = Arrs[i];
//                j++;
//            }
//        }   return j;
//    }*/
//
//
//    /*void ArrayOfKeys(string Arr[20], int length) {
//        for (int i = 0; i < length; i++) {
//            Arr[i] = Keys::GenerateKey(4);
//        }
//    }*/
//    void PrintArray(string Arr[20], int length) {
//        for (int i = 0; i < length; i++) {
//            printf("Array [%d] is : %d\n", i + 1, Arr[i]);
//        }
//    }
//    int Detective(int Arr[20], int length, int NumberToSearch) {
//        for (int i = 0; i < length; i++) {
//            if (Arr[i] == NumberToSearch) {
//                return i;
//            }
//        }return -1;
//    }
//    int Total(int Arr[20], int length, int numberToCheck) {
//        int sum = 0;
//        for (int i = 0; i < length; i++) {
//            if (Arr[i] == numberToCheck)
//                sum++;
//        }return sum;
//    }
//    bool FindPosition(int Detective) {
//        return(Detective < 0);
//    }
//    void PrintResult(bool FindPosition) {
//        (FindPosition != true) ? cout << "Yes Found\n" : cout << "No Found\n";
//    }
//    void AddElement(int number, int Array[20], int& leng) {
//        leng++;
//        Array[leng - 1] = number;
//    }
//    void NewArray(int Arr[20], int& length) {
//        bool AddMore = true;
//        do {
//            AddElement(input::Read("Add element "), Arr, length);
//            cout << "Do you want to add more :\n";
//            cin >> AddMore;
//        } while (AddMore);
//    }
//    void CopyArrUsingAdd(int Arr[20], int Array[20], int& leng, int length) {
//        for (int i = 0; i < length; i++) {
//            AddElement(Arr[i], Array, leng);
//        }
//    }
//    void OddNumbersOfArr(int Arr[20], int Array[20], int length, int& leng) {
//        for (int i = 0; i < length; i++) {
//            if ((Arr[i] % 2) == 0)
//                AddElement(Arr[i], Array, leng);
//        }
//    }
//    void DistinctElements(int Arr[20], int Array[20], int length, int& leng) {
//        for (int i = 0; i < length; i++) {
//            if (FindPosition(Detective(Array, leng, Arr[i])))
//                AddElement(Arr[i], Array, leng);
//        }
//    }
//
//    void PositiveNumOfArr(int Arr[20], int Array[20], int length, int& leng) {
//       for (int i = 0; i < length; i++) {
//           if (Arr[i] < 0)
//               AddElement(Arr[i], Array, leng);
//       }  
//    }
//    int CountNumOfArr(int Array[20], int &leng) {
//       return leng;
//    }
    int DigitCounter(int& value) {
       int Temp = value;
       int Digit = 0;
       do {
           Temp /= 10;
           Digit++;
       } while (Temp > 0);
       return Digit;
    }
//    bool isDigit(int& number, int& value) {
//       return (DigitCounter(value) == number);
//}
//    void PrintTowDArr(int Arr[20][20], int& Rows, int& Colom) {
//        for (int i = 0; i < Rows; i++) {
//            for (int j = 0; j < Colom; j++) {
//                printf("%.*d ", 2, Arr[i][j]);
//            }cout << endl;
//        }
//    }
}