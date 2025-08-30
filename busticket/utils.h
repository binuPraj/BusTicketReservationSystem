#ifndef UTILS_H
#define UTILS_H

#include <cstdlib>
#include <string>
#include <ctime>
#include<graphics.h>
#include<windows.h>

using namespace std;

POINT cursorPos;
int length = 1280, breadth = 720;

class Account
{
private:
    string username;
    string password;

public:
    Account() : username(""), password("") {}
    Account(const string& user, const string& pass) : username(user), password(pass) {}

    string getUsername() const { return username; }
    string getPassword() const { return password; }
    void loggedUsers();

    static Account* loginUser(const string& user)
    {
        ifstream inFile("user.dat");
        string Username, Password;
        while (inFile >> Username >> Password) {
            if (Username == user)
            {
                inFile.close();
                return new Account(user, Password); // Return a pointer to the logged-in user's account
            }
        }
        inFile.close();
        return nullptr;
    }

    bool checkCredentials(const string &user, const string &pass)
    {
        ifstream file("user.dat");
        if (!file.is_open())
        {
            return false;
        }

        string fileUsername, filePassword;
        while (file >> fileUsername >> filePassword) {
            if (fileUsername == user && filePassword == pass) {
                return true;
            }
        }

        return false;
    }

    void saveToFile()
    {
        ofstream outfile("user.dat", ios::app);
        outfile << username << " " << password << endl;
        outfile.close();
    }

    bool checkUsername(const string &user)
    {
        ifstream file("user.dat");
        if (!file.is_open()) {
            cerr << "Unable to open file";
            return false;
        }

        string fileUsername, filePassword;
        while (file >> fileUsername >> filePassword) {
            if (fileUsername == user)
            {
                return true;
            }
        }

        return false;
    }

    bool StrongPassword(const string& password)
    {
        if (password.length() < 8)
        {
            outtextxy(748, 511 - 44 , "Password must be at least 8 characters long.");
            return false;
        }
        bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;
        for (char ch : password)
        {
            hasUpper = hasUpper || isupper(ch);
            hasLower = hasLower || islower(ch);
            hasDigit = hasDigit || isdigit(ch);
            hasSpecial = hasSpecial || ispunct(ch);
        }
        if (!hasUpper)
        {
            outtextxy(748, 511 - 44 , "Password must contain at least one uppercase letter.");
        }
        if (!hasLower)
        {
            outtextxy(748 , 511 - 44 , "Password must contain at least one lowercase letter.");
        }
        if (!hasDigit)
        {
            outtextxy(748, 511 - 44 , "Password must contain at least one digit.");
        }
        if (!hasSpecial)
        {
            outtextxy(748, 511 - 44 , "Password must contain at least one special character.");
        }
        return hasUpper && hasLower && hasDigit && hasSpecial;
    }

};

void convert(POINT &cursorPos)
{
    GetCursorPos(&cursorPos);
    ScreenToClient(GetForegroundWindow(), &cursorPos);
}

bool isInsideButton(int left, int top, int right, int bottom, int x, int y)
{
    return x >= left && x <= right && y >= top && y <= bottom;
}

void textArea(int button_left, int button_top, int button_right, int button_bottom, int color_inside)
{
    setcolor(15);
    rectangle(button_left + 5, button_top + 5, button_right - 5, button_bottom - 5);
    floodfill(button_left + 10, button_top + 10, 15);
}

void captureAndDisplayText(int left, int top, int right, int bottom, string &input)
{
    char ch;
    input = ""; // Initialize the input string
    setbkcolor(15);
    while (true)
    {
        if (kbhit())
        {
            ch = getch();
            if (ch == 13) // Enter key to break the loop
            {
                break;
            }
            else if (ch == 8) // Backspace key
            {
                if (!input.empty()) // check if input string is empty
                {
                    input.pop_back(); // removes last character
                }
            }
            else if (input.size() < 20) // Limit to 20 characters
            {
                input += ch;
            }


            setfillstyle(SOLID_FILL, WHITE);
            bar(left + 6, top + 6, right - 5, bottom - 5);
            setcolor(BLACK);
            outtextxy(left + 10, top + 20, (char *)input.c_str());
        }
        delay(100);
    }
}

void captureAndDisplayChar(int left, int top, int right, int bottom, string &input)
{
    char ch;
    input = ""; // Initialize the input string
    setbkcolor(15);
    int currentX = left + 10; // Starting X position for text
    int currentY = top + 20;  // Starting Y position for text
    int lineSpacing = 20;     // Line spacing between sentences

    while (true)
    {
        if (kbhit())
        {
            ch = getch();
            if (ch == 27) // Esc key to exit the loop early
            {
                break;
            }
            else if (ch == 13) // Enter key to exit the loop and finalize input
            {
                break;
            }
            else if (ch == 8) // Backspace key
            {
                if (!input.empty())
                {
                    if (input.back() == '\n') // Handle backspace at the beginning of a new line
                    {
                        input.pop_back(); // Remove newline character
                        currentY -= lineSpacing; // Move back to the previous line
                    }
                    else
                    {
                        char lastChar = input.back();
                        currentX -= textwidth(&lastChar); // Move X position back
                        input.pop_back(); // Remove last character
                    }
                }
            }
            else if (input.size() < 200)
            {
                input += ch;
                currentX += textwidth(&ch); // Move X position forward

                // Check if the currentX exceeds the boundary (right side)
                if (currentX >= right - 10)
                {
                    currentY += lineSpacing; // Move to the next line
                    currentX = left + 10;    // Reset to the start of the line
                }
            }

            // Clear the rectangle area
            setfillstyle(SOLID_FILL, WHITE);
            bar(left + 6, top + 6, right - 5, bottom - 5);

            // Redraw the text
            setcolor(BLACK);
            int tempX = left + 10;
            int tempY = top + 20;

            for (char c : input)
            {
                if (c == '\n' || tempX >= right - 10)
                {
                    tempY += lineSpacing; // Move to next line for newline character or boundary
                    tempX = left + 10;    // Reset X position
                }

                if (c != '\n')
                {
                    char text[2] = {c, '\0'}; // Convert character to a char array
                    outtextxy(tempX, tempY, text);
                    tempX += textwidth(text); // Correctly move X position forward based on actual text width
                }
            }
        }
        delay(100);
    }
}

void start_page();
void choose_role();
void admin_login();
void user_option1();
void user_login();
void user_register();
void admin_menu();
void user_menu(const Account& loggedInUser);
void admin_logout();
void user_logout(const Account& loggedInUser);
void viewBus();
void optionFeedback(const Account& loggedInUser);

void start_page()
{
	readimagefile("1.jpeg", 0, 0, length, breadth);

    int button1_left = 465, button1_top = 313, button1_right = 762, button1_bottom = 404;
while (true)
    {
        convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {
                   choose_role();
            }
delay(200);
        }
    }
}
void captureAndDisplayPassword(int left, int top, int right, int bottom, string &input)
{
    char ch;
    input = "";
    setbkcolor(15);
    string display = "";
    settextstyle(10, HORIZ_DIR, 2);
    while (true) {
        if (kbhit()) {
            ch = getch();
            if (ch == 13)
            {
                if (input.size() <= 12)
                {
                    break;
                }
            }
            else if (ch == 8)
                { // Backspace key
                    if (!input.empty())
                    {
                        input.pop_back();
                        display.pop_back();
                    }
                }
            else if (input.size() < 12)
                { // Limit to 12 characters
                    input += ch;
                    display += '*';
                }
            setfillstyle(SOLID_FILL, WHITE);
            bar(left + 6, top + 6, right - 5, bottom - 15);

            setcolor(BLACK);
            outtextxy(left + 10, top + 15, (char*)display.c_str());
        }
        delay(100);
    }
}
void choose_role()
{
    readimagefile("2.jpeg", 0, 0, length, breadth);
    int button1_left = 763, button1_top = 179, button1_right = 1056, button1_bottom = 274;
    int button2_left = 763, button2_top = 239, button2_right = 1056, button2_bottom = 424;
    int button0_left = 1078, button0_top = 1, button0_right = 1278, button0_bottom = 55;   //exit

    string username, password;
    POINT cursorPos;
    while (true)
    {
        convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {
            	admin_login();
            	break;
            }
			else if (isInsideButton(button2_left, button2_top, button2_right, button2_bottom, cursorPos.x, cursorPos.y))
            {
                user_option1();
                break;
            }
            else if (isInsideButton(button0_left, button0_top, button0_right, button0_bottom, cursorPos.x, cursorPos.y))
            {
                readimagefile("41.jpeg", 0, 0, length, breadth);
                break;
            }

        }
        delay(200);
    }
}
void admin_login()
{
    readimagefile("6.jpg", 0, 0, length, breadth);

    int button1_left = 871, button1_top = 265, button1_right = 1151, button1_bottom = 320;
    int button2_left = 871, button2_top = 365, button2_right = 1151, button2_bottom = 420;
    int button3_left = 758, button3_top = 511, button3_right = 1061, button3_bottom = 586;
    int button0_left = 1078, button0_top = 1, button0_right = 1278, button0_bottom = 55;   //start

    string username, password;
    POINT cursorPos;
    while (true) {
        convert(cursorPos);
        cout<<cursorPos.x<<"   "<<cursorPos.y<<endl;

        if (GetAsyncKeyState(VK_LBUTTON)) {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y)) {
            	textArea(button1_left, button1_top, button1_right, button1_bottom,LIGHTCYAN );
                captureAndDisplayText(button1_left, button1_top, button1_right, button1_bottom, username);
                cout<<username<<endl;
            }
			else if (isInsideButton(button2_left, button2_top, button2_right, button2_bottom, cursorPos.x, cursorPos.y)) {
                textArea(button2_left, button2_top, button2_right, button2_bottom, LIGHTCYAN);
                setcolor(0);
                setbkcolor(15);
                settextstyle(2, HORIZ_DIR, 4);
                captureAndDisplayPassword(button2_left, button2_top, button2_right, button2_bottom, password);
                cout<<password;
            }
            else if (isInsideButton(button0_left, button0_top, button0_right, button0_bottom, cursorPos.x, cursorPos.y)) {
                choose_role();
            }
			else if (isInsideButton(button3_left, button3_top, button3_right, button3_bottom, cursorPos.x, cursorPos.y)) {
                if (username=="admin" && password=="pass123")
                {
                    admin_menu();           // If Credentials correct
                    break;
                }
				else
                {
                    setcolor(RED);
                    outtextxy(button3_left + 25, button3_top - 22, "Incorrect username or password");
                    admin_login();
                }
            }
        }
    }
}

void user_register()
{Account A1;
bool found=false;
    readimagefile("4.jpg", 0, 0, length, breadth);

    int button1_left = 880, button1_top = 260, button1_right = 1162, button1_bottom = 315;
    int button2_left = 880, button2_top = 365, button2_right = 1162, button2_bottom = 415;
    int button3_left = 758, button3_top = 511, button3_right = 1061, button3_bottom = 586;
    int button0_left = 1078, button0_top = 1, button0_right = 1278, button0_bottom = 55;   //back to choose login or register page

    string user, pass;
    POINT cursorPos;
    while (true) {
        convert(cursorPos);
        cout<<cursorPos.x<<"   "<<cursorPos.y <<endl;
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {
            	textArea(button1_left, button1_top, button1_right, button1_bottom,LIGHTCYAN );
                captureAndDisplayText(button1_left, button1_top, button1_right, button1_bottom, user);
            }
			else if (isInsideButton(button2_left, button2_top, button2_right, button2_bottom, cursorPos.x, cursorPos.y))
			{
                textArea(button2_left, button2_top, button2_right, button2_bottom, LIGHTCYAN);
                setcolor(0);
                setbkcolor(15);
                settextstyle(2, HORIZ_DIR, 4);
                outtextxy(button2_left+2, button2_top + 52, "Enter a password of upto 12 characters");
                captureAndDisplayPassword(button2_left, button2_top, button2_right, button2_bottom, pass);
            }
            else if (isInsideButton(button0_left, button0_top, button0_right, button0_bottom, cursorPos.x, cursorPos.y))
            {
                user_option1();
                break;
            }
			else if (isInsideButton(button3_left, button3_top, button3_right, button3_bottom, cursorPos.x, cursorPos.y))
            {
               if(A1.checkUsername(user))
               {
                    setcolor(RED);
                    outtextxy(button3_left + 25, button3_top - 22 , "This UserID is already registered. Please login.");
                    user_login();
                    break;
                }
                else
                {
                    bool validPassword = false;
                    while (!validPassword)
                    {
                        validPassword = A1.StrongPassword(pass);
                        if (!validPassword)
                        {   setcolor(RED);
                            outtextxy(button3_left + 50, button3_top - 22 , "Please enter a strong password");
                            user_register();
                            break;
                        }
                    }
                    A1 = Account(user, pass);
                    setcolor(GREEN);
                    outtextxy(button3_left + 100, button3_top - 22, "Successful Registration. Please login.");
                    A1.saveToFile();
                    getch();
                    user_login();
                    break;
                }
            }
        }
    }

}

void user_login()
{
    Account A1;
    readimagefile("5.jpg", 0, 0, length, breadth);
    int button1_left = 871, button1_top = 258, button1_right = 1151, button1_bottom = 320;
    int button2_left = 871, button2_top = 378, button2_right = 1151, button2_bottom = 435;
    int button3_left = 758, button3_top = 511, button3_right = 1061, button3_bottom = 586;
    int button0_left = 1078, button0_top = 1, button0_right = 1278, button0_bottom = 55;   //back to choose login or register page
    Account* loggedInUser = nullptr;  // Initialize loggedInUser pointer
    string user, pass;
    POINT cursorPos;
    while (true)
    {
        convert(cursorPos);
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {
                textArea(button1_left, button1_top, button1_right, button1_bottom, LIGHTCYAN);
                captureAndDisplayText(button1_left, button1_top, button1_right, button1_bottom, user);
                cout << user << endl;
            }
            // password
            else if (isInsideButton(button2_left, button2_top, button2_right, button2_bottom, cursorPos.x, cursorPos.y))
            {
                textArea(button2_left, button2_top, button2_right, button2_bottom, LIGHTCYAN);
                setcolor(0);
                setbkcolor(15);
                settextstyle(2, HORIZ_DIR, 4);
                captureAndDisplayPassword(button2_left, button2_top, button2_right, button2_bottom, pass);
                cout << pass;
            }
            // home
            else if (isInsideButton(button0_left, button0_top, button0_right, button0_bottom, cursorPos.x, cursorPos.y))
            {
                user_option1();
            }
            // login button
            else if (isInsideButton(button3_left, button3_top, button3_right, button3_bottom, cursorPos.x, cursorPos.y))
            {
                if (A1.checkCredentials(user, pass))
                {
                    loggedInUser = A1.loginUser(user);
                    if (loggedInUser != nullptr)
                    {
                        user_menu(*loggedInUser);
                        delete loggedInUser;
                        break;
                    }
                }
                else if (A1.checkUsername(user))
                {
                    setcolor(RED);
                    outtextxy(button3_left + 25, button3_top - 22, "Wrong password");
                    getch();
                    user_login();
                    break;
                }
                else
                {
                    setcolor(RED);
                    outtextxy(button3_left + 25, button3_top - 22, "You haven't registered yet.");
                    getch();
                    user_register();
                    break;
                }
            }
        }
        delay(600);
    }
}

void admin_logout()
{
    readimagefile("8.jpeg", 0, 0, length, breadth);
    int button1_left = 296, button1_top = 394, button1_right = 500, button1_bottom = 464;
    int button2_left = 796, button2_top = 394, button2_right = 1000, button2_bottom = 464;
    string username, password;
    POINT cursorPos;
    while (true) {
        convert(cursorPos);
       cout<<cursorPos.x<<"   "<<cursorPos.y<<endl;

        //admin login
        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {   setcolor(GREEN);
                    outtextxy(475, 490, "You have successfully logged out");
            	choose_role();

            }
		//user login
			else if (isInsideButton(button2_left, button2_top, button2_right, button2_bottom, cursorPos.x, cursorPos.y))
            {
                admin_menu();
            }

        }
        delay(200);
    }
}

void user_logout(const Account& loggedInUser)
{
    readimagefile("8.jpeg", 0, 0, length, breadth);
    int button1_left = 296, button1_top = 394, button1_right = 500, button1_bottom = 464;
    int button2_left = 796, button2_top = 394, button2_right = 1000, button2_bottom = 464;
    string username, password;
    POINT cursorPos;
    while (true) {
        convert(cursorPos);
       cout<<cursorPos.x<<"   "<<cursorPos.y<<endl;

        if (GetAsyncKeyState(VK_LBUTTON))
        {
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {   setcolor(GREEN);
                    outtextxy(475, 490, "You have successfully logged out");
            	choose_role();
            	break;
            }
			else if (isInsideButton(button2_left, button2_top, button2_right, button2_bottom, cursorPos.x, cursorPos.y))
            {
                user_menu(loggedInUser);
                break;
            }

        }
        delay(200);
    }
}

void viewBus()
{   Bus b;
    readimagefile("10.jpeg", 0, 0, length, breadth);
    int button1_left = 28, button1_top = 327, button1_right = 487, button1_bottom = 441;
    int button2_left = 788, button2_top = 331, button2_right = 1247, button2_bottom = 441;
    int button3_left = 967, button3_top = 1, button3_right = 1280, button3_bottom = 55;
    string username, password;
    POINT cursorPos;
    while (true) {
        convert(cursorPos);
       cout<<cursorPos.x<<"   "<<cursorPos.y<<endl;
        if (GetAsyncKeyState(VK_LBUTTON))
        {   //user register
            if (isInsideButton(button1_left, button1_top, button1_right, button1_bottom, cursorPos.x, cursorPos.y))
            {
                b.displayBusDetailsByNo();
            }
		//user login
			else if (isInsideButton(button2_left, button2_top, button2_right, button2_bottom, cursorPos.x, cursorPos.y))
            {
               b.displayBuses();
            }
            else if (isInsideButton(button3_left, button3_top, button3_right, button3_bottom, cursorPos.x, cursorPos.y))
            {
                admin_menu();
            }

        }
        delay(500);
    }
}

string generatePNR(int n)
{
    srand(time(0));

    string pnr;

    int randomNo = rand() % n;

    pnr = "PNR" + to_string(randomNo);

    return pnr;
}

string getCurrentDate()
{
    time_t t = time(NULL);
    tm *tPtr = localtime(&t);

    return to_string(tPtr->tm_mday) + "-" + to_string((tPtr->tm_mon) + 1) + "-" + to_string((tPtr->tm_year) + 1900);
}

bool isValidDate(int day, int month, int year)
{
    if (year < 1900 || year > 2100) return false;
    if (month < 1 || month > 12) return false;

    // Array to store the number of days in each month
    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    // Check for leap year
    if (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) {
        daysInMonth[1] = 29;
    }

    // Check if day is valid for the given month
    if (day < 1 || day > daysInMonth[month - 1]) return false;

    // Get the current date
    time_t t = time(0);
    struct tm* now = localtime(&t);
    int currentYear = now->tm_year + 1900;
    int currentMonth = now->tm_mon + 1;
    int currentDay = now->tm_mday;

    // Check if the date is not in the past
    if (year < currentYear) return false;
    if (year == currentYear && month < currentMonth) return false;
    if (year == currentYear && month == currentMonth && day < currentDay) return false;

    // Check if the date is within the next 4 days starting from the next date of the current date
    struct tm travelDate = {0};
    travelDate.tm_mday = day;
    travelDate.tm_mon = month - 1;
    travelDate.tm_year = year - 1900;
    time_t travelTime = mktime(&travelDate);

    struct tm currentDate = {0};
    currentDate.tm_mday = currentDay;
    currentDate.tm_mon = currentMonth - 1;
    currentDate.tm_year = currentYear - 1900;
    time_t currentTime = mktime(&currentDate);

    double secondsDifference = difftime(travelTime, currentTime);
    double daysDifference = secondsDifference / (60 * 60 * 24);

    if (daysDifference > 0 && daysDifference <= 4) {
        return true;
    }

    return false;
}


#endif // UTILS_H
