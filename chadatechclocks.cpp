/*
Chelsie Amico
September 20, 2025
Purpose:Chada Tech Application Project: Displays and manages 12 and 24 hour clocks
*/

#define _CRT_SECURE_NO_WARNINGS//Allows use of certain library functions without warnings

#include <iostream> //Lets me use user input
#include <iomanip>//For formatting (setw, setfill)
#include <ctime>//Lets me use local real time 
#include <sstream>// For string stream
#include <string>// For std::string usage
#include <cstdlib>//For system("CLS") to clear the screen
using namespace std;

//Prints a lint of astericks for formatting
void printAsteriskLine(int length = 27) {
	cout << string(length, '*');//Prints 'length' number of asterisks
}
//Function to ceenter text inside  given width
string centerText(const string& s, int width) {
	if (width <= 0) return "";//If width invalid return empty
	if ((int)s.length() >= width) return s.substr(0, width);//If string too long, trim

	int totalPad = width - (int)s.length();//Space for left padding
	int left = totalPad / 2;//Left padding
	int right = totalPad - left;//Right padding
	return string(left, ' ') + s + string(right, ' ');//Retur cetered string
}

// Base clock class (parent class for 12 and 24 hour clocks)
class Clock {
public:
	int hours = 0;//Stores hours
	int minutes = 0;//Stores minutes
	int seconds = 0;//Stores seconds
};

// 12-Hour Clock (child class of Clock)
class Clock12 : public Clock {
public:
	string meridian;// AM or PM

	//Constructor initializes clock with system local time	
	Clock12() {
		time_t now = time(0);/ Get current time 
		tm* ltm = localtime(&now);// Convert to local time structure
		hours = ltm->tm_hour;//Extract hours
		minutes = ltm->tm_min;//Extract minutes
		seconds = ltm->tm_sec;//Extract seconds

		//Adjust for 12-hour format with AM/PM
		if (hours >= 12) {
			meridian = "PM";
			if (hours > 12) hours -= 12;//Convert 13-23 hour to 1-11 PM
		}
		else {
			meridian = "AM";
			if (hours == 0) hours = 12;//Midnight becomes 12AM
		}
	}

	//Adds hours to 12-hour clock
	void addHour(int h) {
		for (int i = 0; i < h; ++i) {
			if (hours == 12) {//Wrap around
				hours = 1;
				meridian = (meridian == "AM") ? "PM" : "AM";//Switch AM/PM
			}
			else {
				++hours;//Increment hour
			}
		}
	}

	//Adds minutes to clock
	void addMinute(int m) {
		minutes += m;
		if (minutes >= 60) {// If minutes overflow
			int h = minutes / 60;// Convert extra minutes to hours
			minutes %= 60;
			addHour(h);//Add extra hours
		}
	}

	//Adds seconds to clock
	void addSeconds(int sec) {
		seconds += sec;
		if (seconds >= 60) {//If seconds overflow
			int m = seconds / 60;//Convert extra seconds to minutes
			seconds %= 60;
			addMinute(m);//Add extra minutes
		}
	}
	// Returns time as a formatted string (HH:MM"SS AM/PM)
	string formattedTime() const {
		ostringstream os;// Output string stream
		os << setw(2) << setfill('0') << hours << ":"// Format hours
			<< setw(2) << setfill('0') << minutes << ":"// Format minutes
			<< setw(2) << setfill('0') << seconds << " " << meridian;// Format seconds
		return os.str();//Append AM/PM
	}
};

// 24-Hour Clock (child class of clock)
class Clock24 : public Clock {
public:
	//Returns AM or PM based on hours
	string getMeridian() const {
		return (hours >= 12) ? "PM" : "AM";
	}
	// Constructor initializes 24-hour clock with system local time
	Clock24() {
		time_t now = time(0);// Get current time
		tm* ltm = localtime(&now);//Convert local time
		hours = ltm->tm_hour;
		minutes = ltm->tm_min;
		seconds = ltm->tm_sec;
	}
	//Adds hours wiht modulo 24 wrap
	void addHour(int h) {
		hours = (hours + h) % 24;//Keep within 0-23
	}
	//Add minutes to 24-hour clock
	void addMinute(int m) {
		minutes += m;
		if (minutes >= 60) {//Overflow check
			int h = minutes / 60;
			minutes %= 60;
			addHour(h);
		}
	}
	//Adds seconds to 24-hour clocks
	void addSeconds(int sec) {
		seconds += sec;
		if (seconds >= 60) {//Overflow check
			int m = seconds / 60;
			seconds %= 60;
			addMinute(m);
		}
	}
	// Returns formatted time (HH:MM:SS)
	string formattedTime() const {
		ostringstream os;
		os << setw(2) << setfill('0') << hours << ":"//Hours
			<< setw(2) << setfill('0') << minutes << ":"//Minutes
			<< setw(2) << setfill('0') << seconds;//Seconds
		return os.str();
	}
};

// Function to display clocks side by side
void displayTime(const Clock12& c12, const Clock24& c24) {
	const int boxWidth = 27;//Width of each cloock box
	const int innerWidth = boxWidth - 2;//Space inside the bos (minus borders)
	const string gap = "    ";//Gap between boxes


	// Top border
	printAsteriskLine(boxWidth);
	cout << gap;
	printAsteriskLine(boxWidth);
	cout << endl;

	// Titles
	cout << "*" << centerText("12-Hour Clock", innerWidth) << "*"
		<< gap

		<< "*" << centerText("24-Hour Clock", innerWidth) << "*"
		<< endl;

	// Middle border
	printAsteriskLine(boxWidth);
	cout << gap;
	printAsteriskLine(boxWidth);
	cout << endl;

	// Time values
	cout << "*" << centerText(c12.formattedTime(), innerWidth) << "*"
		<< gap
		<< "*" << centerText(c24.formattedTime(), innerWidth) << "*"
		<< endl;

	// Bottom border
	printAsteriskLine(boxWidth);
	cout << gap;
	printAsteriskLine(boxWidth);
	cout << endl;
}

// Display menu options
void displayMenu() {
	printAsteriskLine();
	cout << endl;
	cout << "* 1 - Add One Hour\t*" << endl;
	cout << "* 2 - Add One Minute\t*" << endl;
	cout << "* 3 - Add One Second\t*" << endl;
	cout << "* 4 - Exit Program\t*" << endl;
	printAsteriskLine();
	cout << endl;
}

// Main function
int main() {
	Clock12 clock12;
	Clock24 clock24;

	int userSelection = 0;// Stores menu's choice

	//Loop until user inputs option 4
	while (userSelection != 4) {
		displayTime(clock12, clock24);//Show both clocks
		displayMenu();//Show menu

		//Input validation
		if (!(cin >> userSelection)) {
			cin.clear();//clear error flag
			cin.ignore(10000, '\n');//Discard bad input
			cout << "Invalid input - Please try again: number 1-4." << endl;
			continue;
		}
		//Process user selection Display Menu
		switch (userSelection) {
		case 1://Add one hour
			clock12.addHour(1);
			clock24.addHour(1);
			system("CLS");//Clear screen
			break;
		case 2://Add one minute
			clock12.addMinute(1);
			clock24.addMinute(1);
			system("CLS");//Clear Screen
			break;
		case 3://Add one second
			clock12.addSeconds(1);
			clock24.addSeconds(1);
			system("CLS");//Clear screen
			break;
		case 4://Exit Program
			cout << "Exiting Program" << endl;
			break;
		default://Invalid menu option
			system("CLS");//Clear screen
			cout << "Invalid. Please make another selection from the menu and try again." << endl;
			break;
		}
	}

	return 0;
}