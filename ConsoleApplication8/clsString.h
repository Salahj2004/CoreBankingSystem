#pragma once
#include <iostream>
#include <string>
#include "inputs.h";  
#include <vector>;
#include <iterator>
using namespace std;

class clsString
{

private:
    string _text;
    char _letter;
public:
    clsString() {
        _text = "";
        _letter = ' ';
    }
    clsString(string text, char letter) {
        _text = text;
        _letter = letter;
    }
    void setText(string text) {
        _text = text;
    }
    string getText() {
        return _text;
    }
    __declspec(property(get = getText, put = setText)) string Text;
    void setLetter(char letter) {
        _letter = letter;
    }
    char getLetter() {
        return _letter;
    }
    __declspec(property(get = getText, put = setText)) string Text;
    __declspec(property(get = getLetter, put = setLetter)) char Letter;


    static void PrintFirstLetter(string text) {
        cout << text.at(0) << endl;
        for (int i = 0; i < text.length(); i++) {
            if (text.at(i) == ' ') {
                while (text.at(i) == ' ') {
                    i++;
                }cout << text.at(i) << endl;
            }
        }
    }
    void PrintFirstLetter() {
        PrintFirstLetter(_text);
    }
    static void UpperFirstLetter(string& text) {
        bool isFirstLetter = true;
        for (int i = 0; i < text.length(); i++) {
            if (text[i] != ' ' && isFirstLetter) {
                text[i] = toupper(text[i]);
            }isFirstLetter = (text[i] == ' ' ? true : false);
        }
    }
    void UpperFirstLetter() {
        UpperFirstLetter(_text);
    }
    static void LowerFirstLetter(string& text) {
        bool isFirstLetter = true;
        for (int i = 0; i < text.length(); i++) {
            if (text[i] != ' ' && isFirstLetter) {
                text[i] = tolower(text[i]);
            }isFirstLetter = (text[i] == ' ' ? true : false);
        }
    }
    void LowerFirstLetter() {
        LowerFirstLetter(_text);
    }
    static string UpperAllLetters(string& text) {
        for (int i = 0; i < text.length(); i++) {
            text.at(i) = toupper(text.at(i));
        }return text;
    }
    string UpperAllLetters() {
         _text=UpperAllLetters(_text);
    }
    static string LowerAllLetters(string& text) {
        for (int i = 0; i < text.length(); i++) {
            text.at(i) = tolower(text.at(i));
        }return text;
    }
    string LowerAllLetters() {
        _text= LowerAllLetters(_text);
    }
    static char invertChar(char& Letter) {
        if (isupper(Letter))
            return tolower(Letter);
        else if (islower(Letter))
            return toupper(Letter);
        else
            return Letter;
    }
    char invertChar() {
        _letter= invertChar(_letter);
    }
    static string invertString(string& text) {
        for (int i = 0; i < text.length(); i++) {
            (isupper(text.at(i))) ? text.at(i) = tolower(text.at(i)) : text.at(i) = toupper(text.at(i));
        }return text;
    }
    string invertString() {
        _text = invertString(_text);
    }
    enum enType { Small = 0, Capital, All };
    static int CountLetters(string text, enType type) {
        int sum = 0;
        if (type == enType::All)
            return text.length();
        for (int i = 0; i < text.length(); i++) {

            if (isupper(text[i]) && enType::Capital)
                sum++;


        }return sum;
    }
    int CountLetters() {
        enType type;
        return CountLetters(_text, type);
    }
    static int CountCapitalLetters(string text) {
        int sum = 0;
        for (int i = 0; i < text.length(); i++) {
            if (isupper(text[i]))
                sum++;
        }return sum;
    }
    int CountCapitalLetters() {
        return CountCapitalLetters(_text);
    }
    static int CountSmallLetters(string text) {
        int sum = 0;
        for (int i = 0; i < text.length(); i++) {
            if (islower(text[i]))
                sum++;
        }return sum;
    }
    int CountSmallLetters() {
       return CountSmallLetters(_text);
    }
    static int CountLetter(string text, char x) {
        int cnt = 0;
        for (int i = 0; i < text.length(); i++) {
            if (text.at(i) == x)
                cnt++;
        }return cnt;
    }
    int CountLetter() {
        return CountLetter(_text, _letter);
    }
    static int CountLetterCS(string text, char x) {
        int cnt = 0;
        for (int i = 0; i < text.length(); i++) {
            if (toupper(text.at(i)) == x || tolower(text[i]) == x)
                cnt++;
        }return cnt;
    }
    int CountLetterCS() {
        return CountLetterCS(_text, _letter);
    }
    static bool isVowel(char x) {
        string Vowels = "aeiou";
        for (int i = 0; i < Vowels.length(); i++) {
            if (x == Vowels[i] || x == toupper(Vowels[i]))
                return true;
        }return false;
    }
    bool isVowel() {
        return isVowel(_letter);
    }
    static void PrintVowels(string text) {
        for (int i = 0; i < text.length(); i++) {
            if (isVowel(text.at(i)))
                cout << text.at(i) << "  ";
        }
    }
    void PrintVowels() {
        PrintVowels(_text);
    }
    static vector <string> Split(string text, string seper) {
        vector <string> vWords;
        short pos = 0;
        string word;
        while ((pos = text.find(seper)) != std::string::npos) {
            word = text.substr(0, pos);
            if (word != "") {
                vWords.push_back(word);
            }
            text.erase(0, pos + seper.length());
        }if (text != seper)
            vWords.push_back(text);
        return vWords;
    }
     vector <string> Split() {
        string seper;
        return Split(Text, seper);
    }
    static void PrintEachWordinString(string text) {
        string space = " ";
        short pos = 0;
        string word;
        while ((pos = text.find(space)) != std::string::npos) {
            word = text.substr(0, pos);
            if (word != "") {
                cout << word << endl;
            }text.erase(0, pos + space.length());
        }if (text != "")
            cout << text << endl;
    }
    void PrintEachWordinString() {
        PrintEachWordinString(_text);
    }
    static int CountEachWordinString(string text) {
        string space = " ";
        int pos = 0;
        int sum = 0;
        string word;
        while ((pos = text.find(space)) != std::string::npos) {
            word = text.substr(0, pos);
            if (word != "") {
                sum++;
            }
            text.erase(0, pos + space.length());
        }if (text != "")
            return ++sum;
        else
            return sum;
    }
    int CountEachWordinString() {
        return CountEachWordinString(_text);
    }
    static string TrimLeft(string text) {
        short pos = 0;
        while (text[pos] == ' ') {
            pos++;
        }text.erase(0, pos);
        return text;
    }
    string TrimLeft() {
        _text = TrimLeft(_text);
    }
    static string TrimRight(string text) {
        char delim = ' ';
        short pos = text.length() - 1;
        while (text[pos] == delim) {
            pos--;
        }text = text.substr(0, pos + 1);
        return text;
    }
    string TrimRight() {
        _text = TrimRight(_text);
    }
    static string TrimAll(string text) {
        return TrimLeft(TrimRight(text));
    }
    string TrimAll() {
        _text = TrimAll(_text);
    }
    static string JoinString(vector <string> vWord, string seper) {
        string text;
        for (string& i : vWord) {
            text += i + seper;
        }return text.substr(0, text.length() - seper.length());
    }
    string JoinString() {
        vector <string> vWord;
        string seper;
        _text = JoinString(vWord, seper);
    }
     string JoinString(string arr[5], int length, string seper) {
        string text;
        for (int i = 0; i < length; i++) {
            text += arr[i] + seper;
        }return text.substr(0, text.length() - seper.length());
    }
    static string RevStringWords(string text) {
        vector <string> vString;
        string text2 = "";
        vString = Split(text, " ");
        vector <string>::iterator iter;
        iter = vString.end();
        while (iter != vString.begin()) {
            --iter;
            text2 += *iter + " ";
        }return text2.substr(0, text2.length() - 1);
    }
    string RevStringWords() {
        _text = RevStringWords(_text);
    }
    static string ReplaceWordinString(string text, string wordToFind, string wordToReplace, bool MatchCase = true) {
        vector <string> vString;
        string text2;
        string seper = "/";
        vString = Split(text, seper);
        vector <string>::iterator iter;
        iter = vString.begin();
        while (iter < vString.end()) {
            if (MatchCase) {
                if (*iter == wordToFind)
                    *iter = wordToReplace;
            }
            else {
                if (UpperAllLetters(*iter) == UpperAllLetters(wordToFind))
                    *iter = wordToReplace;
            }text2 += *iter + seper;
            iter++;
        }return text2.substr(0, text2.length() - 1);

    }
    string ReplaceWordinString() {
        string text; string wordToFind; string wordToReplace; bool MatchCase;
        _text = ReplaceWordinString(_text, wordToFind, wordToReplace, MatchCase);
    }
    static string ReplaceWordinStringUsingBuiltinFun(string text, string wordToFind, string wordToReplace) {
        int pos = text.find(wordToFind);
        while (pos != std::string::npos) {
            text = text.replace(pos, wordToFind.length(), wordToReplace);
            pos = text.find(wordToFind);
        }
        return text;
    }
    string ReplaceWordinStringUsingBuiltinFun() {
        string text; string wordToFind; string wordToReplace;
        _text = ReplaceWordinStringUsingBuiltinFun(_text, wordToFind, wordToReplace);
    }
    static string RemovePunct(string text) {
        short pos = 0;
        string text1;
        for (int i = 0; i < text.length(); i++) {
            if (ispunct(text.at(i))) {
                ++i;
                text1 += text.at(i);
            }
            else {
                text1 += text.at(i);
            }
        }return text1;
    }
    string RemovePunct() {
        _text = RemovePunct(_text);
    }
    struct stClient {
        string AccountNumber;
        string PinCode;
        string Name;
        string Phone;
        float Balance;
        bool DeletionMark = false;
        bool UpdatingMark = false;
    }; const string ClientFileName = "New.txt";

    static string ConvertRecordToLine(stClient client, string seper = "##") {
        string Line = "";
        Line += client.AccountNumber + seper;
        Line += (client.PinCode) + seper;
        Line += client.Name + seper;
        Line += (client.Phone) + seper;
        Line += to_string(client.Balance);
        return Line;
    }
    string ConvertRecordToLine() {
        stClient client;
        _text = ConvertRecordToLine(client);
    }
    static stClient ConvertLineToRecord(string Line, string seper) {
        stClient Client;
        vector <string> vClient;
        vClient = Split(Line, seper);
        Client.AccountNumber = vClient[0];
        Client.PinCode = vClient[1];
        Client.Name = vClient[2];
        Client.Phone = vClient[3];
        Client.Balance = stod(vClient[4]);
        return Client;
    }
    stClient ConvertLineToRecord() {
        string Line; string seper;
        return ConvertLineToRecord(Line, seper);
    }
    static string NumToText(int num) {
        if (num < 20) {
            string arr[] = {
            "One","Two","Three","Four","Five","Six","Seven",
            "Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen",
            "Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };
            return arr[num - 1] + " ";
        }
        else if (num >= 20 && num < 100) {
            string arr[] = { "Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty"
            ,"Ninety" };
            return arr[num / 10 - 2] + " " + NumToText(num % 10);
        }
        else if (num >= 100 && num < 200)
            return "One hundred and " + NumToText(num % 100);
        else if (num >= 200 && num < 1000)
            return NumToText(num / 100) + " hundreds and " + NumToText(num % 100);
        else if (num >= 1000 && num < 10000)
            return NumToText(num / 1000) + " thousands and " + NumToText(num % 1000);
    }
    string NumToText() {
        int num;
        _text = NumToText(num);
    }

};

