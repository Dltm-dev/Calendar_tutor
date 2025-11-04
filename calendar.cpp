#include<iostream>
using namespace std;

int getInt(int Low, int High){ // nhap 1 so trong doan [low, High]
    int val;
    while(true){
        cout<<"trong khoang gia tri ["<<Low<<","<<High<<"]: ";
        cin>>val;
        if(cin.fail()){
            cin.clear();
            cin.ignore(1000,'\n');
        }
        if(val<Low || val>High){
            cin.clear();
            cin.ignore(1000,'\n');
        }
        else{
            break;
        }
    }
return val;
}

int getIntime(float Low, float High){//nhập vào số giờ, phút mong muốn
    int val;
    while(true){
        cout<<"trong khoang gia tri ["<<Low<<","<<High<<"]:";
        cin>>val;
        if(cin.fail()){
            cin.clear();
            cin.ignore(1000,'\n');
        }
        if(val<=Low || val>=High){
            cin.clear();
            cin.ignore(1000,'\n');
        }
        else{
            break;
        }
    }
return val;
}

//co day/moth/year
//h:m:s
//day/month/year

int validDate(long &Day,long &Month,long &Year){ 
    //vì nhập từng biến nên xét điều kiện tháng rất khó nên xét điều kiện sẽ quay lại với từng trường hợp của tháng
    if(Month%2!=0 && Month==8){
        Day = getInt(1,31);
    }
    else if(Month!=2){
        Day = getInt(1,30);
    }
    else{
        if(Year%4==0){
            Day = getInt(1,29);
        }
        else{
            Day = getInt(1,28);
        }
    }
return Day,Month,Year;
}

void getDate(long &Day,long &Month,long &Year){//2 diem t1 vaf t2 tinh thoi diem giua khoang do
    do{
        Day = getInt(1,31);
        Month = getInt(1,12);
        Year = getInt(2000,2099);
    } while(!validDate(Day,Month,Year));
}

int setYear(long Year){//đặt năm thành số ngày
    float savYear,tongDayoY;
    for(int low;low<Year;low++){
        if(Year%4==0){
            savYear=366;
        }
        else{
            savYear=365;
        }
    tongDayoY += savYear;
    }
return tongDayoY;
}

int setMonth(long Day,long Month,long Year){//đặt tháng thành số ngày
    long savMonth,tongDayoM;
    for(int lowy;lowy<=Year;lowy++){
        for(int lowm;lowm<Month;lowm++){
            if(Month%2!=0){
                savMonth = 31;
            }
            else if(Month!=2){
                savMonth = 30;
            }
            else{
                if(Year%4==0){
                    savMonth = 29;
                }
                else{
                    savMonth = 28;
                }
            }
        }
    tongDayoM += savMonth;
    }
return tongDayoM;
}

int calDay(int Day,int Month,int Year){//xuất ra theo đơn vị là ngày
    float DayoMonth,DayoYear,tongDay;
    DayoMonth = setMonth(Day,Month,Year);
    DayoYear = setYear(Year);
    tongDay=DayoMonth + DayoYear + Day;
    return tongDay;
}//độ lớn số ngày đã có

void getTime(double &Hour,double &Minute,double &Second){
    do{
        Hour = getIntime(00,24);
        Minute = getIntime(00,60);
        Second = getIntime(00,60);
    }while(!true);//nếu sai thì quay lại nhập lại đúng thì xuất ra đáp án
}

int setTime(int Hour,int Minute,int Second){
    double savHour,savMinute;
    savHour=Hour*3600;
    savMinute=Minute*60;
    double savSecond=savHour+savMinute+Second;
    return savSecond;
}

int calTime(double Hour,double Minute,double Second){//xuất ra thời gian theo đơn vị là giây
    unsigned long result;
    result = setTime(Hour,Minute,Second);
    return result;
}  

void setDaytime(long Day,long Month,long Year,double &Hour){
    long Daycal = calDay(Day,Month,Year);
    Hour = Daycal*24;
}

void setHour(double &Hour,double Minute,double Second){
    Hour += Second/3600 + Minute/60;
}

int calExTime(long Day,long Month, long Year, double Hour,double Minute,double Second){//xuất ra thời gian theo đơn vị là giờ
    setHour(Hour,Minute,Second);
    long double tongHour = Hour;
    setDaytime(Day,Month,Year,Hour);
    tongHour += Hour;
    return tongHour;
}

int main(){
    long Day1,Month1,Year1;
    long Day2,Month2,Year2;
    double Hour1,Minute1,Second1;
    double Hour2,Minute2,Second2;
    getDate(Day1,Month1,Year1);
    getTime(Hour1,Minute1,Second1);
    getDate(Day2,Month2,Year2);
    getTime(Hour2,Minute2,Second2);
//bt tính số ngày giữa 2 thời điểm đã chọn ngày,tháng,năm
    long day1 = calDay(Day1,Month1,Year1);
    long day2 = calDay(Day2,Month2,Year2);
    long btwday = abs(day1-day2);
    cout<<"so ngay giua 2 thoi diem da chon la: "<<btwday<<endl;
//tính số giây giữa 2 thời gian đã chọn giờ,phút,giây
    double time1 = calTime(Hour1,Minute1,Second1);
    double time2 = calTime(Hour2,Minute2,Second2);
    double btwtime = abs(time1-time2);
    cout<<"so giay giua 2 thoi diem da chon la: "<<btwtime<<endl;
//tính số giờ giữa 2 thời điểm xác định biết giờ,phút,giây,ngày,tháng,năm
    long double taketime1 = calExTime(Day1,Month1,Year1,Hour1,Minute1,Second1);
    long double taketime2 = calExTime(Day2,Month2,Year2,Hour2,Minute2,Second2);
    long double btwtt = abs(taketime1 - taketime2);
    cout<<"so gio giua 2 thoi diem da chon la: "<<btwtt<<endl;
}

//bt tính số ngày giữa 2 thời điểm đã chọn ngày,tháng,năm
//tính số giây giữa 2 thời gian đã chọn giờ,phút,giây
//tính số giờ giữa 2 thời điểm xác định biết giờ,phút,giây,ngày,tháng,năm
