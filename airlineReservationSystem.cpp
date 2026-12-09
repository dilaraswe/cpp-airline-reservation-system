#include <iostream>
#include <fstream>
#include <windows.h>
#include <sstream>
#include <string>
#include <cstdio>
using namespace std;

class Airline
{
private:
    string Flight, Des, Dep;
    int Seats;

public:
    // Constructor: Initializes the flight information.
    Airline(string flight, string des, string dep, int seats)
    {
        Flight = flight;
        Des = des;
        Dep = dep;
        Seats = seats;
    }

    // Getter functions return the private variables.

    string getFlight()
    {
        return Flight;
    }

    string getDes()
    {
        return Des;
    }

    string getDep()
    {
        return Dep;
    }

    int getSeat()
    {
        return Seats;
    }

    void update(string flight) // Updates the available seats after a reservation.
    {
        ifstream in("Flight.txt"); // Opens the original file for reading.
        ofstream out("Flight Temp.txt"); // Creates a temporary file.

        if (!in || !out)
        {
            cout << "Error: File can't open!" << endl;
            return;
        }

        string line;

        while (getline(in, line)) // Reads the file line by line.
        {
            size_t pos = line.find(flight);

            if (pos != string::npos) // Checks if the flight number is found.
            {
                int current = Seats - 1; // Decreases the available seats by one.
                Seats = current;

                stringstream ss;
                ss << current;

                string strCurrent = ss.str(); // Converts the seat number into a string.

                size_t seatPos = line.find_last_of(':');

                // Replaces the old seat number with the updated one.
                line.replace(seatPos + 2, string::npos, strCurrent);
            }

            out << line << endl; // Writes the line into the temporary file.
        }

        out.close();
        in.close();

        // Replaces the original file with the updated file.
        remove("Flight.txt");
        rename("Flight Temp.txt", "Flight.txt");

        cout << "Seat Reserved Successfully!" << endl;
    }
};

void display() // Displays all the available flights.
{
    ifstream in("Flight.txt");

    if (!in)
    {
        cout << "Error: File Can't Open!" << endl;
    }
    else
    {
        string line;

        while (getline(in, line))
        {
            cout << line << endl;
        }
    }

    in.close();
}

int main()
{
    // Creates three Airline objects with different flight information.
    Airline flight1("F101", "UAE", "England", 50);
    Airline flight2("F202", "UAE", "USA", 40);
    Airline flight3("F303", "UAE", "Canada", 2);

    ofstream out("Flight.txt"); // Creates a file to store the flight information.

    if (!out)
    {
        cout << "Error: File Can't Open!" << endl;
        return 1;
    }
    else
    {
        // Saves the flight number, destination, departure and available seats.

        out << "\t " << flight1.getFlight() << " : "
            << flight1.getDes() << " : "
            << flight1.getDep() << " : "
            << flight1.getSeat() << endl << endl;

        out << "\t " << flight2.getFlight() << " : "
            << flight2.getDes() << " : "
            << flight2.getDep() << " : "
            << flight2.getSeat() << endl << endl;

        out << "\t " << flight3.getFlight() << " : "
            << flight3.getDes() << " : "
            << flight3.getDep() << " : "
            << flight3.getSeat() << endl << endl;

        cout << "Data Saved Successfully!" << endl;
        out.close();
    }

    bool exit = false; // Controls whether the program continues running.

    while (!exit)
    {
        system("cls"); // Clears the console screen.

        cout << "\t Welcome To Airline Management System" << endl;
        cout << "\t ************************************" << endl;
        cout << "\t 1. Reserve A Seat." << endl;
        cout << "\t 2. Exit." << endl;
        cout << "\t Enter Your Choice: ";

        int val;
        cin >> val;

        if (val == 1)
        {
            system("cls");

            display(); // Shows the available flights.

            string flight;

            cout << "Enter Flight No: ";
            cin >> flight;

            // Checks the selected flight and its available seats.

            if (flight == flight1.getFlight())
            {
                if (flight1.getSeat() > 0)
                    flight1.update(flight);
                else
                    cout << "Sorry, Seats Not Available!" << endl;
            }
            else if (flight == flight2.getFlight())
            {
                if (flight2.getSeat() > 0)
                    flight2.update(flight);
                else
                    cout << "Sorry, Seats Not Available!" << endl;
            }
            else if (flight == flight3.getFlight())
            {
                if (flight3.getSeat() > 0)
                    flight3.update(flight);
                else
                    cout << "Sorry, Seats Not Available!" << endl;
            }
            else
            {
                cout << "Flight Not Found!" << endl;
            }

            Sleep(5000); // Waits for 5 seconds before returning to the menu.
        }

        else if (val == 2)
        {
            system("cls");

            exit = true; // Ends the while loop.

            cout << "Good Luck!" << endl;

            Sleep(3000); // Waits for 3 seconds before closing the program.
        }

        else
        {
            cout << "Invalid Choice!" << endl;
            Sleep(2000);
        }
    }

    return 0;
}

/* DEVELOPMENT STEPS - STUDY NOTES

1) First, we included the necessary libraries.

   #include <iostream>
   #include <fstream>
   #include <windows.h>
   #include <sstream>
   #include <string>
   #include <cstdio>

   iostream = Input and output operations.
   fstream = Reading and writing files.
   windows.h = Windows-specific functions such as Sleep().
   sstream = String stream operations.
   string = Working with strings.
   cstdio = File operations such as remove() and rename().

2) We created a class called Airline.

   class Airline

   A class is a blueprint used to create objects.

3) Inside the private section, we declared:

   string Flight, Des, Dep;
   int Seats;

   Flight = Flight number.
   Des = Destination.
   Dep = Departure.
   Seats = Number of available seats.

   Note: Private variables cannot be accessed directly
   from outside the class.

4) Then we created our constructor inside the public section.

   Airline(string flight, string des, string dep, int seats)

   A constructor initializes the variables when
   an object is created.

5) We created four getter functions:

   getFlight()
   getDes()
   getDep()
   getSeat()

   Getter functions allow us to access the values
   of private variables.

6) Inside main(), we created three Airline objects.

   Airline flight1("F101", "UAE", "England", 50);
   Airline flight2("F202", "UAE", "USA", 40);
   Airline flight3("F303", "UAE", "Canada", 2);

   Each object has its own flight information
   and number of available seats.

7) Then we started working with files.

   ofstream out("Flight.txt");

   ofstream is used to write data into a file.

   We used our getter functions to save
   the flight information inside Flight.txt.

8) We checked whether the file was opened successfully.

   if (!out)

   If the file cannot be opened, the program
   displays an error message.

9) We created the display() function.

   ifstream in("Flight.txt");

   ifstream is used to read data from a file.

   We declared a string called line and used:

   while (getline(in, line))

   getline() reads one complete line from the file.

   We printed each line using cout.

10) Then we created our main menu.

    We declared:

    bool exit = false;

    and created:

    while (!exit)

    The menu continues running until
    exit becomes true.

11) We created two menu options:

    1. Reserve A Seat.
    2. Exit.

    We used cin to get the user's choice
    and if / else if statements to control the menu.

12) If the user selects option 1, we call display()
    to show the available flights.

    Then we ask the user to enter a flight number.

13) We compare the entered flight number with
    the flight numbers of our three Airline objects.

    We also check whether the selected flight
    has available seats.

    getSeat() > 0

    If seats are available, we call update().

14) Inside the update() function, we open two files.

    ifstream in("Flight.txt");
    ofstream out("Flight Temp.txt");

    Flight.txt is the original file.
    Flight Temp.txt is used to store the updated information.

15) We read the original file line by line.

    while (getline(in, line))

    Then we search for the selected flight number.

    size_t pos = line.find(flight);

    find() returns the position of the searched text.

    If the text cannot be found,
    it returns string::npos.

16) When the selected flight is found,
    we decrease the number of available seats.

    int current = Seats - 1;
    Seats = current;

    This updates the number of seats in the object.

17) Then we used stringstream.

    stringstream ss;
    ss << current;
    string strCurrent = ss.str();

    These lines convert the updated integer seat
    number into a string.

    We need a string because we are modifying
    a line of text inside the file.

18) We used find_last_of() to find the position
    of the last colon in the line.

    size_t seatPos = line.find_last_of(':');

    The seat number is located after the last colon.

19) Then we used replace().

    line.replace(seatPos + 2, string::npos, strCurrent);

    This replaces the old seat number with
    the new seat number.

    We use + 2 to skip the colon and the space.

20) We write every line into the temporary file.

    out << line << endl;

    The selected flight contains the updated seat number.
    The other flights remain unchanged.

21) After finishing the file operations,
    we close both files.

    out.close();
    in.close();

22) Finally, we remove the original file and
    rename the temporary file.

    remove("Flight.txt");
    rename("Flight Temp.txt", "Flight.txt");

    The temporary file becomes our new Flight.txt.

23) We used Sleep(5000) to give the user enough
    time to read the reservation result.

    1000 milliseconds = 1 second.
    5000 milliseconds = 5 seconds.

24) If the user selects option 2,
    exit becomes true and the program ends.


PROJECT SOURCE

This project is based on a YouTube tutorial by M-Waris-Malik.

Original repository:
https://github.com/M-Waris-Malik/Airlines-Reservation-withFileHandling

Tutorial:
https://youtu.be/Gyge5jUzP0s

*/