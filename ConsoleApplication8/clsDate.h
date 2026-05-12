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

class clsDate {
public:
    short day, month, year;
    /*clsDate StringToDate(string SDate);
    clsDate TodaysDate();
    string ConvertTotalDaysToDate(short NumOfDaysFromBeginning, short Y);*/
    clsDate() {
        time_t t = time(0);
        tm* now = localtime(&t);
        year = now->tm_year + 1900;
        month = now->tm_mon + 1;
        day = now->tm_mday;
    }
    clsDate(string Date) {
        clsDate temp = StringToDate(Date);
        day = temp.day;
        month = temp.month;
        year = temp.year;
    }
    clsDate(short day, short month, short year) {
        this->day = day;
        this->month = month;
        this->year = year;
    }
    clsDate(short day, short year) {
        this->day = StringToDate(ConvertTotalDaysToDate(day, year)).day;
        this->month = StringToDate(ConvertTotalDaysToDate(day, year)).month;
        this->year= StringToDate(ConvertTotalDaysToDate(day, year)).year;
    }

    string ArrOfDays[7] = { "Sun", "Mon", "Tue", "Wed", "Thur", "Fri", "Sat" };
    static  bool isLeapYear(short Year) {
        return (Year % 4 == 0 && Year % 100 != 0 || (Year % 400 == 0));
    }
    bool isLeapYear() {
        return isLeapYear(year);
    }
    static short DaysOfYear(short Year) {
        return (isLeapYear(Year)) ? 366 : 365;
    }
    short DaysOfYear() {
        return DaysOfYear(year);
    }
    static int HoursOfYear(short Year) {
        return DaysOfYear(Year) * 24;
    }
    int HoursOfYear() {
        return HoursOfYear(year);
    }
    static int MinOfYear(short Year) {
        return HoursOfYear(Year) * 60;
    }
    int MinOfYear() {
        return MinOfYear(year);
    }
    static int SecOfYear(short Year) {
        return MinOfYear(Year) * 60;
    }
    int SecOfYear() {
        return SecOfYear(year);
    }
    static short DaysOfMonth(short Year, short M) {
        return (isLeapYear(Year) && M == 2) ? 29 : (M == 2) ? 28 : (M == 4 || M == 6 || M == 9 || M == 11) ? 30 : 31;
    }
    short DaysOfMonth() {
        return DaysOfMonth(year, month);
    }
    static int HoursOfMonth(short Year, short M) {
        return DaysOfMonth(Year, M) * 24;
    }
    static string GetSystemDateTimeString()
    {
        //system datetime string
        time_t t = time(0);
        tm* now = localtime(&t);

        short Day, Month, Year, Hour, Minute, Second;

        Year = now->tm_year + 1900;
        Month = now->tm_mon + 1;
        Day = now->tm_mday;
        Hour = now->tm_hour;
        Minute = now->tm_min;
        Second = now->tm_sec;

        return (to_string(Day) + "/" + to_string(Month) + "/"
            + to_string(Year) + " - "
            + to_string(Hour) + ":" + to_string(Minute)
            + ":" + to_string(Second));

    }

    int HoursOfMonth() {
        return HoursOfMonth(year, month);
    }
    static int MinOfMonth(short Year, short M) {
        return HoursOfMonth(Year, M) * 60;
    }
    int MinOfMonth() {
        return MinOfMonth(year, month);
    }
    static int SecOfMonth(short Year, short M) {
        return MinOfMonth(Year, M) * 60;
    }
    int SecOfMonth() {
        return SecOfMonth(year, month);
    }
    static short WeekDayOrder(short D, short M, short Y) {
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
    void MonthCalender() {
        MonthCalender(month, year);
    }
    void YearCalender(short Y) {
        cout << setw(20) << "Calender - " << Y << endl << "------------------------------------------\n";
        for (int k = 1; k <= 12; k++) {
            MonthCalender(k, Y);
            cout << endl;
        }
    }
     void YearCalender() {
         YearCalender(year);
     }
     static string ConvertTotalDaysToDate(short NumOfDaysFromBeginnings, short Y) {
        short NumOfMonths = 1;
        short NumOfDays = NumOfDaysFromBeginnings;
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
    string ConvertTotalDaysToDate() {
        return ConvertTotalDaysToDate(NumOfDaysFromBeginning(year,month,day), year);
    }
    static string ConvertTotalDaysToDateAfterAdd(short NumOfDaysFromBeginning, short& DaysToAdd, short Y) {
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
    /*struct stDate {
        int Day;
        int Month;
        int Year;
    };*/
    static bool Date1EqualsDate2(clsDate Date1, clsDate Date2) {
        return (Date1.year == Date2.year && Date1.month == Date2.month && Date1.day == Date2.day);
    }
    bool Date1EqualsDate2(clsDate Date2) {
        return Date1EqualsDate2(*this, Date2);
    }
    static bool isLastDayinMonth(clsDate Date) {
        return (Date.day == DaysOfMonth(Date.year, Date.month)) ? true : false;
    }
    bool isLastDayinMonth() {
        return isLastDayinMonth(*this);
    }
    static bool isLastMonthinYear(clsDate Date) {
        return (Date.month == 12) ? true : false;
    }
    bool isLastMonthinYear() {
        return isLastMonthinYear(*this);
    }
    static clsDate increaseDateByOneDay(clsDate Date) {
        if (!isLastDayinMonth(Date))
            Date.day++;
        else {
            if (isLastDayinMonth(Date)) {
                if (isLastMonthinYear(Date)) {
                    Date.month = 1;
                    Date.year++;
                }
                else {
                    Date.month++;
                }Date.day = 1;
            }
        }return Date;
    }
     clsDate increaseDateByOneDay() {
         return increaseDateByOneDay(*this);
     }
     static bool isDate1BeforeDate2(clsDate Date1, clsDate Date2) {
        if (Date2.year > Date1.year)
            return true;
        else {
            if (Date2.year == Date1.year) {
                if (Date2.month > Date1.month)
                    return true;
                if (Date2.month == Date1.month) {
                    if (Date2.day > Date1.day)
                        return true;
                }
            }
        }
        return false;
    }
    bool isDate1BeforeDate2(clsDate Date2) {
        return isDate1BeforeDate2(*this, Date2);
    }
    static clsDate DecreaseDateByOneDay(clsDate& Date) {
        if (Date.day == 1) {
            if (Date.month == 1) {
                Date.month = 12;
                Date.year--;
            }
            else
                Date.month--;
            Date.day = DaysOfMonth(Date.year, Date.month);
        }
        else
            Date.day--;
        return Date;
    }
    clsDate DecreaseDateByOneDay() {
        return DecreaseDateByOneDay(*this);
    }
    static void SwapDates(clsDate& Date1, clsDate& Date2) {
        clsDate Temp;
        Temp.year = Date1.year;
        Temp.month = Date1.month;
        Temp.day = Date1.day;
        Date1.year = Date2.year;
        Date1.month = Date2.month;
        Date1.day = Date2.day;
        Date2.year = Temp.year;
        Date2.month = Temp.month;
        Date2.day = Temp.day;
    }
      void SwapDates(clsDate Date2) {
        SwapDates(*this, Date2);
    }
      static short DiffBetweenTwoDates(clsDate Date1, clsDate Date2, bool includeDay = false) {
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
     short DiffBetweenTwoDates(clsDate Date2) {
        return DiffBetweenTwoDates(*this, Date2);
    }
     static clsDate TodaysDate() {
        clsDate Date;
        time_t t = time(0);
        tm* now = localtime(&t);
        Date.year = now->tm_year + 1900;
        Date.month = now->tm_mon + 1;
        Date.day = now->tm_mday;
        return Date;
    }
     static short AgeinDays(clsDate Age) {
        return DiffBetweenTwoDates(Age, TodaysDate());
    }
    short AgeinDays( ) {
        return AgeinDays( *this);
    }
    static clsDate increaseDateByXDays(clsDate& Date, short DaysToAdd) {
        for (int i = 0; i < DaysToAdd; i++) {
            Date = increaseDateByOneDay(Date);
        }return Date;
    }
    void increaseDateByXDays(short DaysToAdd) {
         increaseDateByXDays(*this, DaysToAdd);
    }
    static clsDate increaseDateByOneWeek(clsDate& Date) {
        Date = increaseDateByXDays(Date, 7);
        return Date;
    }
    void increaseDateByOneWeek() {
         increaseDateByOneWeek(*this);
    }
    static clsDate increaseDateByXWeeks(clsDate& Date, short WeeksToAdd) {
        for (int i = 0; i < WeeksToAdd; i++) {
            Date = increaseDateByOneWeek(Date);
        }return Date;
    }
    void increaseDateByXWeeks(short WeeksToAdd) {
        *this= increaseDateByXWeeks(*this, WeeksToAdd);
    }
    static clsDate increaseDateByOneMonth(clsDate& Date) {
        Date = increaseDateByXDays(Date, DaysOfMonth(Date.year, Date.month));
        return Date;
    }
    clsDate increaseDateByOneMonth() {
        return increaseDateByOneMonth(*this);
    }
    static clsDate increaseDateByXMonths(clsDate& Date, short MonthsToAdd) {
        for (int i = 0; i < MonthsToAdd; i++) {
            Date = increaseDateByOneMonth(Date);
        }return Date;
    }
    clsDate increaseDateByXMonths(short MonthsToAdd) {
        return increaseDateByXMonths(*this, MonthsToAdd);
    }
    static clsDate increaseDateByOneYear(clsDate& Date) {
        Date.year++;
        return Date;
    }
    clsDate increaseDateByOneYear() {
        return increaseDateByOneYear(*this);
    }
    static clsDate increaseDateByXYears(clsDate& Date, short YearsToAdd) {
        for (int i = 0; i < YearsToAdd; i++) {
            Date = increaseDateByOneYear(Date);
        }return Date;
    }
    clsDate increaseDateByXYears(short YearsToAdd) {
        return increaseDateByXYears(*this, YearsToAdd);
    }
    static clsDate increaseDateByXYearsFaster(clsDate& Date, short YearsToAdd) {
        Date.year += YearsToAdd;
        return Date;
    }
    clsDate increaseDateByXYearsFaster(short YearsToAdd) {
        return increaseDateByXYearsFaster(*this, YearsToAdd);
    }
    static clsDate increaseDateByOneDecade(clsDate& Date) {
        Date = increaseDateByXYears(Date, 10);
        return Date;
    }
    clsDate increaseDateByOneDecade() {
        return increaseDateByOneDecade(*this);
    }
    static clsDate increaseDateByXDecades(clsDate& Date, short DecadesToAdd) {
        for (int i = 0; i < DecadesToAdd; i++) {
            Date = increaseDateByOneDecade(Date);
        }return Date;
    }
    clsDate increaseDateByXDecades(short DecadesToAdd) {
        return increaseDateByXDecades(*this,DecadesToAdd);
    }
    static clsDate increaseDateByXDecadesFaster(clsDate& Date, short DecadesToAdd) {
        Date.year += (DecadesToAdd * 10);
        return Date;
    }
    clsDate increaseDateByXDecadesFaster(short DecadesToAdd) {
        return increaseDateByXDecadesFaster(*this, DecadesToAdd);
    }
    static clsDate increaseDateByOneCentury(clsDate& Date) {
        Date = increaseDateByXDecadesFaster(Date, 10);
        return Date;
    }
    clsDate increaseDateByOneCentury() {
        return increaseDateByOneCentury(*this);
    }
    static clsDate increaseDateByOneMillennium(clsDate& Date) {
        Date = increaseDateByXDecades(Date, 100);
        return Date;
    }
    clsDate increaseDateByOneMillennium() {
        return increaseDateByOneMillennium(*this);
    }
    static clsDate DecreaseDateByXDays(clsDate& Date, short DaysToDecrease) {
        for (int i = 0; i < DaysToDecrease; i++) {
            Date = DecreaseDateByOneDay(Date);
        }return Date;
    }
    clsDate DecreaseDateByXDays(short DaysToDecrease) {
        return DecreaseDateByXDays(*this, DaysToDecrease);
    }
    static clsDate DecreaseDateByOneWeek(clsDate& Date) {
        Date = DecreaseDateByXDays(Date, 7);
        return Date;
    }
    clsDate DecreaseDateByOneWeek() {
        return DecreaseDateByOneWeek(*this);
    }
    static clsDate DecreaseDateByXWeeks(clsDate& Date, short WeeksToDecrease) {
        for (short i = 0; i < WeeksToDecrease; i++) {
            Date = DecreaseDateByOneWeek(Date);
        }return Date;
    }
    clsDate DecreaseDateByXWeeks(short WeeksToDecrease) {
        return DecreaseDateByXWeeks(*this, WeeksToDecrease);
    }
    static clsDate DecreaseDateByOneMonth(clsDate& Date) {
        Date = DecreaseDateByXDays(Date, DaysOfMonth(Date.year, Date.month));
        return Date;
    }
    clsDate DecreaseDateByOneMonth() {
        return DecreaseDateByOneMonth(*this);
    }
    static clsDate DecreaseDateByXMonths(clsDate& Date, short MonthsToDecrease) {
        for (int i = 0; i < MonthsToDecrease; i++) {
            Date = DecreaseDateByOneMonth(Date);
        }return Date;
    }
    clsDate DecreaseDateByXMonths(short MonthsToDecrease) {
        return DecreaseDateByXMonths(*this, MonthsToDecrease);
    }
    static clsDate DecreaseDateByOneYear(clsDate& Date) {
        Date = DecreaseDateByXMonths(Date, 12);
        return Date;
    }
    clsDate DecreaseDateByOneYear() {
        return DecreaseDateByOneYear(*this);
    }
    static clsDate DecreaseDateByXYears(clsDate& Date, short YearsToDecrease) {
        for (short i = 0; i < YearsToDecrease; i++) {
            Date = DecreaseDateByOneYear(Date);
        }return Date;
    }
    clsDate DecreaseDateByXYears(short YearsToDecrease) {
        return DecreaseDateByXYears(*this, YearsToDecrease);
    }
    static clsDate DecreaseDateByXYearsFaster(clsDate& Date, short YearsToDecrease) {
        Date.year -= YearsToDecrease;
        return Date;
    }
    clsDate DecreaseDateByXYearsFaster(short YearsToDecrease) {
        return DecreaseDateByXYearsFaster(*this, YearsToDecrease);
    }
    static clsDate DecreaseDateByOneDecade(clsDate& Date) {
        Date = DecreaseDateByXYearsFaster(Date, 10);
        return Date;
    }
    clsDate DecreaseDateByOneDecade() {
        return DecreaseDateByOneDecade(*this);
    }
    static clsDate DecreaseDateByXDecades(clsDate& Date, short DecadesToDecrease) {
        for (short i = 0; i < DecadesToDecrease; i++) {
            Date = DecreaseDateByOneDecade(Date);
        }return Date;
    }
    clsDate DecreaseDateByXDecades(short DecadesToDecrease) {
        return DecreaseDateByXDecades(*this, DecadesToDecrease);
    }
    static clsDate DecreaseDateByXDecadesFaster(clsDate& Date, short DecadesToDecrease) {
        Date.year -= (DecadesToDecrease * 10);
        return Date;
    }
    clsDate DecreaseDateByXDecadesFaster(short DecadesToDecrease) {
        return DecreaseDateByXDecadesFaster(*this, DecadesToDecrease);
    }
    static clsDate DecreaseDateByOneCentury(clsDate& Date) {
        Date = DecreaseDateByXDecades(Date, 10);
        return Date;
    }
    clsDate DecreaseDateByOneCentury() {
        return DecreaseDateByOneCentury(*this);
    }
    static clsDate DecreaseDateByOneMillennium(clsDate& Date) {
        Date = DecreaseDateByXDecades(Date, 100);
        return Date;
    }
    clsDate DecreaseDateByOneMillennium() {
        return DecreaseDateByOneMillennium(*this);
    }
    static void PrintDate(clsDate Date) {
        cout << Date.day << "/" << Date.month << "/" << Date.year << endl;
    }
    void PrintDate() {
        PrintDate(*this);
    }
    static short NumOfDaysFromBeginning(short Y, short M, short D) {
        short TotalDays = 0;
        for (int i = 1; i < M; i++) {
            TotalDays += DaysOfMonth(Y, i);
        }return TotalDays + D;
    }
    short NumOfDaysFromBeginning() {
        return NumOfDaysFromBeginning(year, month, day);
    }
    static short WeekDayOrder(clsDate& Date) {
        return WeekDayOrder(Date.day, Date.month, Date.year);
    }
    static bool isEndOfWeek(clsDate Date) {
        short Day = WeekDayOrder(Date);
        return (Day == 6) ? true : false;
    }
    bool isEndOfWeek() {
        return isEndOfWeek(*this);
    }
    static bool isWeekEnd(clsDate Date) {
        short Day = WeekDayOrder(Date);
        return(Day == 7 || Day == 1) ? true : false;
    }
    bool isWeekEnd() {
        return isWeekEnd(*this);
    }
    static bool isBusinessDay(clsDate Date) {
        short Day = WeekDayOrder(Date);
        short Arr[5] = { 2,3,4,5,6 };
        for (short& i : Arr) {
            if (i == Day)
                return true;
        }return false;
    }
    bool isBusinessDay() {
        return isBusinessDay(*this);
    }
    static short DaysUntilTheEndOfWeek(clsDate Date) {
        short Day = WeekDayOrder(Date);
        short Count = 0;
        while (Day != 6) {
            Count++;
            Day++;
        }return Count;
    }
    short DaysUntilTheEndOfWeek() {
        return DaysUntilTheEndOfWeek(*this);
    }
    static short DaysUntilTheEndOfMonth(clsDate& Date) {
        short Day = Date.day;
        short Count = 0;
        while (Day != DaysOfMonth(Date.year, Date.month)) {
            Count++;
            Day++;
        }return Count;
    }
    short DaysUntilTheEndOfMonth() {
        return DaysUntilTheEndOfMonth(*this);
    }
    static short DaysUntilTheEndOfYear(clsDate Date) {
        short Count = 0;
        while (Date.month <= 12) {
            Count += DaysUntilTheEndOfMonth(Date);
            Date.month++;
        }return Count;
    }
    short DaysUntilTheEndOfYear() {
        return DaysUntilTheEndOfYear(*this);
    }
    static short CalculateVacationDays(clsDate DateFrom, clsDate DateTo) {
        short Count = 0;
        while (isDate1BeforeDate2(DateFrom, DateTo)) {
            DateFrom = increaseDateByOneDay(DateFrom);
            if (isBusinessDay(DateFrom))
                Count++;
        }return Count;
    }
    short CalculateVacationDays(clsDate DateTo) {
        return CalculateVacationDays(*this, DateTo);
    }
    static clsDate VacationReturnDate(clsDate DateFrom, short VacationDays) {
        short Count = 0;
        while (Count < VacationDays) {
            DateFrom = increaseDateByOneDay(DateFrom);
            if (isBusinessDay(DateFrom))
                Count++;
        }return DateFrom;
    }
    clsDate VacationReturnDate(short VacationDays) {
        return VacationReturnDate(*this, VacationDays);
    }
    static  bool isDate1AfterDate2(clsDate Date1, clsDate Date2) {
        return (isDate1BeforeDate2(Date1, Date2) || Date1EqualsDate2(Date1, Date2)) ? false : true;
    }
    enum enCompare { Before = -1, Equal = 0, After = 1 };
    static enCompare CompareDates(clsDate Date1, clsDate Date2) {
        if (isDate1BeforeDate2(Date1, Date2))
            return enCompare::Before;
        else if (Date1EqualsDate2(Date1, Date2))
            return enCompare::Equal;
        else
            return enCompare::After;
    }
    /*struct stPeriod {
        stDate StartDate;
        stDate EndDate;
    };*/
    class clsPeriod {
    public:
        clsDate& StartDate;
        clsDate& EndDate;
        clsPeriod(clsDate start, clsDate end) : StartDate(start), EndDate(end) {}

    };
     static bool isOverlap(clsPeriod Period1, clsPeriod Period2) {
        return (!(isDate1BeforeDate2(Period2.EndDate, Period1.StartDate) || isDate1AfterDate2(Period1.StartDate, Period2.EndDate)));
    }
     static short PeriodLengthinDays(clsPeriod Period) {
        return DiffBetweenTwoDates(Period.StartDate,Period.EndDate);
    }
     static bool isDateinPeriod(clsPeriod Period, clsDate Date) {
        return (!(isDate1BeforeDate2(Date, Period.StartDate) || isDate1AfterDate2(Date, Period.EndDate)));
    }
     bool isDateinPeriod(clsPeriod Period1) {
        return isDateinPeriod(Period1);
    }
    static short CountOverlapDays(clsPeriod Period1, clsPeriod Period2) {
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
    static bool isValidDate(clsDate Date) {
        short Days = DaysOfMonth(Date.year, Date.month);
        return (Date.day <= Days && Date.day >= 1 && Date.month <= 12 && Date.month >= 1);
    }
    bool isValidDate() {
        return isValidDate(*this);
    }
    static clsDate StringToDate(string SDate) {
        clsDate Date;
        Date.day = stoi(String::SplitString(SDate, "/").at(0));
        Date.month = stoi(String::SplitString(SDate, "/").at(1));
        Date.year = stoi(String::SplitString(SDate, "/").at(2));
        return Date;
    }
    /*clsDate StringToDate(string SDate) {
        return StringToDate(SDate);
    }*/
    static string DateToString(clsDate Date) {
        vector <string> vText;
        vText.push_back(to_string(Date.day));
        vText.push_back(to_string(Date.month));
        vText.push_back(to_string(Date.year));
        return String::JoinString(vText, "/");
    }
    static string ReadStringDate(string Message)
    {
        string DateString;
        cout << Message << endl;
        getline(cin >> ws, DateString);
        return DateString;
    }
     static string FormatDate(clsDate Date, string Format = "dd/mm/yyyy") {
        string Formatted = "";
        Formatted = String::ReplaceWordinString(Format, "dd", to_string(Date.day));
        Formatted = String::ReplaceWordinString(Formatted, "mm", to_string(Date.month));
        Formatted = String::ReplaceWordinString(Formatted, "yyyy", to_string(Date.year));
        return Formatted;
    }
     string FormatDate() {
         return FormatDate(*this);
     }
};

