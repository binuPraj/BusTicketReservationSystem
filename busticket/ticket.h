#ifndef TICKET_H
#define TICKET_H
#include <iostream>
#include <cstring>
#include <string>
#include <ctime>
#include <iomanip>

#include "bus.h"
#include "utils.h"

using namespace std;

class Ticket
{
private:
    string name;
    string pnrNo;
    string date;
    string busNo;
    string route;
    string time;
    Bus bus;
    int booked[4];
    int bookNum;
    int Discount;
    int totalFare;
    long long phone;
    const Account* loggedInUser;

public:

    Ticket() : loggedInUser(nullptr) {
        for (int i = 0; i < 4; ++i) {
            booked[i] = 0;
        }
    }

    Ticket(const Account* acc) : loggedInUser(acc) {
        for (int i = 0; i < 4; ++i) {
            booked[i] = 0;
        }
    }
    friend class Bus;
    void generateTicket(const string& n, Bus b);
    void displayTicket();
    void bookTicket(const Account& loggedInUser);
    void cancelTicket();
    void showTicketsByPNR();
    void showAllTickets();
    void uniqueRoute();
    bool availableBuses(string rout);
    bool checkIfTicket(const Account& loggedInUser);

    void cancelUserTicket(const Account& loggedInUser);
    void showUserTicket(const Account& loggedInUser);
    void UserPNR(const Account& loggedInUser);
    void justView();
    void viewFeedback(const Account& loggedInUser);
    void giveFeedback(const Account& loggedInUser);
    void viewAdminFeedback();

    void setDate(int day, int month, int year) {
        date = (day < 10 ? "0" : "") + to_string(day) + "-" +
               (month < 10 ? "0" : "") + to_string(month) + "-" +
               to_string(year);
    }
    string setDate1(int day, int month, int year)
    {
      string date1 = (day < 10 ? "0" : "") + to_string(day) + "-" +
               (month < 10 ? "0" : "") + to_string(month) + "-" +
               to_string(year);
        return date1;
    }

    const string& getDate() const {     return date;}
    string getName() const {    return name;}
    string getPnrNo() const {   return pnrNo;}
    string getRoute() const {   return route; }
    string getBusNo() const {   return busNo; }
    string getTime() const  {   return time; }
    int getBookNum() const  {   return bookNum;}
    int getTotalFare() const {  return totalFare;}
    int getDiscount() const {   return Discount;}
    long long getPhone() const  {return phone;}
    // SETTERS
    void setRoute(const string &n)
    {
        if (!n.empty())
        {
            name=n;
        }
    }
    void writeTicketToFile()
    {
        ofstream outFile("ticket.dat", ios::app);
            outFile << name << " " << pnrNo << " " << busNo <<" "<< date << " "  << route <<" "<< phone <<" " << time << " " << bookNum << " "<< Discount << " " << totalFare ;
            for(int i=0;i<bookNum;i++)
            {
                outFile<< " " << booked[i] ;
            }
        outFile<< endl;
        outFile.close();
    }
    bool alreadyDate(string da,const Account& loggedInUser)
    {
        ifstream ticketFile("ticket.dat");
         while (ticketFile >> name >> pnrNo >> busNo >> date >> route >> phone >> time >> bookNum >> Discount >> totalFare)
        {
            for (int i = 0; i < bookNum; i++)
            {
                ticketFile >> booked[i];
            }
            if(name==loggedInUser.getUsername())
            {
                if(date==da)
                {
                    return true;
                }
            }
        }
        ticketFile.close();
    return false;
    }
};

#endif // !TICKET_H
