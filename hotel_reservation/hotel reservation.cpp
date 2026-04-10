#include<iostream>
#include<stdio.h>
#include<conio.h>
#include<cstring>
#include<fstream>
#include<windows.h>
#include<sstream>
#include <cstdlib>
#include <ctime>
using namespace std;

class Hotel
{
    private:
        char hotelname[90], address[90];
        long t_rooms, a_rooms;

    public:
        Hotel()
        {
            strcpy(hotelname, "Luxury style");
            strcpy(address, "Rawalpindi Highway");
            t_rooms = 100;
            a_rooms = t_rooms;
        }

        
void display_status()
   {
	    string l;
	    ifstream read("D:/c++ oops projects/hotel.txt", ios::in);
	    if (!read) 
		{
	        cout << "File not exist." << endl;
	    } 
		else 
		{
	        while (getline(read,l)) 
			{
	        cout << "Hotel Name: " << l << endl;
	        cout << "Address: " << l << endl;
	        cout << "Total Rooms: " << l << endl;
	        cout << "Available Rooms: " << l << endl;
	        }
	    }
	    cout<<endl<<"l    "<<l<<endl;
   }

        string hotel_name()
        {
            return hotelname;
        }

        string Address()
        {
            return address;
        }

        long Rooms()
        {
            return t_rooms;
        }

        long available_rooms()
        {
            return a_rooms;
        }

        void decrement_available_rooms()
        {
            a_rooms--;
            string line;
            ifstream iin("D:/c++ oops projects/hotel.txt", ios::in);
            ofstream tempout("D:/c++ oops projects/hotel_temp.txt");

            if (!iin)
            {
                cout << "File opening error." << endl;
            }
            else
            {
                while (getline(iin, line))
                {
                    int pos = line.find("Luxury style");
                    if (pos != string::npos)
                    {
                        stringstream ss;
                        ss << a_rooms;
                        string str = ss.str();
                        int bedpos = line.find_last_of(':');
                        line.replace(bedpos + 1, string::npos, str);
                    }
                    tempout << line<<endl;
                }
                iin.close();
                tempout.close();
                remove("D:/c++ oops projects/hotel.txt");
                rename("D:/c++ oops projects/hotel_temp.txt", "D:/c++ oops projects/hotel.txt");
            }
        }

        friend class Room;
};

class Room
{
    private:
        int random_no;
        char name[50], address[50];
        string phno;
        int count = 1;

    public:
        void generate()
        {
            srand(time(0)); // seed the random number generator
            random_no = rand() % (100 - 1 + 1) + 1;
        }

        void info(Hotel &obj)
        {
            system("cls");
            cout << "For booking a room please provide your info...." << endl;
            cout << "Enter your name: ";
            cin.ignore();
            cin.getline(name, 50);
            cout << "Enter your current address: ";
            cin.getline(address, 50);
            cout << "Enter your phone no: ";
            cin >> phno;
            int rn = random_no;
            cout << "Your room no is: " << rn << endl;

            ofstream in("D:/c++ oops projects/hotel_customer_info.txt", ios::app);
            in << count << " Customer information: " << endl;
            in << "Customer name: " << name << endl;
            in << "Customer address: " << address << endl;
            in << "Customer phone no: " << phno << endl;
            in << "Customer room no: " << rn << endl << endl;
            in.close();
            count++;

            // Decrement available rooms in the Hotel object
            obj.decrement_available_rooms();
            cout<<"    ---- You booked your room Successfully----    "<<endl;
        }
};

int main()
{
    system("cls");
    int d = 178;
    char choice,n;
    char ch = d;
    cout << endl;
    for (int i = 0; i < 50; i++)
    {
        cout << ch;
    }
    cout << endl << endl;
    cout << "    ---Welcome to Hotel Reservation System---" << endl << endl;
    for (int i = 0; i < 50; i++)
    {
        cout << ch;
    }
    cout << endl << endl;

    Hotel h;
    Room r;
    ofstream in("D:/c++ oops projects/hotel.txt", ios::app);
    in << h.hotel_name() << ":" << h.Address() << ":" << h.Rooms() << ":" << h.available_rooms() << endl << endl;
    in.close();
    h.display_status();
    cout << "Do you want to book a room (Y/N): " << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    if (choice == 'y' || choice == 'Y')
    {
    	up:
        r.generate();
        r.info(h);
        Sleep(5000);
        system("cls");
        h.display_status();
	    cout<<"Do you wnat to book another room(y/n) "<<endl;
	    cout<<"Enter your choice: ";
	    cin>>n;
	    if(n=='Y'|| n=='y')
	    {
	    	goto up;
		}
		else
		{
			exit(0);
		}
    }
    else
    {
    	exit(0);
	}
}

