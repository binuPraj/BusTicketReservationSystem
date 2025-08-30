#include <iostream>
#include <string>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <set>
#include <utility>
#include <graphics.h>

#include "ticket.h"
#include "bus.h"
#include "utils.h"
using namespace std;

void Ticket::generateTicket(const string& n, Bus b)
{
    name = n;
    busNo = b.getBusNo();
    route = b.getRoute();
    time = b.getSourceTime() + "-" + b.getDestinationTime();
    pnrNo=generatePNR(99999).c_str();
}

bool isValidDate(int day, int month, int year);
string getCurrentDate();

void Ticket::uniqueRoute()
{   int y=0;
    Bus b;
    setcolor(0);
    setbkcolor(15);
    settextstyle(3, HORIZ_DIR, 3);
    char buffer[15];
    set<string> uniqueRoutes;
    ifstream inFile("buses.dat");
    while (inFile >> b.busNo >> b.route >> b.sourceTime >> b.destinationTime >> b.busFare >> b.numSeats)
    {
        for (int i = 0; i < b.numSeats; i++)
        {
            inFile >> b.bookedSeatNum[i];
        }
       uniqueRoutes.insert(b.route);
    }
   for (const auto& r : uniqueRoutes)
    {
          sprintf(buffer,"%s",r.c_str());
          outtextxy(600,200+y,buffer);
          y=y+40;
    }
    inFile.close();
}
bool Ticket::availableBuses(string rout)
{   bool routefound=false;
    int y1=0;
    Bus b;
    char buffer[10];
    setcolor(0);
    setbkcolor(15);
    settextstyle(3, HORIZ_DIR, 3);
    ifstream inFile("buses.dat");
    while (inFile >> b.busNo >> b.route >> b.sourceTime >> b.destinationTime >> b.busFare >> b.numSeats)
    {
        for (int i = 0; i < b.numSeats; i++)
        {
            inFile >> b.bookedSeatNum[i];
        }
        if(b.getRoute()==rout)
           {
               sprintf(buffer,"%s",b.getBusNo().c_str());
               outtextxy(600,200+y1,buffer);
               y1=y1+40;
               routefound=true;
           }
    }
    return routefound;
    inFile.close();
}
void Ticket::bookTicket(const Account& loggedInUser)
{
    string rout, bNo, n, d, m, y, phn;

    int chk = 0, j = 0, day, month, year, i, Seats;
    bool book = false;
    bool found = false;
    bool routefound=false;

    Bus b;
    char buffer[15];
    readimagefile("27.jpeg", 0, 0, length, breadth);
    uniqueRoute();
    while (true)
    {
        convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(560, 639, 875, 690, cursorPos.x, cursorPos.y))
            {
                textArea(560, 639, 875, 690, LIGHTCYAN);
                captureAndDisplayText(560, 639, 875, 690, rout);
                break;
            }
            else if (isInsideButton(966, 0, 1280, 67, cursorPos.x, cursorPos.y))
            {
                user_menu(loggedInUser);
                return;
            }
        }
    }

    ofstream ticketFile("ticket.dat", ios::app);
    ofstream tempFile("temp.dat");
    ifstream inFile("buses.dat");

    readimagefile("19.jpeg", 0, 0, length, breadth);
    routefound=availableBuses(rout);
    if(!routefound)
    {
        setcolor(RED);
        outtextxy(105, 135, "Please enter an existing route.");
        getch();
        bookTicket(loggedInUser);
    }
        while (true)
        {
            convert(cursorPos);
            if (GetAsyncKeyState(VK_LBUTTON))
            {
                if (isInsideButton(560, 639, 875, 690, cursorPos.x, cursorPos.y))
                {
                    textArea(560, 639, 875, 690, LIGHTCYAN);
                    captureAndDisplayText(560, 639, 875, 690, bNo);
                    break;
                }
                else if (isInsideButton(966, 0, 1280, 67, cursorPos.x, cursorPos.y))
                {
                    user_menu(loggedInUser);
                    return;
                }
            }
        }
        while (inFile >> b.busNo >> b.route >> b.sourceTime >> b.destinationTime >> b.busFare >> b.numSeats)
        {
            for (int i = 0; i < b.numSeats; i++)
            {
                inFile >> b.bookedSeatNum[i];
            }
            if (b.getBusNo() == bNo)
            {
                readimagefile("20.jpeg", 0, 0, length, breadth);
                b.seatLayout();
                b.markBooked();
                setfillstyle(SOLID_FILL, WHITE);
                while (true)
                {
                    convert(cursorPos);
                    if (GetAsyncKeyState(VK_LBUTTON))
                    {
                        if (isInsideButton(340, 100, 675, 166, cursorPos.x, cursorPos.y))
                        {
                            textArea(340, 100, 675, 166, LIGHTCYAN);
                            captureAndDisplayText(340, 100, 675, 166, n);
                            bookNum = stoi(n);
                            if (bookNum > 4)
                            {
                                setcolor(RED);
                                outtextxy(250, 135, "You can only book up to 4 seats");
                                getch();
                                continue;
                            }
                            break;
                        }
                        else if (isInsideButton(1000, 650, 1280, 720, cursorPos.x, cursorPos.y))
                        {
                            return;
                        }
                    }
                }
            int seatsBooked = 0;
                while (seatsBooked < bookNum)
                {
                    convert(cursorPos);
                    if (GetAsyncKeyState(VK_LBUTTON))
                    {
                        for (int seatNum = 1; seatNum <= 31; ++seatNum)
                        {
                            if (isInsideButton(b.x[seatNum], b.y[seatNum], b.x[seatNum] + 50, b.y[seatNum] + 50, cursorPos.x, cursorPos.y))
                            {
                                if (b.checkReserved(seatNum))
                                {
                                    //setcolor(RED);
                                    //outtextxy(250, 135, "This seat is already reserved");
                                    break;
                                }
                                else
                                {
                                    b.bookedSeatNum[b.numSeats] = seatNum;
                                    b.numSeats++;
                                    booked[seatsBooked] = seatNum;
                                    seatsBooked++;
                                    setfillstyle(SOLID_FILL, GREEN);
                                    bar(b.x[seatNum], b.y[seatNum], b.x[seatNum] + 50, b.y[seatNum] + 50);
                                    char ch[3];
                                    sprintf(ch,"%d",seatNum);
                                    outtextxy(b.x[seatNum] + 50 / 2 - 5, b.y[seatNum] + 50 / 2 - 5, ch);
                                    break;
                                }
                            }
                        }
                    }
                }
                while(true)
                {   convert(cursorPos);
                    if (GetAsyncKeyState(VK_LBUTTON))
                        { if(isInsideButton(1000,600,1280,720,cursorPos.x, cursorPos.y))
                            {
                                break;
                            }
                        else if (isInsideButton(966,0,1280,67,cursorPos.x, cursorPos.y))
                            {   user_menu(loggedInUser);
                                return;
                            }
                        }
                }
                readimagefile("21.jpeg", 0, 0, length, breadth);
                setfillstyle(SOLID_FILL, WHITE);
                while (true)
                {
                    convert(cursorPos);
                    if (GetAsyncKeyState(VK_LBUTTON))
                    {
                        if (isInsideButton(540, 237, 838, 310, cursorPos.x, cursorPos.y))
                        {
                            textArea(540, 237, 838, 310, LIGHTCYAN);
                            captureAndDisplayText(540, 237, 838, 310, n);
                        }
                        else if (isInsideButton(540, 337, 838, 410, cursorPos.x, cursorPos.y))
                        {
                            textArea(540, 337, 838, 410, LIGHTCYAN);
                            captureAndDisplayText(540, 337, 838, 410, phn);
                            phone = stoll(phn);
                        }
                        else if (isInsideButton(540, 437, 838, 510, cursorPos.x, cursorPos.y))
                        {
                        textArea(540, 437, 838, 510, LIGHTCYAN);
                        captureAndDisplayText(540, 437, 838, 510, d);
                        day = stoi(d);
                        }
                        else if (isInsideButton(540, 534, 838, 608, cursorPos.x, cursorPos.y))
                        {
                            textArea(540, 534, 838, 608, LIGHTCYAN);
                            captureAndDisplayText(540, 534, 838, 608, m);
                            month = stoi(m);
                        }
                        else if (isInsideButton(540, 635, 838, 690, cursorPos.x, cursorPos.y))
                        {
                            textArea(540, 635, 838, 690, LIGHTCYAN);
                            captureAndDisplayText(540, 635, 838, 690, y);
                            year = stoi(y);
                        }
                        else if (isInsideButton(1096, 653, 1280, 720, cursorPos.x, cursorPos.y))
                        {   string da;
                            da=setDate1(day,month,year);
                            if (n.empty() || day == 0 || month == 0 || year == 0)
                            {
                                setcolor(RED);
                                outtextxy(350, 200, "Please fill all the fields correctly.");
                                getch();
                                continue;
                            }
                            else if (phn.length() != 10)
                            {
                                setcolor(RED);
                                outtextxy(350, 200, "The phone number must have 10 digits.");
                                getch();
                                continue;
                            }
                            else if (!isValidDate(day, month, year))
                            {
                                setcolor(RED);
                                outtextxy(350, 200, "The date is invalid. (You can only book tickets within 4 days.");
                                getch();
                                continue;
                            }
                            else if(alreadyDate(da,loggedInUser))
                            {
                                setcolor(RED);
                                outtextxy(350, 200, "U have already booked for this date.Please select other dates.");
                                getch();
                                continue;
                            }
                            else
                            {
                                found = true;
                                setDate(day, month, year);
                                route = b.getRoute();
                                busNo = b.getBusNo();
                                time = b.getSourceTime() + "-" + b.getDestinationTime();

                                int z;
                                if (bookNum == 1)
                                {
                                    Discount = 0;
                                    totalFare = b.getBusFare();
                                }
                                else if (bookNum == 2)
                                {
                                    z = 2 * b.getBusFare();
                                    Discount = 5;
                                    totalFare = z - (Discount *z ) / 100;
                                }
                                else if (bookNum == 3)
                                {
                                    z = 3 * b.getBusFare();
                                    Discount = 8;
                                    totalFare = z - (Discount* z )/ 100 ;
                                }
                                else
                                {
                                    z = 4 * b.getBusFare();
                                    Discount = 10;
                                    totalFare = z - (Discount * z)/ 100;
                                }
                                book = true;
                                break;
                            }
                        }
                        else if (isInsideButton(966, 0, 1280, 67, cursorPos.x, cursorPos.y))
                        {
                            return;
                        }
                    }
                }
                break;
            }

            tempFile << b.getBusNo() << " " << b.getRoute() << " " << b.getSourceTime() << " " << b.getDestinationTime() << " " << b.getBusFare() << " " << b.getNumSeats();
            for (int i = 0; i < b.numSeats; i++)
            {
                tempFile << " " << b.bookedSeatNum[i];
            }
            tempFile << endl;
        }
            if (book)
            {
                generateTicket(n, b);
                writeTicketToFile();
                setcolor(GREEN);
                outtextxy(400, 200, "Ticket booked Successfully");
                displayTicket();
            }

        tempFile << b.getBusNo() << " " << b.getRoute() << " " << b.getSourceTime() << " " << b.getDestinationTime() << " " << b.getBusFare() << " " << b.getNumSeats();
        for (int i = 0; i < b.numSeats; i++)
        {
            tempFile << " " << b.bookedSeatNum[i];
        }
        tempFile << endl;
            //inFile.seekg(0,ios::cur);
        while (inFile >> b.busNo >> b.route >> b.sourceTime >> b.destinationTime >> b.busFare >> b.numSeats)
        {
            for (int i = 0; i < b.numSeats; i++)
            {
                inFile >> b.bookedSeatNum[i];
            }
                tempFile << b.getBusNo() << " " << b.getRoute() << " " << b.getSourceTime() << " " << b.getDestinationTime() << " " << b.getBusFare() << " " << b.getNumSeats();
                for (int i = 0; i < b.numSeats; i++)
                {
                    tempFile << " " << b.bookedSeatNum[i];
                }
                tempFile << endl;
        }
    inFile.close();
    tempFile.close();
    ticketFile.close();
    remove("buses.dat");
    rename("temp.dat", "buses.dat");

    if (!found)
    {
        setcolor(RED);
        outtextxy(105, 135, "Please enter an existing bus number.");
        getch();
        bookTicket(loggedInUser);
    }
    while (true)
    {
        convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(965,1,1280,70, cursorPos.x, cursorPos.y))
            {
                user_menu(loggedInUser);
                return;
            }
        }
    }
}

void Ticket::UserPNR(const Account& loggedInUser)
{
    setcolor(0);
    setbkcolor(15);
    settextstyle(3, HORIZ_DIR, 3);
    char buffer[10];
    int  y=0;
    ifstream ticketFile("ticket.dat");
    while (ticketFile >> name >> pnrNo >> busNo >> date >> route >> phone >> time >> bookNum >> Discount >> totalFare)
    {
        for (int i = 0; i < bookNum; i++)
        {
            ticketFile >> booked[i];
        }
        if (name == loggedInUser.getUsername())
        {
             sprintf(buffer,"%s", pnrNo.c_str());
             outtextxy(600,200+y,buffer);
             y=y+40;
        }
    }
}
bool Ticket::checkIfTicket(const Account& loggedInUser)
{
    ifstream ticketFile("ticket.dat");
    while (ticketFile >> name >> pnrNo >> busNo >> date >> route >> phone >> time >> bookNum >> Discount >> totalFare)
    {
        for (int i = 0; i < bookNum; i++)
        {
            ticketFile >> booked[i];
        }
        if (name == loggedInUser.getUsername())
        {
            return true;
        }
    }
    ticketFile.close();
    return false;

}

void Ticket::showUserTicket(const Account& loggedInUser)
{
    setcolor(0);
    setbkcolor(15);
    settextstyle(3, HORIZ_DIR, 3);
    char buffer[100];
    string pn;
    int chk=1;

    if(checkIfTicket(loggedInUser))
    {   readimagefile("37.jpeg", 0, 0, length, breadth);
        UserPNR(loggedInUser);
        while (true)
        {   convert(cursorPos);
            cout<<cursorPos.x<<"   "<<cursorPos.y<<endl;
            if (GetAsyncKeyState(VK_LBUTTON))
            {
                if (isInsideButton(501,547,799,617, cursorPos.x, cursorPos.y))
                {   textArea(501,547,799,617, LIGHTCYAN);
                    captureAndDisplayText(501,547,799,617, pn);
                        ifstream ticketFile("ticket.dat");
                        if (!ticketFile)
                        {   setcolor(RED);
                            settextstyle(3, HORIZ_DIR, 3);
                            ofstream outFile("buses.dat");
                            outtextxy(600,410,"NO TICKETS");
                            ticketFile.close();
                            return;
                        }
                          while(ticketFile >> name >> pnrNo >> busNo >> date>> route >> phone >> time >> bookNum >> Discount >> totalFare)
                        {
                            for (int i = 0; i < bookNum; i++)
                            {
                                ticketFile >> booked[i];
                            }
                            if(pnrNo==pn)
                            {
                                 displayTicket();
                                 chk=1;
                                 break;
                            }
                        }
                        ticketFile.close();
                        if(chk==0)
                        {
                        setcolor(RED);
                        settextstyle(3, HORIZ_DIR, 3);
                        outtextxy(450, 410, "The ticket with that PNR number doesn't exist.");
                        continue;
                        }
                }
                else if (isInsideButton(880,1,1280,274, cursorPos.x, cursorPos.y))
                {   user_menu(loggedInUser);
                    break;
                }
            }
        }
    }
    else
    {
        readimagefile("30.jpeg", 0, 0, length, breadth);
        while (true)
        {
            convert(cursorPos);
            cout<<cursorPos.x<<"   "<<cursorPos.y<<endl;
            if (GetAsyncKeyState(VK_LBUTTON))
            {
                if (isInsideButton(485, 299, 797, 369, cursorPos.x, cursorPos.y))
                {
                    bookTicket(loggedInUser);
                    break;
                }
                else if (isInsideButton(966, 0, 1280, 67, cursorPos.x, cursorPos.y))
                {
                    user_menu(loggedInUser);
                    break;
                }
            }
        }
    }
}


void Ticket::displayTicket()
{   readimagefile("24.jpeg", 0, 0, length, breadth);
    setcolor(0);
    setbkcolor(15);
    settextstyle(3, HORIZ_DIR, 3);
    char buffer[100];
        sprintf(buffer, " %s", getName().c_str());
        outtextxy(281, 187, buffer);

        sprintf(buffer, " %s", getPnrNo().c_str());
        outtextxy(281,255, buffer);

        sprintf(buffer, "%11lld", getPhone());
        outtextxy(281, 310, buffer);
        cout<<getPhone();

        sprintf(buffer, "%s", getBusNo().c_str());
        outtextxy(281,372 , buffer);

        sprintf(buffer, "%s", getDate().c_str());
        outtextxy(281,431, buffer);

        sprintf(buffer, "%s", getRoute().c_str());
        outtextxy(281,493 , buffer);

        sprintf(buffer, "%s", getTime().c_str());
        outtextxy(281,554 , buffer);

        sprintf(buffer, "%d", getDiscount());
        outtextxy(281, 616, buffer);

        sprintf(buffer, "%d", getTotalFare());
        outtextxy(281,670, buffer);

        sprintf(buffer, "%d", getBookNum());
        outtextxy(933, 340 , buffer);

        int i=0;
    for(int k=0; k< getBookNum();k++)
    {
        sprintf(buffer, "%d", booked[k]);
        outtextxy(933+i, 427 , buffer);
        i=i+30;
    }
}

void Ticket::justView()
{
    string rout, bNo;
    bool found=false;
    bool routefound=false;
    Bus b;
    char buffer[15];
    readimagefile("27.jpeg", 0, 0, length, breadth);
    uniqueRoute();
    while (true)
    {
        convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(560, 639, 875, 690, cursorPos.x, cursorPos.y))
            {
                textArea(560, 639, 875, 690, LIGHTCYAN);
                captureAndDisplayText(560, 639, 875, 690, rout);
                break;
            }
            else if (isInsideButton(966, 0, 1280, 67, cursorPos.x, cursorPos.y))
            {
                user_option1();
                return;
            }
        }
    }
    readimagefile("19.jpeg", 0, 0, length, breadth);
    routefound=availableBuses(rout);
    if(!routefound)
    {
        setcolor(RED);
        outtextxy(105, 135, "Please enter an existing route.");
        getch();
        user_option1();
        return;
    }
        while (true)
        {
            convert(cursorPos);
            if (GetAsyncKeyState(VK_LBUTTON))
            {
                if (isInsideButton(560, 639, 875, 690, cursorPos.x, cursorPos.y))
                {
                    textArea(560, 639, 875, 690, LIGHTCYAN);
                    captureAndDisplayText(560, 639, 875, 690, bNo);
                    break;
                }
                else if (isInsideButton(966, 0, 1280, 67, cursorPos.x, cursorPos.y))
                {
                    user_option1();
                    return;
                }
            }
        }
    ifstream inFile("buses.dat");
    while (inFile >> b.busNo >> b.route >> b.sourceTime >> b.destinationTime >> b.busFare >> b.numSeats)
    {
        for (int i = 0; i < b.numSeats; i++)
        {
            inFile >> b.bookedSeatNum[i];
        }
        if (b.getBusNo() == bNo)
        {
            readimagefile("29.jpeg", 0, 0, length, breadth);
            b.seatLayout();
            b.markBooked();
            found=true;
            break;
        }
    }
    if (!found)
    {
        setcolor(RED);
        outtextxy(105, 135, "Please enter an existing bus number.");
        getch();
        justView();
    }
    while (true)
    {
        convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(527, 93, 630, 141, cursorPos.x, cursorPos.y))
            {
                user_option1();
                break;
            }
            else if (isInsideButton(966, 0, 1280, 67, cursorPos.x, cursorPos.y))
            {
                user_option1();
                return;
            }
        }
    }
}

void displaytickets()
{   Ticket t;
    readimagefile("25.jpeg", 0, 0, length, breadth);
    int button0_left = 967, button0_top = 1, button0_right = 1279, button0_bottom = 69;   //logout page
    POINT cursorPos;
    while (true)
    {
        convert(cursorPos);
        cout<<cursorPos.x<<"   "<<cursorPos.y<<endl;
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(839,333,1239,445, cursorPos.x, cursorPos.y))
            {
            	t.showTicketsByPNR  ();
            	break;
            }
            else if (isInsideButton(37,324,430,440, cursorPos.x, cursorPos.y))
            {
               t.showAllTickets();
                 break;
            }
            else if (isInsideButton(button0_left, button0_top, button0_right, button0_bottom, cursorPos.x, cursorPos.y))
            {
                admin_menu();
                break;
            }
        }
    }
}

void Ticket::showTicketsByPNR()
{ readimagefile("23.jpeg", 0, 0, length, breadth);
    int button1_left = 491, button1_top = 202, button1_right = 790, button1_bottom = 274;    //input pnr num
    int button0_left = 880, button0_top = 1, button0_right = 1280, button0_bottom = 67;     // admin menu button
    string pn;
    int chk=0;
    while (true)
    {   convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {   textArea(button1_left, button1_top, button1_right, button1_bottom, LIGHTCYAN);
                captureAndDisplayText(button1_left, button1_top, button1_right, button1_bottom, pn);
                    ifstream ticketFile("ticket.dat");
                    if (!ticketFile)
                    {   setcolor(RED);
                        settextstyle(3, HORIZ_DIR, 3);
                        ofstream outFile("buses.dat");
                        outtextxy(600,410,"NO TICKETS");
                        ticketFile.close();
                        return;
                    }

                    while(ticketFile >> name >> pnrNo >> busNo >> date>> route >> phone >> time >> bookNum >> Discount >> totalFare)
                    {
                        for (int i = 0; i < bookNum; i++)
                        {
                            ticketFile >> booked[i];
                        }
                        if(pnrNo==pn)
                        {
                             displayTicket();
                             chk=1;
                             break;
                        }
                    }
                    ticketFile.close();
                    if(chk==0)
                    {
                    setcolor(RED);
                    settextstyle(3, HORIZ_DIR, 3);
                    outtextxy(450, 410, "The ticket with that PNR number doesn't exist.");
                    continue;
                    }
            }
            else if (isInsideButton(button0_left, button0_top, button0_right, button0_bottom, cursorPos.x, cursorPos.y))
            {   admin_menu();
                break;
            }
        }
    }
        delay(600);
}

void Ticket::showAllTickets()
{
    readimagefile("26.jpeg", 0, 0, length, breadth);
    POINT cursorPos;
    ifstream ticketFile("ticket.dat");
        if (!ticketFile)
        {   settextstyle(3, HORIZ_DIR, 3);
            ofstream ticketFile("ticket.dat");
            outtextxy(600,410,"NO TICKETS");
            ticketFile.close();
            return;
        }
        int y=255;
        while(ticketFile >> name >> pnrNo >> busNo >> date>> route >> phone >> time >> bookNum >> Discount >> totalFare)
        {   for (int i = 0; i < bookNum; i++)
            {
                ticketFile >> booked[i];
            }
            setcolor(0);
            setbkcolor(15);
            settextstyle(3, HORIZ_DIR, 3);
            char buffer[100];
                sprintf(buffer, " %s", getName().c_str());
                outtextxy(25, y, buffer);

                sprintf(buffer, " %s", getPnrNo().c_str());
                outtextxy(160, y, buffer);

                sprintf(buffer, "%11lld", getPhone());
                outtextxy(312, y, buffer);

                sprintf(buffer, "%s", getBusNo().c_str());
                outtextxy(553, y, buffer);

                sprintf(buffer, "%s", getDate().c_str());
                outtextxy(737, y, buffer);

                sprintf(buffer, "%s", getRoute().c_str());
                outtextxy(899, y, buffer);

                int i=0;
            for(int k=0; k< getBookNum();k++)
            {
                sprintf(buffer, "%d", booked[k]);
                outtextxy(1120+i, y , buffer);
                i=i+30;
            }
        y=y+50;
        }
    ticketFile.close();
    while (true)
    {   convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON)) {
            if (isInsideButton(880, 1, 1280, 67, cursorPos.x, cursorPos.y)) {
                admin_menu();
                break;
            }
        }
    }
}

void Ticket::cancelTicket()
{
    readimagefile("28.jpeg", 0, 0, length, breadth);
    string pnr;
    bool found = false;
    Bus b;
    string bN;
    int seat[4];
    int n;
    int button1_left = 537, button1_top = 294, button1_right = 943, button1_bottom = 366;    //input pnr num
    int button0_left = 965, button0_top = 1, button0_right = 1280, button0_bottom = 70;     // Admin menu button
    while (true)
    {
        convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {
                textArea(button1_left, button1_top, button1_right, button1_bottom, LIGHTCYAN);
                captureAndDisplayText(button1_left, button1_top, button1_right, button1_bottom, pnr);
                ifstream ticketFile("ticket.dat");
                ofstream tempFile("temp.dat");
                if (!ticketFile || !tempFile)
                {
                    cout << "Error opening file.\n";
                    return;
                }

                while(ticketFile >> name >> pnrNo >> busNo >> date >> route >> phone >> time >> bookNum >> Discount >> totalFare)
                {
                    for (int i = 0; i < bookNum; i++)
                    {
                        ticketFile >> booked[i];
                    }

                    if (pnrNo != pnr)
                    {
                        tempFile << name << " " << pnrNo << " " << busNo << " " << date << " " << route << " " << phone << " " << time << " " << bookNum << " " << Discount << " " << totalFare;
                        for(int i = 0; i < bookNum; i++)
                        {
                            tempFile << " " << booked[i];
                        }
                        tempFile << endl;
                    }
                    else
                    {
                        found = true;
                        bN = busNo;
                        n = bookNum;
                        for(int i = 0; i < n; i++)
                        {
                            seat[i] = booked[i];
                        }
                    }
                }
                ticketFile.close();
                tempFile.close();
                remove("ticket.dat");
                rename("temp.dat", "ticket.dat");

                // Handling the buses.dat file
                ifstream inFile("buses.dat");
                ofstream temp1File("temp1.dat");
                if (!inFile || !temp1File)
                {
                    cout << "Error opening file.\n";
                    return;
                }

                while(inFile >> b.busNo >> b.route >> b.sourceTime >> b.destinationTime >> b.busFare >> b.numSeats)
                {
                    for (int i = 0; i < b.numSeats ; i++)
                    {
                        inFile >> b.bookedSeatNum[i];
                    }

                    temp1File << b.busNo << " " << b.route << " " << b.sourceTime << " " << b.destinationTime << " " << b.busFare << " ";

                    if (b.busNo == bN)
                    {
                        for (int i = 0; i < n; i++)
                        {
                            for (int j = 0; j < b.numSeats+n; j++)
                            {
                                if (seat[i] == b.bookedSeatNum[j])
                                {
                                    for (int k = j; k < b.numSeats - 1; k++)
                                    {
                                        b.bookedSeatNum[k] = b.bookedSeatNum[k + 1];
                                    }
                                    b.numSeats--;
                                    break;
                                }
                            }
                        }
                        temp1File << b.numSeats;
                        for (int i = 0; i < b.numSeats; i++)
                        {
                            temp1File << " " << b.bookedSeatNum[i];
                        }
                    }
                    else
                    {
                        temp1File << b.numSeats;
                        for (int i = 0; i < b.numSeats; i++)
                        {
                            temp1File << " " << b.bookedSeatNum[i];
                        }
                    }
                    temp1File << endl;
                }
                inFile.close();
                temp1File.close();
                remove("buses.dat");
                rename("temp1.dat", "buses.dat");

                if (found)
                {
                    setcolor(GREEN);
                    settextstyle(3, HORIZ_DIR, 3);
                    outtextxy(516, 389, "Ticket deleted successfully");
                    getch();
                    continue;
                }
                else
                {
                    setcolor(RED);
                    settextstyle(3, HORIZ_DIR, 3);
                    outtextxy(500, 389, "Ticket doesn't exist. Please enter valid one.");
                    getch();
                    continue;
                }
            }
            else if (isInsideButton(button0_left, button0_top, button0_right, button0_bottom, cursorPos.x, cursorPos.y))
            {
                admin_menu();
                getch();
                break;
            }
        }
        delay(600);
    }
}

void Ticket::cancelUserTicket(const Account& loggedInUser)
{
    setcolor(0);
    setbkcolor(15);
    settextstyle(3, HORIZ_DIR, 3);
    char buffer[100];
    string pnr;
     Bus b;
    string bN;
    int seat[4];
    int n;
    bool found=false;
    readimagefile("39.jpeg", 0, 0, length, breadth);
    if(checkIfTicket(loggedInUser))
    {
        UserPNR(loggedInUser);
        while (true)
        {   convert(cursorPos);
            cout<<cursorPos.x<<"   "<<cursorPos.y<<endl;
            if (GetAsyncKeyState(VK_LBUTTON))
            {
            if (isInsideButton(501,547,799,617, cursorPos.x, cursorPos.y))
             {  textArea(501,547,799,617, LIGHTCYAN);
                captureAndDisplayText(501,547,799,617, pnr);
                ifstream ticketFile("ticket.dat");
                ofstream tempFile("temp.dat");
                if (!ticketFile || !tempFile)
                {
                    cout << "Error opening file.\n";
                    return;
                }
                while(ticketFile >> name >> pnrNo >> busNo >> date >> route >> phone >> time >> bookNum >> Discount >> totalFare)
                {
                    for (int i = 0; i < bookNum; i++)
                    {
                        ticketFile >> booked[i];
                    }

                    if (pnrNo != pnr)
                    {
                        tempFile << name << " " << pnrNo << " " << busNo << " " << date << " " << route << " " << phone << " " << time << " " << bookNum << " " << Discount << " " << totalFare;
                        for(int i = 0; i < bookNum; i++)
                        {
                            tempFile << " " << booked[i];
                        }
                        tempFile << endl;
                    }
                    else
                    {
                        found = true;
                        bN = busNo;
                        n = bookNum;
                        for(int i = 0; i < n; i++)
                        {
                            seat[i] = booked[i];
                        }
                    }
                }
                ticketFile.close();
                tempFile.close();
                remove("ticket.dat");
                rename("temp.dat", "ticket.dat");

                ifstream inFile("buses.dat");
                ofstream temp1File("temp1.dat");
                if (!inFile || !temp1File)
                {
                    cout << "Error opening file.\n";
                    return;
                }

                while(inFile >> b.busNo >> b.route >> b.sourceTime >> b.destinationTime >> b.busFare >> b.numSeats)
                {
                    for (int i = 0; i < b.numSeats ; i++)
                    {
                        inFile >> b.bookedSeatNum[i];
                    }

                    temp1File << b.busNo << " " << b.route << " " << b.sourceTime << " " << b.destinationTime << " " << b.busFare << " ";

                    if (b.busNo == bN)
                    {
                        for (int i = 0; i < n; i++)
                        {
                            for (int j = 0; j < b.numSeats+n; j++)
                            {
                                if (seat[i] == b.bookedSeatNum[j])
                                {
                                    for (int k = j; k < b.numSeats - 1; k++)
                                    {
                                        b.bookedSeatNum[k] = b.bookedSeatNum[k + 1];
                                    }
                                    b.numSeats--;
                                    break;
                                }
                            }
                        }
                        temp1File << b.numSeats;
                        for (int i = 0; i < b.numSeats; i++)
                        {
                            temp1File << " " << b.bookedSeatNum[i];
                        }
                    }
                    else
                    {
                        temp1File << b.numSeats;
                        for (int i = 0; i < b.numSeats; i++)
                        {
                            temp1File << " " << b.bookedSeatNum[i];
                        }
                    }
                    temp1File << endl;
                }
                inFile.close();
                temp1File.close();
                remove("buses.dat");
                rename("temp1.dat", "buses.dat");

                if (found)
                {
                    setcolor(GREEN);
                    settextstyle(3, HORIZ_DIR, 3);
                    outtextxy(516, 389, "Ticket deleted successfully");
                    getch();
                    continue;
                }
                else
                {
                    setcolor(RED);
                    settextstyle(3, HORIZ_DIR, 3);
                    outtextxy(500, 389, "Ticket doesn't exist. Please enter valid one.");
                    getch();
                cancelUserTicket(loggedInUser);
                break;
                }
            }
            else if (isInsideButton(880,1,1280,274, cursorPos.x, cursorPos.y))
                {   user_menu(loggedInUser);
                    break;
                }
            }
        }
    }
    else
    {
        setcolor(RED);
        settextstyle(3, HORIZ_DIR, 3);
        outtextxy(500, 389, "You haven't booked yet.");
        user_menu(loggedInUser);
    }
}


void Ticket::giveFeedback(const Account& loggedInUser)
{   string n;
    string feed;
    char feedback[200];
    char name[10];
    ofstream outFile("feedback.dat",ios::app);
    readimagefile("32.jpeg", 0, 0, length, breadth);
    settextstyle(3, HORIZ_DIR, 3);
    while (true)
    {
        convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(533,273,1090,349, cursorPos.x, cursorPos.y))
            {
                textArea(533,273,1090,349, LIGHTCYAN);
                captureAndDisplayText(533,273,1090,349, n);

            }
            else if (isInsideButton(533,373,1090,612, cursorPos.x, cursorPos.y))
            {
                textArea(533,373,1090,612, LIGHTCYAN);
                captureAndDisplayChar(533,373,1090,612, feed);
            }
            else if (isInsideButton(968,661, 1280, 720, cursorPos.x, cursorPos.y))
            {   if(!(n.empty() && feed.empty()))
                {   strcpy(feedback, feed.c_str());
                    strcpy(name,n.c_str());
                    outFile<< name << " " <<feedback << endl;
                    outFile.close();
                    setcolor(GREEN);
                    outtextxy(533,200,"Thank you for your feedback");
                    getch();
                    optionFeedback(loggedInUser);
                    break;
                }
                else
                {   setcolor(RED);
                    outtextxy(533,200,"Please kindly fill all the details.");
                    getch();
                    giveFeedback(loggedInUser);
                    break;
                }

            }
            else if (isInsideButton(965, 1, 1280, 70, cursorPos.x, cursorPos.y))
            {
                optionFeedback(loggedInUser);
                break;
            }
        }
    }
}

void Ticket::viewFeedback(const Account& loggedInUser)
{
    int feedbackPerPage = 5;
    int currentPage = 0;
    std::vector<std::string> feedbackList;

    // Load feedback from the file
    std::ifstream inFile("feedback.dat");
    std::string line;
    while (getline(inFile, line)) {
        feedbackList.push_back(line);
    }
    inFile.close();

    int totalPages = (feedbackList.size() + feedbackPerPage - 1) / feedbackPerPage;

    while (true) {

        if (currentPage == 0) {
            readimagefile((char*)"34.jpeg", 0, 0, length, breadth);  // First image
        } else if (currentPage == totalPages - 1) {
            readimagefile((char*)"36.jpeg", 0, 0, length, breadth);  // Last image
        } else {
            readimagefile((char*)"35.jpeg", 0, 0, length, breadth);  // Middle image
        }

        settextstyle(3, HORIZ_DIR, 3);
        setcolor(BLACK);

        for (int i = 0; i < feedbackPerPage && (currentPage * feedbackPerPage + i) < feedbackList.size(); ++i)
        {
            string feedbackEntry = feedbackList[currentPage * feedbackPerPage + i];
            size_t separatorPos = feedbackEntry.find(" ");

            if (separatorPos != std::string::npos) {
                string name = feedbackEntry.substr(0, separatorPos);
                string feedback = feedbackEntry.substr(separatorPos + 1);

                int x = 63;
                int y = 192 + i * 100;

                outtextxy(x, y, (char*)name.c_str());
                outtextxy(x+182, y, (char*)feedback.c_str());
            }
        }

        if (GetAsyncKeyState(VK_LBUTTON))
        {
            convert(cursorPos);
            cout<<cursorPos.x<<"   "<<cursorPos.y<<endl;
            if (isInsideButton(965, 1, 1280, 70, cursorPos.x, cursorPos.y))
            {
                optionFeedback(loggedInUser);  // Back
                break;
            } else if (isInsideButton(968, 661, 1280, 720, cursorPos.x, cursorPos.y) && currentPage < totalPages - 1)
            {
                currentPage++;            // Next
            } else if (isInsideButton(1, 661, 968, 720, cursorPos.x, cursorPos.y) && currentPage > 0)
            {
                currentPage--;           // Previous
            }
        }

        delay(100);  \
    }
}

void Ticket::viewAdminFeedback()
{
    int feedbackPerPage = 5;
    int currentPage = 0;
    std::vector<std::string> feedbackList;

    // Load feedback from the file
    std::ifstream inFile("feedback.dat");
    std::string line;
    while (getline(inFile, line)) {
        feedbackList.push_back(line);
    }
    inFile.close();

    int totalPages = (feedbackList.size() + feedbackPerPage - 1) / feedbackPerPage;

    while (true) {

        if (currentPage == 0) {
            readimagefile((char*)"34.jpeg", 0, 0, length, breadth);  // First image
        } else if (currentPage == totalPages - 1) {
            readimagefile((char*)"36.jpeg", 0, 0, length, breadth);  // Last image
        } else {
            readimagefile((char*)"35.jpeg", 0, 0, length, breadth);  // Middle image
        }

        settextstyle(3, HORIZ_DIR, 3);
        setcolor(BLACK);

        for (int i = 0; i < feedbackPerPage && (currentPage * feedbackPerPage + i) < feedbackList.size(); ++i)
        {
            string feedbackEntry = feedbackList[currentPage * feedbackPerPage + i];
            size_t separatorPos = feedbackEntry.find(" ");

            if (separatorPos != std::string::npos) {
                string name = feedbackEntry.substr(0, separatorPos);
                string feedback = feedbackEntry.substr(separatorPos + 1);

                int x = 63;
                int y = 192 + i * 100;

                outtextxy(x, y, (char*)name.c_str());
                outtextxy(x+182, y, (char*)feedback.c_str());
            }
        }

        if (GetAsyncKeyState(VK_LBUTTON))
        {
            convert(cursorPos);
            cout<<cursorPos.x<<"   "<<cursorPos.y<<endl;
            if (isInsideButton(965, 1, 1280, 70, cursorPos.x, cursorPos.y))
            {
                admin_menu();  // Back
                break;
            } else if (isInsideButton(968, 661, 1280, 720, cursorPos.x, cursorPos.y) && currentPage < totalPages - 1)
            {
                currentPage++;            // Next
            } else if (isInsideButton(1, 661, 968, 720, cursorPos.x, cursorPos.y) && currentPage > 0)
            {
                currentPage--;           // Previous
            }
        }

        delay(100);
    }
}


