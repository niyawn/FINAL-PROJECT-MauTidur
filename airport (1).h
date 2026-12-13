#ifndef AIRPORT_H_INCLUDED
#define AIRPORT_H_INCLUDED
#include <iostream>
using namespace std;

struct airplane {
    string codeDestination;
    string destiny;
    int time;
    int capacity;
    airplane* next;
};

struct airline {
    string code;
    string name;
    string country;
    airplane* firstPlane;
    airline* next;
};

struct listAirline {
    airline* first;
};

void createListAirline(listAirline &L);
airline* CreateNewAirline(string code, string name, string country);
airplane* CreateNewAirplane(string codeDestination, string destiny, int time, int capacity);
void insertFirstAirline(listAirline &L, airline* newAirline);
void insertLastAirline(listAirline &L, airline* newAirline);
void insertAfterAirline(listAirline &L, airline* prevAirline, airline* newAirline);
void insertChildAirline(listAirline &L, airline* parentAirline, airplane* newAirplane);
airline* findAirline(listAirline* L, string code);
airplane* findAirplane(airline* parentAirline, string codeDestination);
void deleteAirline(listAirline &L, string code);
void deleteAirplane(airline* parentAirline, string codeDestination);
int countAirline(listAirline* L);
void displayAirline(listAirline* L);
int convertTimeToMinutes(int hours, int minutes);
void displayTimeInHoursAndMinutes(int totalMinutes);

#endif // AIRPORT_H_INCLUDED
