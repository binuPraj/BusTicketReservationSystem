#ifndef BUS_H
#define BUS_H

#include <iostream>
#include <windows.h>
#include <algorithm>
#include <vector>
#include <fstream>  // Added for file operations

using namespace std;
class Ticket;
// BUS CLASS
class Bus
{
private:
    // Variables
    int maxSeats;
    int busFare;
    string busNo, route, sourceTime, destinationTime;
    int numSeats;
    int bookedSeatNum[31];
public:
    // Constructor
    Bus()
    {
        busNo.clear();
        maxSeats = 31;
        busFare = 0;
        numSeats=0;
        route.clear();
        sourceTime.clear();
        destinationTime.clear();
        for (int i = 0; i < 31; i++)
        {   bookedSeatNum[i] = 0;
        }
    }
    // Parameterized Constructor
    Bus(const string &busNo, const string &source, const string &destination,
        const string &sourceTime, const string &destinationTime, int busFare)
        : busNo(busNo), route(route),
          sourceTime(sourceTime), destinationTime(destinationTime), busFare(busFare)
    {
        maxSeats = 31;
        numSeats=0;
        for (int i = 0; i < 31; i++)
        {
            bookedSeatNum[i] = 0;
        }
    }
    friend class Ticket;
    int x[32], y[32];

    void _displayBusDetails(int);
    void addBus();
    void displayBuses();
    void showAllBusNo();
    void displayBusDetailsByNo();
    void removeBus();
    void editBus();
    void seatLayout();
    void bookSeat(int Seat);
    void markBooked();

    string getBusNo() const { return busNo; }
    string getRoute() const { return route; }
    string getSourceTime() const { return sourceTime; }
    string getDestinationTime() const { return destinationTime; }
    int getMaxSeats() const { return maxSeats; }
    int getBusFare() const { return busFare; }
    int getNumSeats() const {return numSeats;}

    int getBookedSeatNum(int numSeats) const
    {for (int i = 0; i < numSeats; i++)
        {
            return bookedSeatNum[i];
        }
    }

    void setBusNo(const string &n)
    {
        if (!n.empty())
        {
            busNo = n;
        }
    }
    void setRoute(const string &r)
    {
        if (!r.empty())
        {
            route=r;
        }
    }
    void setSourceTime(const string &d)
    {
        if (!d.empty())         // Check if the string is not empty
        {
            sourceTime = d;     // Directly assign the string
        }
    }
    void setDestinationTime(const string &d)
    {
        if (!d.empty())
        {
            destinationTime = d;
        }
    }
    /*void setBookedSeatNum(int seatNum,int numSeats)
    {
    for (int i = numSeats; i < numSeats; i++)
        {
            bookedSeatNum[i] = seatNum;
            numSeats++;
            return;
        }
    }*/
    void setBusFare(int f)
    {
        if (f >= 0) // Ensure non-negative fare
            busFare = f;
    }
    void setNumSeats()
    {
        numSeats++;
    }

    bool isSeatBooked(const int bookedSeatNum[], int numSeats, int seat)
    {
        return find(bookedSeatNum, bookedSeatNum + numSeats, seat) != bookedSeatNum + numSeats;
    }

void writeBusToFile()
{   ofstream outFile("buses.dat", ios::app);
    outFile<< getBusNo() << " " << getRoute() << " "<< getSourceTime() << " " << getDestinationTime() << " " << getBusFare() << " " << getNumSeats();
    for(int i=0;i<numSeats;i++)
        {
           outFile << " " << bookedSeatNum[i];
        }
        outFile << "\n";
        outFile.close();
}

bool checkReserved(int seat)
{   bool reserved =false;
    for(int j=0;j<numSeats;j++)
    {
        if(bookedSeatNum[j]==seat)
            {
                reserved=true;
                break;
            }
    }
    return reserved;
}
};

#endif // BUS_H
