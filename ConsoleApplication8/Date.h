#pragma once
#pragma warning(disable : 4996);

#include <iostream>
#include <cmath>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>
#include "Arrays.h";
#include <iomanip>
#include <iterator>
#include "inputs.h";
#include "String.h";
#include "Date.h";

using namespace std;

namespace Date {

    string const ArrOfDays[7] = { "Sun", "Mon", "Tue", "Wed", "Thur", "Fri", "Sat" };
    bool isLeapYear(short Year) {
        return (Year % 4 == 0 && Year % 100 != 0 || (Year % 400 == 0));
    }
    short DaysOfYear(short Year) {
        return (isLeapYear(Year)) ? 366 : 365;
    }
    int HoursOfYear(short Year) {
        return DaysOfYear(Year) * 24;
    }
    int MinOfYear(short Year) {
        return HoursOfYear(Year) * 60;
    }
    int SecOfYear(short Year) {
        return MinOfYear(Year) * 60;
    }
    
    short DaysOfMonth(short Year, short M) {
        return (isLeapYear(Year) && M == 2) ? 29 : (M == 2) ? 28 : (M == 4 || M == 6 || M == 9 || M == 11) ? 30 : 31;
    }
    int HoursOfMonth(short Year, short M) {
        return DaysOfMonth(Year, M) * 24;
    }
    int MinOfMonth(short Year, short M) {
        return HoursOfMonth(Year, M) * 60;
    }
    int SecOfMonth(short Year, short M) {
        return MinOfMonth(Year, M) * 60;
    }
    short WeekDayOrder(short D, short M, short Y) {
        if (M < 3) {
            M += 12;
            Y -= 1;
        }
        short k = Y % 100;
        short j = Y / 100;
        short dayOfWeek = (D + (13 * (M + 1)) / 5 + k + k / 4 + j / 4 - 2 * j) % 7;
        return (dayOfWeek + 7) % 7;
    }
    string DayShortName(short WeekDayOrder) {
       return ArrOfDays[WeekDayOrder - 1];
    }
    string MonthShortName(short M) {
        string Arr[12] = { "Jan","Feb","Mar","April","May","June","July","August","Sep","Oct","Nov","Dec" };
        return Arr[M - 1];
    }
    void MonthCalender(short M, short Y) {
        string Header = "-----------------" + MonthShortName(M) + "-----------------";
        short len = round(Header.length() / 7);
        cout << Header << "\n" << endl;
        for (string i : ArrOfDays) {
            cout << setw(len) << i;
        }
        cout << "\n";
        int i = 0;
        int current = (WeekDayOrder(1, M, Y)) - 1;
        while (i < current) {
            i++;
            cout << setw(len) << " ";
        }
        for (int j = 1; j <= DaysOfMonth(Y, M); j++) {
            cout << setw(len) << j;
            if (++i == 7) {
                i = 0;
                cout << endl;
            }
        }cout << "\n------------------------------------------\n";
    }
    void YearCalender(short Y) {
        cout << setw(20) << "Calender - " << Y << endl << "------------------------------------------\n";
        for (int k = 1; k <= 12; k++) {
            MonthCalender(k, Y);
            cout << endl;
        }
    }
    string ConvertTotalDaysToDate(short NumOfDaysFromBeginning, short Y) {
        short NumOfMonths = 1;
        short NumOfDays = NumOfDaysFromBeginning;
        while (true) {
            if (NumOfDays - DaysOfMonth(Y, NumOfMonths) > 0) {
                NumOfDays -= DaysOfMonth(Y, NumOfMonths);
                NumOfMonths++;
            }
            else {
                return to_string(NumOfDays) + "/" + to_string(NumOfMonths) + "/" + to_string(Y);
            }
        }
    }
    string ConvertTotalDaysToDateAfterAdd(short NumOfDaysFromBeginning, short& DaysToAdd, short Y) {
        short Years = 1;
        short remain = DaysOfYear(Y) - NumOfDaysFromBeginning;
        if (DaysToAdd > remain) {
            do {
                Y += Years;
                DaysToAdd -= DaysOfYear(Y);
            } while (DaysToAdd > 0);
            return ConvertTotalDaysToDate(NumOfDaysFromBeginning + DaysToAdd, Y);
        }
        else {
            return ConvertTotalDaysToDate(NumOfDaysFromBeginning + DaysToAdd, Y);
        }
    }
        struct stDate {
        int Day;
        int Month;
        int Year;
        };
    
    bool Date1EqualsDate2(stDate Date1, stDate Date2) {
        return (Date1.Year == Date2.Year && Date1.Month == Date2.Month && Date1.Day == Date2.Day);
    }
    bool isLastDayinMonth(stDate Date) {
        return (Date.Day == DaysOfMonth(Date.Year, Date.Month)) ? true : false;
    }
    bool isLastMonthinYear(stDate Date) {
        return (Date.Month == 12) ? true : false;
    }
    stDate increaseDateByOneDay(stDate& Date) {
        if (!isLastDayinMonth(Date))
            Date.Day++;
        else {
            if (isLastDayinMonth(Date)) {
                if (isLastMonthinYear(Date)) {
                    Date.Month = 1;
                    Date.Year++;
                }
                else {
                    Date.Month++;
                }Date.Day = 1;
            }
        }return Date;
    }
    bool isDate1BeforeDate2(stDate Date1, stDate Date2) {
        if (Date2.Year > Date1.Year)
            return true;
        else {
            if (Date2.Year == Date1.Year) {
                if (Date2.Month > Date1.Month)
                    return true;
                if (Date2.Month == Date1.Month) {
                    if (Date2.Day > Date1.Day)
                        return true;
                }
            }
        }
        return false;
    }
    stDate DecreaseDateByOneDay(stDate& Date) {
        if (Date.Day == 1) {
            if (Date.Month == 1) {
                Date.Month = 12;
                Date.Year--;
            }
            else
                Date.Month--;
            Date.Day = DaysOfMonth(Date.Year, Date.Month);
        }
        else
            Date.Day--;
        return Date;
    }
    void SwapDates(stDate& Date1, stDate& Date2) {
        stDate Temp;
        Temp.Year = Date1.Year;
        Temp.Month = Date1.Month;
        Temp.Day = Date1.Day;
        Date1.Year = Date2.Year;
        Date1.Month = Date2.Month;
        Date1.Day = Date2.Day;
        Date2.Year = Temp.Year;
        Date2.Month = Temp.Month;
        Date2.Day = Temp.Day;
    }
    short DiffBetweenTwoDates(stDate Date1, stDate Date2, bool includeDay = false) {
        short Days = 0;
        short SwapFlagValue = 1;
        if (!isDate1BeforeDate2(Date1, Date2)) {
            SwapDates(Date1, Date2);
            SwapFlagValue = -1;
        }
        while (isDate1BeforeDate2(Date1, Date2)) {
            Days++;
            Date1 = increaseDateByOneDay(Date1);
        }
        return (includeDay) ? ++Days * SwapFlagValue : Days * SwapFlagValue;
    }
    stDate TodaysDate() {
        stDate Date;
        time_t t = time(0);
        tm* now = localtime(&t);
        Date.Year = now->tm_year + 1900;
        Date.Month = now->tm_mon + 1;
        Date.Day = now->tm_mday;
        return Date;

    }
    short AgeinDays(stDate Age, stDate Today) {
        return DiffBetweenTwoDates(Age, Today);
    }
    stDate increaseDateByXDays(stDate& Date, short DaysToAdd) {
        for (int i = 0; i < DaysToAdd; i++) {
            Date = increaseDateByOneDay(Date);
        }return Date;
    }
    stDate increaseDateByOneWeek(stDate& Date) {
        Date = increaseDateByXDays(Date, 7);
        return Date;
    }
    stDate increaseDateByXWeeks(stDate& Date, short WeeksToAdd) {
        for (int i = 0; i < WeeksToAdd; i++) {
            Date = increaseDateByOneWeek(Date);
        }return Date;
    }
    stDate increaseDateByOneMonth(stDate& Date) {
        Date = increaseDateByXDays(Date, DaysOfMonth(Date.Year, Date.Month));
        return Date;
    }
    stDate increaseDateByXMonths(stDate& Date, short MonthsToAdd) {
        for (int i = 0; i < MonthsToAdd; i++) {
            Date = increaseDateByOneMonth(Date);
        }return Date;
    }
    stDate increaseDateByOneYear(stDate& Date) {
        Date.Year++;
        return Date;
    }
    stDate increaseDateByXYears(stDate& Date, short YearsToAdd) {
        for (int i = 0; i < YearsToAdd; i++) {
            Date = increaseDateByOneYear(Date);
        }return Date;
    }
    stDate increaseDateByXYearsFaster(stDate& Date, short YearsToAdd) {
        Date.Year += YearsToAdd;
        return Date;
    }
    stDate increaseDateByOneDecade(stDate& Date) {
        Date = increaseDateByXYears(Date, 10);
        return Date;
    }
    stDate increaseDateByXDecades(stDate& Date, short DecadesToAdd) {
        for (int i = 0; i < DecadesToAdd; i++) {
            Date = increaseDateByOneDecade(Date);
        }return Date;
    }
    stDate increaseDateByXDecadesFaster(stDate& Date, short DecadesToAdd) {
        Date.Year += (DecadesToAdd * 10);
        return Date;
    }
    stDate increaseDateByOneCentury(stDate& Date) {
        Date = increaseDateByXDecadesFaster(Date, 10);
        return Date;
    }
    stDate increaseDateByOneMillennium(stDate& Date) {
        Date = increaseDateByXDecades(Date, 100);
        return Date;
    }
    stDate DecreaseDateByXDays(stDate& Date, short DaysToDecrease) {
        for (int i = 0; i < DaysToDecrease; i++) {
            Date = DecreaseDateByOneDay(Date);
        }return Date;
    }stDate DecreaseDateByOneWeek(stDate& Date) {
        Date = DecreaseDateByXDays(Date, 7);
        return Date;
    }stDate DecreaseDateByXWeeks(stDate& Date, short WeeksToDecrease) {
        for (short i = 0; i < WeeksToDecrease; i++) {
            Date = DecreaseDateByOneWeek(Date);
        }return Date;
    }stDate DecreaseDateByOneMonth(stDate& Date) {
        Date = DecreaseDateByXDays(Date, DaysOfMonth(Date.Year, Date.Month));
        return Date;
    }stDate DecreaseDateByXMonths(stDate& Date, short MonthsToDecrease) {
        for (int i = 0; i < MonthsToDecrease; i++) {
            Date = DecreaseDateByOneMonth(Date);
        }return Date;
    }stDate DecreaseDateByOneYear(stDate& Date) {
        Date = DecreaseDateByXMonths(Date, 12);
        return Date;
    }stDate DecreaseDateByXYears(stDate& Date, short YearsToDecrease) {
        for (short i = 0; i < YearsToDecrease; i++) {
            Date = DecreaseDateByOneYear(Date);
        }return Date;
    }stDate DecreaseDateByXYearsFaster(stDate& Date, short YearsToDecrease) {
        Date.Year -= YearsToDecrease;
        return Date;
    }stDate DecreaseDateByOneDecade(stDate& Date) {
        Date = DecreaseDateByXYearsFaster(Date, 10);
        return Date;
    }stDate DecreaseDateByXDecades(stDate& Date, short DecadesToDecrease) {
        for (short i = 0; i < DecadesToDecrease; i++) {
            Date = DecreaseDateByOneDecade(Date);
        }return Date;
    }stDate DecreaseDateByXDecadesFaster(stDate& Date, short DecadesToDecrease) {
        Date.Year -= (DecadesToDecrease * 10);
        return Date;
    }stDate DecreaseDateByOneCentury(stDate& Date) {
        Date = DecreaseDateByXDecades(Date, 10);
        return Date;
    }stDate DecreaseDateByOneMillennium(stDate& Date) {
        Date = DecreaseDateByXDecades(Date, 100);
        return Date;
    }
    void PrintDate(stDate Date) {
        cout << Date.Day << "/" << Date.Month << "/" << Date.Year << endl;
    }
    short NumOfDaysFromBeginning(short Y, short M, short D) {
        short TotalDays = 0;
        for (int i = 1; i < M; i++) {
            TotalDays += DaysOfMonth(Y, i);
        }return TotalDays + D;
    }
    short WeekDayOrder(stDate& Date) {
        return WeekDayOrder(Date.Day, Date.Month, Date.Year);
    }
    bool isEndOfWeek(stDate Date) {
        short Day = WeekDayOrder(Date);
        return (Day == 6) ? true : false;
    }
    bool isWeekEnd(stDate Date) {
        short Day = WeekDayOrder(Date);
        return(Day == 7 || Day == 1) ? true : false;
    }
    bool isBusinessDay(stDate Date) {
        short Day = WeekDayOrder(Date);
        short Arr[5] = { 2,3,4,5,6 };
        for (short& i : Arr) {
            if (i == Day)
                return true;
        }return false;
    }
    short DaysUntilTheEndOfWeek(stDate Date) {
        short Day = WeekDayOrder(Date);
        short Count = 0;
        while (Day != 6) {
            Count++;
            Day++;
        }return Count;
    }
    short DaysUntilTheEndOfMonth(stDate& Date) {
        short Day = Date.Day;
        short Count = 0;
        while (Day != DaysOfMonth(Date.Year, Date.Month)) {
            Count++;
            Day++;
        }return Count;
    }
    short DaysUntilTheEndOfYear(stDate Date) {
        short Count = 0;
        while (Date.Month <= 12) {
            Count += DaysUntilTheEndOfMonth(Date);
            Date.Month++;
        }return Count;
    }
    short CalculateVacationDays(stDate DateFrom, stDate DateTo) {
        short Count = 0;
        while (isDate1BeforeDate2(DateFrom, DateTo)) {
            DateFrom = increaseDateByOneDay(DateFrom);
            if (isBusinessDay(DateFrom))
                Count++;
        }return Count;
    }
    stDate VacationReturnDate(stDate DateFrom, short VacationDays) {
        short Count = 0;
        while (Count < VacationDays) {
            DateFrom = increaseDateByOneDay(DateFrom);
            if (isBusinessDay(DateFrom))
                Count++;
        }return DateFrom;
    }
    bool isDate1AfterDate2(stDate Date1, stDate Date2) {
        return (isDate1BeforeDate2(Date1, Date2) || Date1EqualsDate2(Date1, Date2)) ? false : true;
    }
    enum enCompare { Before = -1, Equal = 0, After = 1 };
    enCompare CompareDates(stDate Date1, stDate Date2) {
        if (isDate1BeforeDate2(Date1, Date2))
            return enCompare::Before;
        else if (Date1EqualsDate2(Date1, Date2))
            return enCompare::Equal;
        else
            return enCompare::After;
    }
    struct stPeriod {
        stDate StartDate;
        stDate EndDate;
    };
    bool isOverlap(stPeriod Period1, stPeriod Period2) {
        return (!(isDate1BeforeDate2(Period1.EndDate, Period2.StartDate) || isDate1AfterDate2(Period1.StartDate, Period2.EndDate)));
    }
    short PeriodLengthinDays(stPeriod Period) {
        return DiffBetweenTwoDates(Period.StartDate, Period.EndDate);
    }
    bool isDateinPeriod(stPeriod Period, stDate Date) {
        return (!(isDate1BeforeDate2(Date, Period.StartDate) || isDate1AfterDate2(Date, Period.EndDate)));
    }
    short CountOverlapDays(stPeriod Period1, stPeriod Period2) {
        short Count = 0;
        if (isOverlap(Period1, Period2)) {
            if (isDate1BeforeDate2(Period1.StartDate, Period2.StartDate))
                return Count -= (DiffBetweenTwoDates(Period1.EndDate, Period2.StartDate));
            else if (isDate1AfterDate2(Period1.StartDate, Period2.StartDate))
                return Count += (DiffBetweenTwoDates(Period1.StartDate, Period2.EndDate));

            /*short Length1 = PeriodLengthinDays(Period1);
            short Length2 = PeriodLengthinDays(Period2);
            if (Length1 < Length2) {
                for (short i = 0; i < Length1; i++) {
                    if (isDateinPeriod(Period2, Period1.StartDate))
                        Count++;
                    Period1.StartDate = increaseDateByOneDay(Period1.StartDate);
                }
            }
            else {
                for (short i = 0; i < Length1; i++) {
                    if (isDateinPeriod(Period1, Period2.StartDate))
                        Count++;
                    Period2.StartDate = increaseDateByOneDay(Period2.StartDate);
                }
            }*/
        }return Count;
    }
    bool isValidDate(stDate Date) {
        short Days = DaysOfMonth(Date.Year, Date.Month);
        return (Date.Day <= Days && Date.Day >= 1 && Date.Month <= 12 && Date.Month >= 1);
    }
    stDate StringToDate(string SDate) {
        stDate Date;
        Date.Day = stoi(String::SplitString(SDate, "/").at(0));
        Date.Month = stoi(String::SplitString(SDate, "/").at(1));
        Date.Year = stoi(String::SplitString(SDate, "/").at(2));
        return Date;
    }
    string DateToString(stDate Date) {
        vector <string> vText;
        vText.push_back(to_string(Date.Day));
        vText.push_back(to_string(Date.Month));
        vText.push_back(to_string(Date.Year));
        return String::JoinString(vText, "/");
    }
    string ReadStringDate(string Message)
    {
        string DateString;
        cout << Message << endl;
        getline(cin >> ws, DateString);
        return DateString;
    }
    string FormatDate(stDate Date, string Format = "dd/mm/yyyy") {
        string Formatted = "";
        Formatted = String::ReplaceWordinString(Format, "dd", to_string(Date.Day));
        Formatted = String::ReplaceWordinString(Formatted, "mm", to_string(Date.Month));
        Formatted = String::ReplaceWordinString(Formatted, "yyyy", to_string(Date.Year));
        return Formatted;
    }

}
