#include <graphics.h>
#include <iostream>
#include <fstream>
#include <conio.h>
#include <string>
#include <windows.h>
#include <vector>
#include <algorithm>
#include "Bus.cpp"
#include "ticket.cpp"
#include "utils.h"

using namespace std;
void admin_menu()
{   Bus b;
    Ticket t;
    Account A;
    readimagefile("7.jpeg", 0, 0, length, breadth);
    int button1_left = 140, button1_top = 192, button1_right = 478, button1_bottom = 283;
    int button2_left = 702, button2_top = 187, button2_right = 1045, button2_bottom = 275;
    int button3_left = 140, button3_top = 347, button3_right = 478, button3_bottom = 438;
    int button4_left = 707, button4_top = 347, button4_right = 1045, button4_bottom = 441;
    int button5_left = 143, button5_top = 515, button5_right = 476, button5_bottom = 605;
    int button6_left = 706, button6_top = 515, button6_right = 1047, button6_bottom = 606;

    int button0_left = 966, button0_top = 1, button0_right = 1280, button0_bottom = 68;   //logout page
    string username, password;
    while (true)
    {
        convert(cursorPos);
        cout<<cursorPos.x<<"   "<<cursorPos.y<<endl;
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {
            	b.addBus();
            	break;
            }
            else if (isInsideButton(button2_left, button2_top, button2_right, button2_bottom, cursorPos.x, cursorPos.y)) {
                viewBus();
                break;
            }
            else if (isInsideButton(button3_left, button3_top, button3_right, button3_bottom, cursorPos.x, cursorPos.y)) {
               b.editBus();
               break;
            }
           else if (isInsideButton(button4_left, button4_top, button4_right, button4_bottom, cursorPos.x, cursorPos.y)) {
                displaytickets();
                break;
            }
            else if (isInsideButton(button5_left, button5_top, button5_right, button5_bottom, cursorPos.x, cursorPos.y)) {
                  b.removeBus();
                  break;
            }
            else if (isInsideButton(button6_left, button6_top, button6_right, button6_bottom, cursorPos.x, cursorPos.y)) {
                t.cancelTicket();
                break;
            }
            else if (isInsideButton(5,590,100,680, cursorPos.x, cursorPos.y)) {
                t.viewAdminFeedback();
                break;
            }
            else if (isInsideButton(1000,590,1270,680, cursorPos.x, cursorPos.y)) {
               A.loggedUsers();
                break;
            }
            else if (isInsideButton(button0_left, button0_top, button0_right, button0_bottom, cursorPos.x, cursorPos.y))
            {
                admin_logout();
                break;
            }
        }
        delay(200);
    }
}

void user_menu(const Account& loggedInUser)
{   Bus b;
    Ticket t(&loggedInUser);
    readimagefile("18.jpeg", 0, 0, length, breadth);
    int button1_left = 140, button1_top = 194, button1_right = 477, button1_bottom = 285;
    int button2_left = 704, button2_top = 188, button2_right = 1042, button2_bottom = 278;
    int button3_left = 140, button3_top = 347, button3_right = 477, button3_bottom = 438;
    int button4_left = 709, button4_top = 347, button4_right = 1049, button4_bottom = 438;

    int button0_left = 967, button0_top = 1, button0_right = 1279, button0_bottom = 69;   //logout page
    string username, password;
    while (true)
    {
        convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {
            	t.bookTicket(loggedInUser);
            	break;
            }

            else if (isInsideButton(button2_left, button2_top, button2_right, button2_bottom, cursorPos.x, cursorPos.y))
            {
                 t.showUserTicket(loggedInUser);
                 break;
            }
            else if (isInsideButton(button3_left, button3_top, button3_right, button3_bottom, cursorPos.x, cursorPos.y)) {
                 t.cancelUserTicket(loggedInUser);
                break;
            }
            else if (isInsideButton(button4_left, button4_top, button4_right, button4_bottom, cursorPos.x, cursorPos.y))
            {
                optionFeedback(loggedInUser);
                break;
            }
            else if (isInsideButton(button0_left, button0_top, button0_right, button0_bottom, cursorPos.x, cursorPos.y))
            {
                user_logout(loggedInUser);
                break;
            }

        }
        delay(200);
    }
}

void user_option1()
{   Ticket t;
    readimagefile("14.jpeg", 0, 0, length, breadth);
    int button3_left = 1078, button3_top = 1, button3_right = 1278, button3_bottom = 55;
    string username, password;
    while (true)
    {
        convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(60,361,353,458,cursorPos.x, cursorPos.y))
            {
                user_register();
                break;
            }
			else if (isInsideButton(916,364,1214,456, cursorPos.x, cursorPos.y))
            {
               user_login();
               break;
            }
            else if (isInsideButton(465,557,787,651, cursorPos.x, cursorPos.y))
            {
               t.justView();
               break;
            }
            else if (isInsideButton(button3_left, button3_top, button3_right, button3_bottom, cursorPos.x, cursorPos.y))
            {
               choose_role();
               break;
            }

        }
        delay(500);
    }
}

void optionFeedback(const Account& loggedInUser)
{   Ticket t;
    readimagefile("31.jpeg", 0, 0, length, breadth);
    int button0_left = 1078, button0_top = 1, button0_right = 1278, button0_bottom = 55;
    string username, password;
    while (true)
    {
        convert(cursorPos);

        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(27,326,427,439, cursorPos.x, cursorPos.y))
            {
                t.viewFeedback(loggedInUser);
                break;
            }
			else if (isInsideButton(855,325,1252,439, cursorPos.x, cursorPos.y))
            {
               t.giveFeedback(loggedInUser);
               break;
            }
            else if (isInsideButton(button0_left, button0_top, button0_right, button0_bottom, cursorPos.x, cursorPos.y))
            {
               user_menu(loggedInUser);
               break;
            }

        }
        delay(500);
    }
}

void Account::loggedUsers()
{
    int y = 0;
    int userCount = 0;
    int x=81;
    char buffer[50];
    char countBuffer[10];
     setcolor(0);
    setbkcolor(15);
    settextstyle(3, HORIZ_DIR, 3);
    readimagefile("40.jpg", 0, 0, 1280, 720);
    ifstream file("user.dat");
    if (!file)
	{
        outtextxy(600, 400, "NO USERS YET");
    }
	else
	{
        while (file >> username >> password)
		{
            userCount++;
            sprintf(buffer, "%s", getUsername().c_str());
            outtextxy(x,285+ y, buffer);
            y =y+ 68;
            if(userCount%6==0)
            {
                x=x+313;
                y=0;
            }
        }
        file.close();
        sprintf(countBuffer, "%d", userCount);
        outtextxy(1100, 230, countBuffer);
    }
    while (true)
    {
        convert(cursorPos);
        cout<<cursorPos.x<<" "<<cursorPos.y <<endl;
        if (GetAsyncKeyState(VK_LBUTTON)) {
            if (isInsideButton(966, 1, 1280, 68, cursorPos.x, cursorPos.y)) {
                admin_menu();
                break;
            }
        }
        delay(500);
    }
}
int main()
{
    initwindow(length, breadth, "Bus Ticket Reservation System");
    start_page();
    closegraph();
    return 0;
}
