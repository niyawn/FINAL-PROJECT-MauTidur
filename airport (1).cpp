#include "airport.h"

void createListAirline(listAirline &L) {
    L.first = nullptr;
}

airline* CreateNewAirline(string code, string name, string country) {
    airline* newAirline = new airline;
    newAirline->code = code;
    newAirline->name = name;
    newAirline->country = country;
    newAirline->firstPlane = nullptr;
    newAirline->next = nullptr;
    return newAirline;
}

airplane* CreateNewAirplane(string codeDestination, string destiny, int time, int capacity) {
    airplane* newAirplane = new airplane;
    newAirplane->codeDestination = codeDestination;
    newAirplane->destiny = destiny;
    newAirplane->time = time;
    newAirplane->capacity = capacity;
    newAirplane->next = nullptr;
    return newAirplane;
}

void insertFirstAirline(listAirline &L, airline* newAirline) {
    if (newAirline == nullptr) return;
    newAirline->next = L.first;
    L.first = newAirline;
}

void insertLastAirline(listAirline &L, airline* newAirline) {
    if (newAirline == nullptr) return;
    if (L.first == nullptr) {
        L.first = newAirline;
    } else {
        airline* current = L.first;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newAirline;
    }
}

void insertAfterAirline(listAirline &L, airline* prevAirline, airline* newAirline) {
    (void)L;
    if (prevAirline == nullptr || newAirline == nullptr) {
        cout << "Previous airline cannot be null." << endl;
        return;
    }
    newAirline->next = prevAirline->next;
    prevAirline->next = newAirline;
}

void insertChildAirline(listAirline &L, airline* parentAirline, airplane* newAirplane) {
    (void)L;
    if (parentAirline == nullptr || newAirplane == nullptr) {
        cout << "Parent airline cannot be null." << endl;
        return;
    }
    newAirplane->next = parentAirline->firstPlane;
    parentAirline->firstPlane = newAirplane;
}

airline* findAirline(listAirline* L, string code) {
    if (L == nullptr) return nullptr;
    airline* current = L->first;
    bool found = false;
    while (current != nullptr && !found) {
        if (current->code == code) {
            found = true;
        } else {
            current = current->next;
        }
    }
    return current;
}

airplane* findAirplane(airline* parentAirline, string codeDestination) {
    if (parentAirline == nullptr) return nullptr;
    airplane* current = parentAirline->firstPlane;
    bool found = false;
    while (current != nullptr && !found) {
        if (current->codeDestination == codeDestination) {
            found = true;
        } else {
            current = current->next;
        }
    }
    return current;
}

void deleteAirline(listAirline &L, string code) {
    airline* current = L.first;
    airline* prev = nullptr;
    bool found = false;

    while (current != nullptr && !found) {
        if (current->code == code) {
            found = true;
        } else {
            prev = current;
            current = current->next;
        }
    }

    if (!found) {
        cout << "Airline with code " << code << " not found." << endl;
        return;
    }

    if (prev == nullptr) {
        L.first = current->next;
    } else {
        prev->next = current->next;
    }

    airplane* planeCurr = current->firstPlane;
    while (planeCurr != nullptr) {
        airplane* temp = planeCurr;
        planeCurr = planeCurr->next;
        delete temp;
    }
    current->firstPlane = nullptr;
    delete current;
}

void deleteAirplane(airline* parentAirline, string codeDestination) {
    if (parentAirline == nullptr) return;
    airplane* current = parentAirline->firstPlane;
    airplane* prev = nullptr;
    bool found = false;

    while (current != nullptr && !found) {
        if (current->codeDestination == codeDestination) {
            found = true;
        } else {
            prev = current;
            current = current->next;
        }
    }

    if (!found) {
        cout << "Flight " << codeDestination << " not found in airline " << parentAirline->code << "." << endl;
        return;
    }

    if (prev == nullptr) {
        parentAirline->firstPlane = current->next;
    } else {
        prev->next = current->next;
    }
    delete current;
}

int countAirline(listAirline* L) {
    if (L == nullptr) return 0;
    int count = 0;
    airline* current = L->first;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}

void displayAirline(listAirline* L) {
    if (L == nullptr || L->first == nullptr) {
        cout << "No airlines registered." << endl;
        return;
    }
    airline* current = L->first;
    while (current != nullptr) {
        cout << "Airline Code: " << current->code
             << ", Name: " << current->name
             << ", Country: " << current->country << endl;
        airplane* planeCurrent = current->firstPlane;
        if (planeCurrent == nullptr) {
            cout << "  (No scheduled flights)" << endl;
        }
        while (planeCurrent != nullptr) {
            cout << "  Flight: " << planeCurrent->codeDestination
                 << ", Destiny: " << planeCurrent->destiny
                 << ", Time: ";
            displayTimeInHoursAndMinutes(planeCurrent->time);
            cout << " (" << planeCurrent->time << " mins)"
                 << ", Capacity: " << planeCurrent->capacity << endl;
            planeCurrent = planeCurrent->next;
        }
        current = current->next;
    }
}

int convertTimeToMinutes(int hours, int minutes) {
    if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59) {
        return -1;
    }
    return hours * 60 + minutes;
}

void displayTimeInHoursAndMinutes(int totalMinutes) {
    if (totalMinutes < 0) {
        cout << "--:--";
        return;
    }
    int hours = totalMinutes / 60;
    int minutes = totalMinutes % 60;
    if (hours < 10) cout << "0";
    cout << hours << ":";
    if (minutes < 10) cout << "0";
    cout << minutes;
}