#include <iostream>
#include <string>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <vector>
#include <algorithm> // Added for std::sort

#include "Bus.h"
#include "utils.h"
#include "ticket.h"
using namespace std;

void Bus::_displayBusDetails(int y)
{   setcolor(0);
    setbkcolor(15);
    settextstyle(3, HORIZ_DIR, 3);
    char buffer[100];
        sprintf(buffer, " %s", getBusNo().c_str());
        outtextxy(25, y , buffer);

        sprintf(buffer, " %s", getRoute().c_str());
        outtextxy(245, y , buffer);

        string combined = getSourceTime() + "-" + getDestinationTime() ;
        sprintf(buffer, "%s", combined.c_str());
        outtextxy(470, y, buffer);

        sprintf(buffer, "%d", getMaxSeats());
        outtextxy(675, y , buffer);

        sprintf(buffer, "%d", getMaxSeats()- getNumSeats());
        outtextxy(890, y, buffer);

        sprintf(buffer, "%d", getBusFare());
        outtextxy(1075, y, buffer);
}

// Add a bus
void Bus::addBus()
{
    readimagefile("9.jpeg", 0, 0, length, breadth);
    bool busSaved = false;
    int button1_left = 545, button1_top = 169, button1_right = 839, button1_bottom = 237;
    int button2_left = 545, button2_top = 258, button2_right = 839, button2_bottom = 327;
    int button3_left = 545, button3_top = 351, button3_right = 839, button3_bottom = 417;
    int button4_left = 545, button4_top = 438, button4_right = 839, button4_bottom = 506;
    int button5_left = 545, button5_top = 530, button5_right = 839, button5_bottom = 599;
    int button6_left = 1095, button6_top = 651, button6_right = 1280, button6_bottom = 690;  // Save button
    int button0_left = 880, button0_top = 1, button0_right = 1280, button0_bottom = 67;     // Admin menu button

    POINT cursorPos;
    string fare,bNo;
    bool same=false;
    Bus();
    while (true)
        {
        convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {   textArea(button1_left, button1_top, button1_right, button1_bottom, LIGHTCYAN);
                captureAndDisplayText(button1_left, button1_top, button1_right, button1_bottom, bNo);
                ifstream inFile("buses.dat");
                while(!inFile.eof())
                    {   inFile>>busNo;
                        if(busNo==bNo)
                        {
                           setcolor(RED);
                            outtextxy(105, 135, "Bus Number already exists. Please enter a unique bus number.");
                            bNo.clear();
                            same=true;
                            break;
                        }
                        else{
                         busNo=bNo;
                         break;
                        }
                    }
                inFile.close();
                if(same)
                {   getch();
                    addBus();
                    break;
                }
            }
            else if (isInsideButton(button2_left, button2_top, button2_right, button2_bottom, cursorPos.x, cursorPos.y)) {
                textArea(button2_left, button2_top, button2_right, button2_bottom, LIGHTCYAN);
                captureAndDisplayText(button2_left, button2_top, button2_right, button2_bottom, route);
            }
            else if (isInsideButton(button3_left, button3_top, button3_right, button3_bottom, cursorPos.x, cursorPos.y)) {
                textArea(button4_left, button3_top, button3_right, button3_bottom, LIGHTCYAN);
                captureAndDisplayText(button3_left, button3_top, button3_right, button3_bottom, sourceTime);
            }
            else if (isInsideButton(button4_left, button4_top, button4_right, button4_bottom, cursorPos.x, cursorPos.y)) {
                textArea(button4_left, button4_top, button4_right, button4_bottom, LIGHTCYAN);
                captureAndDisplayText(button4_left, button4_top, button4_right, button4_bottom, destinationTime);
            }
            else if (isInsideButton(button5_left, button5_top, button5_right, button5_bottom, cursorPos.x, cursorPos.y))
            {
                textArea(button5_left, button5_top, button5_right, button5_bottom, LIGHTCYAN);
                captureAndDisplayText(button5_left, button5_top, button5_right, button5_bottom, fare);
                busFare = stoi(fare);
            }

            else if (isInsideButton(button6_left, button6_top, button6_right, button6_bottom, cursorPos.x, cursorPos.y) && !busSaved)
            {if(busNo.empty()||route.empty()||sourceTime.empty()||destinationTime.empty()||busFare==0)
                    {
                        outtextxy(105, 135, "Please fill all the details");
                        addBus();
                        break;
                    }
                    else
                    {
                        writeBusToFile();
                        setcolor(GREEN);
                        outtextxy(105, 135, "Bus Added Successfully");
                        busSaved = true;
                    }
            }
            else if (isInsideButton(button0_left, button0_top, button0_right, button0_bottom, cursorPos.x, cursorPos.y))
            {   admin_menu();
                break;
            }
        }
        delay(600);
    }
}
// Display all buses
void Bus::displayBuses()
{
    readimagefile("12.jpeg", 0, 0, length, breadth);
    POINT cursorPos;
    ifstream inFile("buses.dat");
        if (!inFile)
        {   settextstyle(3, HORIZ_DIR, 3);
            ofstream outFile("buses.dat");
            outtextxy(600,410,"NO BUSES");
            outFile.close();
            return;
        }
        int y=300;
        while(inFile >> busNo >> route >> sourceTime >> destinationTime >> busFare >>numSeats)
        {
            for (int i = 0; i < numSeats; i++)
            {
                inFile >> bookedSeatNum[i];
            }
        _displayBusDetails( y );
        y=y+50;
        }
        inFile.close();
    while (true)
    {
        convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON)) {
            if (isInsideButton(880, 1, 1280, 67, cursorPos.x, cursorPos.y)) {
                admin_menu();
                break;
            }
        }
    }
}
void Bus::displayBusDetailsByNo()
{   readimagefile("11.jpeg", 0, 0, length, breadth);
    int button1_left = 226, button1_top = 154, button1_right = 541, button1_bottom = 204;    //input bus num
    int button0_left = 880, button0_top = 1, button0_right = 1280, button0_bottom = 67;     // Admin menu button
    string input;
    int chk=0;
    while (true)
    {   convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {   textArea(button1_left, button1_top, button1_right, button1_bottom, LIGHTCYAN);
                captureAndDisplayText(button1_left, button1_top, button1_right, button1_bottom, input);
                    ifstream inFile("buses.dat");
                    if (!inFile)
                    {   setcolor(RED);
                        settextstyle(3, HORIZ_DIR, 3);
                        ofstream outFile("buses.dat");
                        outtextxy(600,410,"NO BUSES");
                        outFile.close();
                        return;
                    }

                    while(!inFile.eof())
                    {
                        inFile >> busNo >> route >> sourceTime >> destinationTime >> busFare;
                        if(busNo==input)
                        {
                             _displayBusDetails( 410 );
                            chk=1;
                             break;
                        }
                    }
                    inFile.close();
                    if(chk==0)
                    {
                        setcolor(RED);
                    settextstyle(3, HORIZ_DIR, 3);
                    outtextxy(450, 410, "Bus Number doesn't exist. Please enter valid one");
                    break;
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

void Bus::editBus()
{
    readimagefile("15.jpeg", 0, 0, length, breadth);
    ifstream inFile("buses.dat");
    ofstream tempFile("temp.dat");
    bool found = false;
    if (!inFile || !tempFile) {
        cout << "Error opening file.\n";
        return;
    }
    int button1_left = 531, button1_top = 169, button1_right = 939, button1_bottom = 241;    //input bus num
    int button0_left = 880, button0_top = 1, button0_right = 1280, button0_bottom = 67;     // Admin menu button
    string bNo,fare,r,st,dt;
    int f;
    while (true)
    {   convert(cursorPos);
        cout<<cursorPos.x<<" "<<cursorPos.y<<endl;
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {   textArea(button1_left, button1_top, button1_right, button1_bottom, LIGHTCYAN);
                captureAndDisplayText(button1_left, button1_top, button1_right, button1_bottom, bNo);
               while(inFile >> busNo >> route >> sourceTime >> destinationTime >> busFare >>numSeats)
                {
                    for (int i = 0; i < numSeats; i++)
                    {
                        inFile >> bookedSeatNum[i];
                    }
                            if (busNo == bNo)
                    {
                        found = true;
                              while(true)
                              {
                                if (GetAsyncKeyState(VK_LBUTTON))
                                {   convert(cursorPos);
                                    if (isInsideButton(542,347,940 ,411, cursorPos.x, cursorPos.y)) {
                                        textArea(542,347,941,411, LIGHTCYAN);
                                        captureAndDisplayText(542,347,941,411, r);
                                            if (!r.empty()) route=r;

                                    }
                                    else if (isInsideButton(542,425,940,489, cursorPos.x, cursorPos.y)) {
                                        textArea(542,425,940,489, LIGHTCYAN);
                                        captureAndDisplayText(542,425,940,489, st);
                                        if(!st.empty()) sourceTime = st;
                                    }
                                    else if (isInsideButton(542,503,940,565, cursorPos.x, cursorPos.y)) {
                                        textArea(542,503,940,565, LIGHTCYAN);
                                        captureAndDisplayText(542,503,940,565, dt);
                                          if(!dt.empty()) destinationTime=dt;
                                    }
                                    else if (isInsideButton(542,581,940,645, cursorPos.x, cursorPos.y)) {
                                        textArea(542,581,940,645, LIGHTCYAN);
                                        captureAndDisplayText(542,581,940,645, fare);
                                          if (!fare.empty()) busFare = stoi(fare);
                                    }
                                    else if (isInsideButton(1160, 535, 1280, 720, cursorPos.x, cursorPos.y))
                                    {   if(busNo.empty()||route.empty()||sourceTime.empty()||destinationTime.empty()||busFare==0)
                                        {
                                                setcolor(RED);
                                                settextstyle(3, HORIZ_DIR, 3);
                                                outtextxy(516, 273, "Please fill all the details.");
                                                continue;
                                        }
                                        else
                                        {setcolor(GREEN);
                                        settextstyle(3, HORIZ_DIR, 3);
                                        outtextxy(516, 273, "Bus edited successfully");
                                        break;
                                        }
                                    }
                                }
                              }
                        }
                tempFile << busNo << " " << route << " "<< sourceTime << " " << destinationTime << " " << busFare <<" "<< numSeats;
                for(int i=0;i<numSeats;i++)
                    {
                        tempFile << " " << bookedSeatNum[i];
                    }
                tempFile <<endl;
                }
                if (!found)
                {   setcolor(RED);
                    settextstyle(3, HORIZ_DIR, 3);
                    outtextxy(516, 1273, "Bus Number doesn't exist.Please enter the valid one.");
                    break;
                }
            inFile.close();
            tempFile.close();
            remove("buses.dat");
            rename("temp.dat", "buses.dat");
            }
            else if (isInsideButton(button0_left, button0_top, button0_right, button0_bottom, cursorPos.x, cursorPos.y))
            {   admin_menu();
                break;
            }
        }
    }
    delay(600);
}
void Bus::removeBus()
{
    readimagefile("16.jpg", 0, 0, length, breadth);
    string bNo;
    bool found = false;
    int button1_left = 537, button1_top = 294, button1_right = 943, button1_bottom = 366;    //input bus num
    int button0_left = 965, button0_top = 1, button0_right = 1280, button0_bottom = 70;     // Admin menu button
    while (true)
    {
        convert(cursorPos);
        cout << cursorPos.x << "   " << cursorPos.y << endl;
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {
                textArea(button1_left, button1_top, button1_right, button1_bottom, LIGHTCYAN);
                captureAndDisplayText(button1_left, button1_top, button1_right, button1_bottom, bNo);
                ifstream inFile("buses.dat");
                ofstream tempFile("temp.dat");
                if (!inFile || !tempFile) {
                    cout << "Error opening file.\n";
                    return;
                }
                while(inFile >> busNo >> route >> sourceTime >> destinationTime >> busFare >>numSeats)
                    {
                        for (int i = 0; i < numSeats; i++)
                        {
                            inFile >> bookedSeatNum[i];
                        }
                        if (busNo != bNo)
                        {
                            tempFile << busNo << " " << route << " "<< sourceTime << " " << destinationTime << " " << busFare <<" "<< numSeats;
                            for(int i=0;i<numSeats;i++)
                            {
                               tempFile << " " << bookedSeatNum[i];
                            }
                        tempFile << endl;
                        }
                        else {
                            found = true;
                        }
                    }
                inFile.close();
                tempFile.close();
                remove("buses.dat");
                rename("temp.dat", "buses.dat");

                if (found)
                {
                    setcolor(GREEN);
                    settextstyle(3, HORIZ_DIR, 3);
                    outtextxy(516, 389, "Bus deleted successfully");
                    getch();
                    continue;
                } else
                {
                    setcolor(RED);
                    settextstyle(3, HORIZ_DIR, 3);
                    outtextxy(500, 389, "Bus Number doesn't exist. Please enter valid one.");
                    getch(); // Wait for key press before retrying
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
void Bus::seatLayout()
{
    char seatText[5];
    int seatNumber = 1;
    int col,row,i;

    setfillstyle(SOLID_FILL, 0);
    for (i = 1; i <= 16; i++) // Front seats
    {
        col = (i - 1) % 8;
        row = (i - 1) / 8;
        x[i] = 150 + col * 60;
        y[i] = 300 + row * 60;
        bar(x[i], y[i], x[i] + 50, y[i] + 50);

        sprintf(seatText, "%d", seatNumber);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        outtextxy(x[i] + 50 / 2 - 5, y[i] + 50 / 2 - 5, seatText);
        seatNumber++;
    }
    x[17] = 570;
    y[17] = 420;
    seatNumber = 17;
    bar(x[17], y[17], x[17] +50, y[17] + 50);
    sprintf(seatText, "%d", seatNumber);
    outtextxy(x[17] + 50 / 2 - 5, y[17] + 50 / 2 - 5, seatText);
    for (int i = 1; i <= 14; i++)
    {
        col = (i - 1) % 7;
        row = (i - 1) / 7;
        x[17 + i] = 210 + col * 60;
        y[17 + i] =480 + row * 60;
        bar(x[17 + i], y[17 + i], x[17 + i] + 50, y[17 + i] + 50);
        seatNumber++;
        sprintf(seatText, "%d", seatNumber);
        outtextxy(x[17 + i] + 50 / 2 - 5, y[17 + i] +50 / 2 - 5, seatText);
    }
}
void Bus::markBooked()
{   char seatText[5];
   for (int i = 0; i < numSeats; i++)
    {
        int seat = bookedSeatNum[i];
        setfillstyle(SOLID_FILL, RED); // Color for booked seat
        if (seat <= 16)
        {
            bar(x[seat], y[seat], x[seat] + 50, y[seat] + 50);
        } else
        {
            bar(x[seat], y[seat], x[seat] + 50, y[seat] + 50);
        }
        sprintf(seatText, "%d", seat);
        outtextxy(x[seat] + 50 / 2 - 5, y[seat] + 50 / 2 - 5, seatText);
    }
    if (getNumSeats() > 32)
            {setcolor(RED);
            outtextxy(200, 250, "All seats booked");
            getch();
    }
}


